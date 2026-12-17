#include "guest_arena.h"

#include <algorithm>
#include <csignal>
#include <cstring>
#include <sys/mman.h>
#include <unistd.h>
#include <unordered_set>

namespace botw::oracle {

namespace {

constexpr uint32_t SHF_WRITE = 1;
constexpr uint32_t SHF_ALLOC = 2;
constexpr uint32_t SHT_NOBITS = 8;
constexpr uint32_t SHT_RPL_IMPORTS = 0x80000002u;

thread_local GuestArena* g_active_arena = nullptr;
thread_local sigjmp_buf g_fault_jmp;
thread_local volatile sig_atomic_t g_in_guarded = 0;
thread_local uint32_t g_last_fault_guest = 0;

} // namespace

void GuestArena::fault_signal_handler(int sig, void* si_void, void* /*uctx*/) {
    auto* si = static_cast<siginfo_t*>(si_void);
    if (!g_in_guarded || !g_active_arena || !si) {
        _exit(128 + sig);
    }
    uintptr_t fault = reinterpret_cast<uintptr_t>(si->si_addr);
    if (g_active_arena->handle_fault_signal_safe(fault)) {
        return;
    }
    uintptr_t lo = reinterpret_cast<uintptr_t>(g_active_arena->base());
    uintptr_t hi = lo + (uint64_t(1) << 32);
    g_last_fault_guest =
        (fault >= lo && fault < hi) ? static_cast<uint32_t>(fault - lo) : 0xFFFFFFFFu;
    siglongjmp(g_fault_jmp, 1);
}

GuestArena::GuestArena() : page_size_(static_cast<size_t>(sysconf(_SC_PAGESIZE))) {
    page_shift_ = 0;
    size_t s = page_size_;
    while (s > 1) {
        s >>= 1;
        ++page_shift_;
    }
}

GuestArena::~GuestArena() {
    if (base_ && base_ != MAP_FAILED) {
        munmap(base_, uint64_t(1) << 32);
        base_ = nullptr;
    }
}

bool GuestArena::init(const RpxImage* rpx, std::string& error) {
    if (base_) {
        munmap(base_, uint64_t(1) << 32);
        base_ = nullptr;
    }
    clean_pages_.clear();
    bss_ranges_.clear();
    patched_bss_addrs_.clear();
    saved_trace_pages_.clear();
    temp_trace_pages_.clear();
    dirty_count_ = 0;
    dirty_buf_.assign(MAX_DIRTY_PAGES, 0);
    page_flags_.assign(static_cast<size_t>((uint64_t(1) << 32) >> page_shift_), 0);

    void* mem = mmap(nullptr, uint64_t(1) << 32, PROT_NONE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (mem == MAP_FAILED) {
        error = "failed to reserve 4 GiB virtual guest arena";
        return false;
    }
    base_ = static_cast<uint8_t*>(mem);

    if (rpx) {
        for (const auto& s : rpx->sections) {
            if (!(s.flags & SHF_ALLOC) || s.type == SHT_RPL_IMPORTS || s.size == 0)
                continue;
            bool writable = (s.flags & SHF_WRITE) != 0;
            const uint8_t* src = (s.type == SHT_NOBITS || s.data.empty()) ? nullptr : s.data.data();
            map_extra_region(s.addr, src, s.size, writable);
            if (writable && (s.type == SHT_NOBITS || s.name == ".data" || s.name == ".sdata")) {
                bss_ranges_.emplace_back(s.addr, s.addr + s.size);
            }
        }
    }

    map_extra_region(STRPOOL_BASE, nullptr, STRPOOL_SIZE, true);
    map_extra_region(STACK_BASE, nullptr, STACK_SIZE, true);
    map_extra_region(HEAP_BASE, nullptr, HEAP_SIZE, true);
    return true;
}

void GuestArena::map_extra_region(uint32_t guest_addr, const uint8_t* data, uint32_t size,
                                  bool writable) {
    uint32_t ps = static_cast<uint32_t>(page_size_);
    uint32_t first_page = guest_addr & ~(ps - 1u);
    uint32_t end_addr = guest_addr + size;
    for (uint32_t pg = first_page; pg < end_addr; pg += ps) {
        uint32_t idx = pg >> page_shift_;
        auto it = clean_pages_.find(pg);
        if (it == clean_pages_.end()) {
            it = clean_pages_.emplace(pg, std::vector<uint8_t>(ps, 0)).first;
            mprotect(base_ + pg, ps, PROT_READ | PROT_WRITE);
            std::memset(base_ + pg, 0, ps);
        }
        page_flags_[idx] |= FLAG_MAPPED;
        if (writable)
            page_flags_[idx] |= FLAG_WRITABLE;
        uint32_t copy_lo = std::max(pg, guest_addr);
        uint32_t copy_hi = std::min(pg + ps, end_addr);
        if (data && copy_hi > copy_lo) {
            uint32_t pg_off = copy_lo - pg;
            uint32_t src_off = copy_lo - guest_addr;
            uint32_t len = copy_hi - copy_lo;
            std::memcpy(it->second.data() + pg_off, data + src_off, len);
            mprotect(base_ + pg, ps, PROT_READ | PROT_WRITE);
            std::memcpy(base_ + copy_lo, data + src_off, len);
        }
        mprotect(base_ + pg, ps, PROT_READ);
        if (pg + ps < pg)
            break;
    }
}

void GuestArena::begin_iteration(const uint8_t* heap_seed, uint32_t heap_bytes,
                                 const uint8_t* stack_seed, uint32_t stack_bytes) {
    end_iteration();
    uint32_t ps = static_cast<uint32_t>(page_size_);
    if (heap_seed && heap_bytes > 0) {
        uint32_t n = std::min(heap_bytes, HEAP_SIZE);
        uint32_t end = HEAP_BASE + n;
        for (uint32_t pg = HEAP_BASE; pg < end; pg += ps) {
            mprotect(base_ + pg, ps, PROT_READ | PROT_WRITE);
            uint32_t len = std::min(ps, end - pg);
            std::memcpy(base_ + pg, heap_seed + (pg - HEAP_BASE), len);
            auto it = clean_pages_.find(pg);
            if (it != clean_pages_.end())
                std::memcpy(it->second.data(), base_ + pg, ps);
            mprotect(base_ + pg, ps, PROT_READ);
        }
    }
    if (stack_seed && stack_bytes > 0) {
        uint32_t n = std::min(stack_bytes, STACK_SIZE);
        uint32_t start = STACK_INIT_SP;
        uint32_t first_pg = start & ~(ps - 1u);
        uint32_t end = std::min(start + n, STACK_BASE + STACK_SIZE);
        for (uint32_t pg = first_pg; pg < end; pg += ps) {
            mprotect(base_ + pg, ps, PROT_READ | PROT_WRITE);
            uint32_t lo = std::max(pg, start);
            uint32_t hi = std::min(pg + ps, end);
            if (hi > lo)
                std::memcpy(base_ + lo, stack_seed + (lo - start), hi - lo);
            auto it = clean_pages_.find(pg);
            if (it != clean_pages_.end())
                std::memcpy(it->second.data(), base_ + pg, ps);
            mprotect(base_ + pg, ps, PROT_READ);
        }
    }
}

void GuestArena::register_bss_range(uint32_t guest_addr, uint32_t size) {
    if (size > 0) {
        bss_ranges_.emplace_back(guest_addr, guest_addr + size);
    }
}

bool GuestArena::is_bss_addr(uint32_t addr) const {
    for (const auto& r : bss_ranges_) {
        if (addr >= r.first && addr + 4u <= r.second)
            return true;
    }
    return false;
}

bool GuestArena::is_zero_writable_global(uint32_t addr) const {
    addr &= ~3u;
    if (!is_bss_addr(addr) || !is_mapped(addr))
        return false;
    uint32_t ps = static_cast<uint32_t>(page_size_);
    uint32_t pg = addr & ~(ps - 1u);
    auto it = clean_pages_.find(pg);
    if (it == clean_pages_.end())
        return false;
    uint32_t cur = 0u;
    std::memcpy(&cur, it->second.data() + (addr - pg), 4);
    return cur == 0u;
}

void GuestArena::seed_bss_words(const std::vector<std::pair<uint32_t, uint32_t>>& writes) {
    if (writes.empty())
        return;
    uint32_t ps = static_cast<uint32_t>(page_size_);
    for (const auto& kv : writes) {
        uint32_t addr = kv.first & ~3u;
        if (!is_zero_writable_global(addr))
            continue;
        uint32_t pg = addr & ~(ps - 1u);
        auto it = clean_pages_.find(pg);
        if (it == clean_pages_.end())
            continue;
        uint32_t be_val = __builtin_bswap32(kv.second);
        mprotect(base_ + pg, ps, PROT_READ | PROT_WRITE);
        std::memcpy(base_ + addr, &be_val, 4);
        std::memcpy(it->second.data() + (addr - pg), &be_val, 4);
        mprotect(base_ + pg, ps, PROT_READ);
        patched_bss_addrs_.push_back(addr);
    }
}

void GuestArena::seed_trace_bytes(uint32_t guest_addr, const uint8_t* data, uint32_t len) {
    if (!data || len == 0)
        return;
    uint32_t ps = static_cast<uint32_t>(page_size_);
    uint32_t first_pg = guest_addr & ~(ps - 1u);
    uint64_t end64 = uint64_t(guest_addr) + uint64_t(len);
    uint32_t end_addr = (end64 > 0xFFFFFFFFull) ? 0xFFFFFFFFu : static_cast<uint32_t>(end64);
    for (uint32_t pg = first_pg; pg < end_addr; pg += ps) {
        uint32_t idx = pg >> page_shift_;
        auto it = clean_pages_.find(pg);
        if (it == clean_pages_.end()) {
            it = clean_pages_.emplace(pg, std::vector<uint8_t>(ps, 0)).first;
            page_flags_[idx] |= static_cast<uint8_t>(FLAG_MAPPED | FLAG_WRITABLE);
            temp_trace_pages_.push_back(pg);
            mprotect(base_ + pg, ps, PROT_READ | PROT_WRITE);
            std::memset(base_ + pg, 0, ps);
        } else if (saved_trace_pages_.find(pg) == saved_trace_pages_.end()) {
            saved_trace_pages_.emplace(pg, it->second);
        }
        uint32_t copy_lo = std::max(pg, guest_addr);
        uint32_t copy_hi = std::min(pg + ps, end_addr);
        if (copy_hi > copy_lo) {
            uint32_t pg_off = copy_lo - pg;
            uint32_t src_off = copy_lo - guest_addr;
            uint32_t n = copy_hi - copy_lo;
            mprotect(base_ + pg, ps, PROT_READ | PROT_WRITE);
            std::memcpy(base_ + copy_lo, data + src_off, n);
            std::memcpy(it->second.data() + pg_off, data + src_off, n);
            mprotect(base_ + pg, ps, PROT_READ);
        }
        if (pg + ps < pg)
            break;
    }
}

void GuestArena::end_iteration() {
    uint32_t ps = static_cast<uint32_t>(page_size_);
    for (size_t i = 0; i < dirty_count_; ++i) {
        uint32_t pg = dirty_buf_[i];
        page_flags_[pg >> page_shift_] &= static_cast<uint8_t>(~FLAG_DIRTY);
        auto it = clean_pages_.find(pg);
        if (it != clean_pages_.end()) {
            mprotect(base_ + pg, ps, PROT_READ | PROT_WRITE);
            std::memcpy(base_ + pg, it->second.data(), ps);
            mprotect(base_ + pg, ps, PROT_READ);
        }
    }
    dirty_count_ = 0;
    if (!patched_bss_addrs_.empty()) {
        for (uint32_t addr : patched_bss_addrs_) {
            uint32_t pg = addr & ~(ps - 1u);
            auto it = clean_pages_.find(pg);
            if (it != clean_pages_.end()) {
                uint32_t zero = 0u;
                std::memcpy(it->second.data() + (addr - pg), &zero, 4);
                mprotect(base_ + pg, ps, PROT_READ | PROT_WRITE);
                std::memcpy(base_ + addr, &zero, 4);
                mprotect(base_ + pg, ps, PROT_READ);
            }
        }
        patched_bss_addrs_.clear();
    }
    if (!saved_trace_pages_.empty()) {
        for (const auto& kv : saved_trace_pages_) {
            uint32_t pg = kv.first;
            auto it = clean_pages_.find(pg);
            if (it != clean_pages_.end()) {
                it->second = kv.second;
                mprotect(base_ + pg, ps, PROT_READ | PROT_WRITE);
                std::memcpy(base_ + pg, kv.second.data(), ps);
                mprotect(base_ + pg, ps, PROT_READ);
            }
        }
        saved_trace_pages_.clear();
    }
    if (!temp_trace_pages_.empty()) {
        for (uint32_t pg : temp_trace_pages_) {
            uint32_t idx = pg >> page_shift_;
            page_flags_[idx] = 0;
            clean_pages_.erase(pg);
            mprotect(base_ + pg, ps, PROT_NONE);
        }
        temp_trace_pages_.clear();
    }
}

bool GuestArena::handle_fault_signal_safe(uintptr_t host_addr) {
    uintptr_t lo = reinterpret_cast<uintptr_t>(base_);
    uintptr_t hi = lo + (uint64_t(1) << 32);
    if (host_addr < lo || host_addr >= hi)
        return false;
    uint32_t guest_addr = static_cast<uint32_t>(host_addr - lo);
    uint32_t idx = guest_addr >> page_shift_;
    uint8_t flags = page_flags_[idx];
    if (!(flags & FLAG_WRITABLE) || (flags & FLAG_DIRTY))
        return false;
    if (dirty_count_ >= MAX_DIRTY_PAGES)
        return false;
    uint32_t pg = idx << page_shift_;
    if (mprotect(base_ + pg, page_size_, PROT_READ | PROT_WRITE) != 0)
        return false;
    page_flags_[idx] = static_cast<uint8_t>(flags | FLAG_DIRTY);
    size_t n = dirty_count_;
    dirty_buf_[n] = pg;
    dirty_count_ = n + 1;
    return true;
}

bool GuestArena::run_guarded(const std::function<void()>& fn, uint32_t& fault_addr) {
    struct sigaction sa{}, old_segv{}, old_bus{};
    sa.sa_flags = SA_SIGINFO;
    sa.sa_sigaction =
        reinterpret_cast<void (*)(int, siginfo_t*, void*)>(&GuestArena::fault_signal_handler);
    sigemptyset(&sa.sa_mask);
    sigaction(SIGSEGV, &sa, &old_segv);
    sigaction(SIGBUS, &sa, &old_bus);

    g_active_arena = this;
    g_last_fault_guest = 0;
    bool ok = true;
    if (sigsetjmp(g_fault_jmp, 1) == 0) {
        g_in_guarded = 1;
        fn();
        g_in_guarded = 0;
    } else {
        g_in_guarded = 0;
        fault_addr = g_last_fault_guest;
        ok = false;
    }
    g_active_arena = nullptr;
    sigaction(SIGSEGV, &old_segv, nullptr);
    sigaction(SIGBUS, &old_bus, nullptr);
    return ok;
}

uint16_t GuestArena::r16(uint32_t a) const {
    uint16_t v;
    std::memcpy(&v, base_ + a, 2);
    return __builtin_bswap16(v);
}

uint32_t GuestArena::r32(uint32_t a) const {
    uint32_t v;
    std::memcpy(&v, base_ + a, 4);
    return __builtin_bswap32(v);
}

uint64_t GuestArena::r64(uint32_t a) const {
    uint64_t v;
    std::memcpy(&v, base_ + a, 8);
    return __builtin_bswap64(v);
}

void GuestArena::w16(uint32_t a, uint16_t v) {
    v = __builtin_bswap16(v);
    std::memcpy(base_ + a, &v, 2);
}

void GuestArena::w32(uint32_t a, uint32_t v) {
    v = __builtin_bswap32(v);
    std::memcpy(base_ + a, &v, 4);
}

void GuestArena::w64(uint32_t a, uint64_t v) {
    v = __builtin_bswap64(v);
    std::memcpy(base_ + a, &v, 8);
}

std::vector<MemDiff> GuestArena::diff_dirty(const GuestArena& expected, const GuestArena& actual,
                                            size_t max_diffs) {
    std::unordered_set<uint32_t> pages;
    for (size_t i = 0; i < expected.dirty_count_; ++i)
        pages.insert(expected.dirty_buf_[i]);
    for (size_t i = 0; i < actual.dirty_count_; ++i)
        pages.insert(actual.dirty_buf_[i]);

    std::vector<uint32_t> sorted_pages(pages.begin(), pages.end());
    std::sort(sorted_pages.begin(), sorted_pages.end());

    std::vector<MemDiff> diffs;
    uint32_t ps = static_cast<uint32_t>(expected.page_size_);
    for (uint32_t pg : sorted_pages) {
        if (pg >= STRPOOL_BASE && pg < STRPOOL_BASE + STRPOOL_SIZE)
            continue;
        bool is_stack_pg = (pg >= STACK_BASE && pg < STACK_BASE + STACK_SIZE);
        const uint8_t* lhs = expected.base_ + pg;
        const uint8_t* rhs = actual.base_ + pg;
        if (!is_stack_pg && std::memcmp(lhs, rhs, ps) == 0)
            continue;
        for (uint32_t i = 0; i < ps; ++i) {
            uint32_t addr = pg + i;
            // Below STACK_INIT_SP + 8 is the callee frame plus PPC32 EABI LR-save slot (+4).
            if (is_stack_pg && addr < STACK_INIT_SP + 8u)
                continue;
            if (lhs[i] != rhs[i]) {
                diffs.push_back({addr, lhs[i], rhs[i]});
                if (diffs.size() >= max_diffs)
                    return diffs;
            }
        }
    }
    return diffs;
}

} // namespace botw::oracle
