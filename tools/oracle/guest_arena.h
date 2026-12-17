#pragma once

#include <csetjmp>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

#include "rpx_loader.h"

namespace botw::oracle {

struct MemDiff {
    uint32_t addr = 0;
    uint8_t expected = 0;
    uint8_t actual = 0;
};

// Sparse 4 GiB virtual guest memory arena backed by mmap(PROT_NONE).
// Uses async-signal-safe page-fault COW tracking so resetting between fuzz iterations
// only restores the handful of host pages actually written.
class GuestArena {
  public:
    static constexpr uint32_t STRPOOL_BASE = 0x7FEE0000u;
    static constexpr uint32_t STRPOOL_SIZE = 0x00020000u; // 128 KiB candidate string literal pool
    static constexpr uint32_t STACK_BASE = 0x7FF00000u;
    static constexpr uint32_t STACK_SIZE = 0x00100000u; // 1 MiB
    static constexpr uint32_t STACK_INIT_SP = 0x7FFFC000u;

    static constexpr uint32_t HEAP_BASE = 0x88000000u;
    static constexpr uint32_t HEAP_SIZE = 0x00080000u; // 512 KiB fuzzed object arena

    static constexpr size_t MAX_DIRTY_PAGES = 16384;

    GuestArena();
    ~GuestArena();

    GuestArena(const GuestArena&) = delete;
    GuestArena& operator=(const GuestArena&) = delete;

    bool init(const RpxImage* rpx, std::string& error);
    void map_extra_region(uint32_t guest_addr, const uint8_t* data, uint32_t size, bool writable);
    void register_bss_range(uint32_t guest_addr, uint32_t size);
    bool is_bss_addr(uint32_t addr) const;
    bool is_zero_writable_global(uint32_t addr) const;

    void begin_iteration(const uint8_t* heap_seed, uint32_t heap_bytes, const uint8_t* stack_seed,
                         uint32_t stack_bytes);
    void seed_bss_words(const std::vector<std::pair<uint32_t, uint32_t>>& writes);
    void seed_trace_bytes(uint32_t guest_addr, const uint8_t* data, uint32_t len);
    void end_iteration();

    // Execute `fn` with hardware SIGSEGV/SIGBUS trapping + async-signal-safe COW tracking.
    bool run_guarded(const std::function<void()>& fn, uint32_t& fault_addr);

    uint8_t* base() const { return base_; }
    size_t page_size() const { return page_size_; }
    bool is_mapped(uint32_t addr) const {
        return (page_flags_[addr >> page_shift_] & FLAG_MAPPED) != 0;
    }

    uint8_t r8(uint32_t a) const { return base_[a]; }
    uint16_t r16(uint32_t a) const;
    uint32_t r32(uint32_t a) const;
    uint64_t r64(uint32_t a) const;
    void w8(uint32_t a, uint8_t v) { base_[a] = v; }
    void w16(uint32_t a, uint16_t v);
    void w32(uint32_t a, uint32_t v);
    void w64(uint32_t a, uint64_t v);

    static std::vector<MemDiff> diff_dirty(const GuestArena& expected, const GuestArena& actual,
                                           size_t max_diffs = 32);

  private:
    static constexpr uint8_t FLAG_WRITABLE = 1;
    static constexpr uint8_t FLAG_DIRTY = 2;
    static constexpr uint8_t FLAG_MAPPED = 4;

    bool handle_fault_signal_safe(uintptr_t host_addr);
    static void fault_signal_handler(int sig, void* si_void, void* uctx);

    uint8_t* base_ = nullptr;
    size_t page_size_ = 4096;
    uint32_t page_shift_ = 12;
    std::vector<uint8_t> page_flags_; // indexed by (guest_addr >> page_shift_)
    std::vector<uint32_t> dirty_buf_;
    volatile size_t dirty_count_ = 0;
    std::unordered_map<uint32_t, std::vector<uint8_t>> clean_pages_;
    std::vector<std::pair<uint32_t, uint32_t>> bss_ranges_;
    std::vector<uint32_t> patched_bss_addrs_;
    std::unordered_map<uint32_t, std::vector<uint8_t>> saved_trace_pages_;
    std::vector<uint32_t> temp_trace_pages_;
};

} // namespace botw::oracle
