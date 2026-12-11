#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>

#include "botw/abi.h"
#include "botw/mem.h"
#include "guest_arena.h"
#include "ppc_vm.h"
#include "rpx_loader.h"

namespace {

using namespace botw::oracle;

int g_failures = 0;

#define CHECK(cond, msg)                                                                           \
    do {                                                                                           \
        if (!(cond)) {                                                                             \
            std::cerr << "FAIL [" << __LINE__ << "]: " << (msg) << "\n";                           \
            ++g_failures;                                                                          \
        }                                                                                          \
    } while (0)

void append_be32(std::vector<uint8_t>& buf, uint32_t w) {
    buf.push_back(static_cast<uint8_t>(w >> 24));
    buf.push_back(static_cast<uint8_t>((w >> 16) & 0xFFu));
    buf.push_back(static_cast<uint8_t>((w >> 8) & 0xFFu));
    buf.push_back(static_cast<uint8_t>(w & 0xFFu));
}

void test_sha256() {
    const char* s = "abc";
    std::string h = sha256_hex(reinterpret_cast<const uint8_t*>(s), 3);
    CHECK(h == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
          "sha256('abc') mismatch: " + h);
}

void test_ppc_xorshift_and_memory_diff() {
    // Synthetic PPC32 function at 0x02001000:
    //   lwz r4, 0(r3)      ; 0x80830000
    //   addi r4, r4, 7     ; 0x38840007
    //   stw r4, 4(r3)      ; 0x90830004
    //   mr r3, r4          ; 0x7c832378 (or r3, r4, r4)
    //   blr                ; 0x4e800020
    std::vector<uint8_t> code;
    append_be32(code, 0x80830000u);
    append_be32(code, 0x38840007u);
    append_be32(code, 0x90830004u);
    append_be32(code, 0x7c832378u);
    append_be32(code, 0x4e800020u);

    GuestArena a, b;
    std::string err;
    CHECK(a.init(nullptr, err), "arena a init: " + err);
    CHECK(b.init(nullptr, err), "arena b init: " + err);
    a.map_extra_region(0x02001000u, code.data(), static_cast<uint32_t>(code.size()), false);

    uint8_t seed[64] = {};
    uint32_t v0 = __builtin_bswap32(0x12345678u);
    std::memcpy(seed, &v0, 4);
    a.begin_iteration(seed, sizeof(seed), nullptr, 0);
    b.begin_iteration(seed, sizeof(seed), nullptr, 0);

    PPCState st{};
    st.r[1] = GuestArena::STACK_INIT_SP;
    st.r[3] = GuestArena::HEAP_BASE;
    PPCVM vm;
    CoverageTracker cov;
    VMResult res =
        vm.run(a, st, 0x02001000u, 0x02001000u + static_cast<uint32_t>(code.size()), nullptr, &cov);
    CHECK(res.ok, "vm run failed: " + res.error);
    CHECK(st.r[3] == 0x1234567Fu, "wrong r3 result");
    CHECK(cov.executed_pcs.size() == 5, "expected 5 covered instructions");

    // Now execute equivalent C++ via be<u32> on arena b
    botw_bind_runtime(b.base(), GuestArena::STACK_INIT_SP, nullptr);
    struct Pair {
        botw::be<u32> in;
        botw::be<u32> out;
    };
    BOTW_CHECK_SIZE(Pair, 8);
    uint32_t fault = 0;
    bool cok = b.run_guarded(
        [&]() {
            auto* p = botw::guest_to_host<Pair>(GuestArena::HEAP_BASE);
            u32 val = p->in + 7u;
            p->out = val;
        },
        fault);
    CHECK(cok, "candidate faulted");
    auto diffs = GuestArena::diff_dirty(a, b);
    CHECK(diffs.empty(), "expected zero memory diffs for matching implementation");

    // Deliberate bug: write +8 instead of +7 -> diff_dirty MUST catch it!
    bool cok2 = b.run_guarded(
        [&]() {
            auto* p = botw::guest_to_host<Pair>(GuestArena::HEAP_BASE);
            p->out = p->in + 8u;
        },
        fault);
    CHECK(cok2, "buggy candidate faulted");
    auto diffs2 = GuestArena::diff_dirty(a, b);
    CHECK(!diffs2.empty() && diffs2[0].addr == GuestArena::HEAP_BASE + 7u,
          "expected diff_dirty to detect 1-byte mutation at +7");

    // Verify COW reset cleanly restores pages
    a.end_iteration();
    b.end_iteration();
    CHECK(a.r32(GuestArena::HEAP_BASE + 4u) == 0u, "COW reset failed to restore heap page");
}

void test_ppc_paired_singles_and_calls() {
    // Synthetic PPC32 paired-single add + external bl (saving/restoring LR like a real non-leaf):
    //   mflr r12                ; 0x7d8802a6
    //   psq_l f1, 0(r3), 0, 0   ; op=56, rd=1, ra=3, W=0, I=0, d=0
    //   psq_l f2, 8(r3), 0, 0
    //   ps_add f1, f1, f2       ; op=4, rd=1, ra=1, rb=2, xo5=21
    //   psq_st f1, 16(r3), 0, 0
    //   bl +0x100               ; external call to 0x02002114 -> (18<<26)|0x101
    //   mtlr r12                ; 0x7d8803a6
    //   blr                     ; 0x4e800020
    std::vector<uint8_t> code;
    append_be32(code, 0x7d8802a6u);
    append_be32(code, (56u << 26) | (1u << 21) | (3u << 16) | 0u);
    append_be32(code, (56u << 26) | (2u << 21) | (3u << 16) | 8u);
    append_be32(code, (4u << 26) | (1u << 21) | (1u << 16) | (2u << 11) | (21u << 1));
    append_be32(code, (60u << 26) | (1u << 21) | (3u << 16) | 16u);
    append_be32(code, (18u << 26) | 0x101u);
    append_be32(code, 0x7d8803a6u);
    append_be32(code, 0x4e800020u);

    GuestArena a;
    std::string err;
    CHECK(a.init(nullptr, err), "arena init: " + err);
    a.map_extra_region(0x02002000u, code.data(), static_cast<uint32_t>(code.size()), false);

    uint8_t seed[64] = {};
    float vals[4] = {1.5f, -2.25f, 3.0f, 4.75f};
    for (int i = 0; i < 4; ++i) {
        uint32_t u;
        std::memcpy(&u, &vals[i], 4);
        u = __builtin_bswap32(u);
        std::memcpy(seed + i * 4, &u, 4);
    }
    a.begin_iteration(seed, sizeof(seed), nullptr, 0);

    PPCState st{};
    st.r[1] = GuestArena::STACK_INIT_SP;
    st.r[3] = GuestArena::HEAP_BASE;
    PPCVM vm;
    uint32_t seen_target = 0;
    VMResult res = vm.run(a, st, 0x02002000u, 0x02002000u + static_cast<uint32_t>(code.size()),
                          [&](uint32_t target, bool /*is_tail*/, PPCState& s) {
                              seen_target = target;
                              s.r[3] = 0xCAFEu;
                          });
    CHECK(res.ok, "ps vm run failed: " + res.error);
    CHECK(seen_target == 0x02002114u, "external call target mismatch");
    CHECK(st.r[3] == 0xCAFEu, "mock call return mismatch");
    uint32_t o0 = a.r32(GuestArena::HEAP_BASE + 16u);
    uint32_t o1 = a.r32(GuestArena::HEAP_BASE + 20u);
    float f0, f1;
    std::memcpy(&f0, &o0, 4);
    std::memcpy(&f1, &o1, 4);
    CHECK(f0 == 4.5f && f1 == 2.5f, "paired-single add result mismatch");
}

void test_gptr_and_guest_local() {
    GuestArena a;
    std::string err;
    CHECK(a.init(nullptr, err), "arena init: " + err);
    a.begin_iteration(nullptr, 0, nullptr, 0);
    botw_bind_runtime(a.base(), GuestArena::STACK_INIT_SP, nullptr);

    struct Node {
        botw::be<u32> val;
        botw::gptr<Node> next;
    };
    BOTW_CHECK_SIZE(Node, 8);
    BOTW_CHECK_OFFSET(Node, next, 4);

    uint32_t fault = 0;
    bool ok = a.run_guarded(
        [&]() {
            auto* n0 = botw::guest_to_host<Node>(GuestArena::HEAP_BASE);
            auto* n1 = botw::guest_to_host<Node>(GuestArena::HEAP_BASE + 16u);
            n0->val = 42u;
            n0->next = n1;
            n1->val = 99u;
            CHECK(n0->next->val == 99u, "gptr deref mismatch");
            {
                botw::GuestLocal<Node> loc;
                loc->val = 777u;
                CHECK(loc.guest_ptr().raw() < GuestArena::STACK_INIT_SP,
                      "GuestLocal not on guest stack");
                CHECK(loc->val == 777u, "GuestLocal value mismatch");
            }
            CHECK(botw_guest_sp == GuestArena::STACK_INIT_SP, "GuestLocal did not restore SP");
            {
                botw::GuestCString cs("HelloBotW");
                CHECK(std::strcmp(cs.cstr(), "HelloBotW") == 0, "GuestCString content mismatch");
                CHECK(botw::host_to_guest(cs.cstr()) < GuestArena::STACK_INIT_SP,
                      "GuestCString not on guest stack");
            }
            CHECK(botw_guest_sp == GuestArena::STACK_INIT_SP, "GuestCString did not restore SP");
        },
        fault);
    CHECK(ok, "gptr/GuestLocal test faulted");
}

void test_bss_seeding_and_large_heap() {
    GuestArena a, b;
    std::string err;
    CHECK(a.init(nullptr, err), "arena a init: " + err);
    CHECK(b.init(nullptr, err), "arena b init: " + err);

    constexpr uint32_t BSS_BASE = 0x10400000u;
    uint8_t init_data[32] = {};
    uint32_t nonzero_be = __builtin_bswap32(0xDEADBEEFu);
    std::memcpy(init_data + 0x14u, &nonzero_be, 4);
    a.map_extra_region(BSS_BASE, init_data, sizeof(init_data), true);
    b.map_extra_region(BSS_BASE, init_data, sizeof(init_data), true);
    a.register_bss_range(BSS_BASE, sizeof(init_data));
    b.register_bss_range(BSS_BASE, sizeof(init_data));
    CHECK(a.is_zero_writable_global(BSS_BASE + 0x10u), "expected zero writable global");
    CHECK(!a.is_zero_writable_global(BSS_BASE + 0x14u), "non-zero .data word must not be seeded");
    CHECK(!a.is_bss_addr(GuestArena::HEAP_BASE), "heap addr must not be .bss");

    a.begin_iteration(nullptr, 0, nullptr, 0);
    b.begin_iteration(nullptr, 0, nullptr, 0);
    std::vector<std::pair<uint32_t, uint32_t>> writes = {
        {BSS_BASE + 0x10u, GuestArena::HEAP_BASE},
        {BSS_BASE + 0x14u, GuestArena::HEAP_BASE},
    };
    a.seed_bss_words(writes);
    b.seed_bss_words(writes);
    CHECK(a.r32(BSS_BASE + 0x10u) == GuestArena::HEAP_BASE, "seeded .bss readback mismatch");
    CHECK(a.r32(BSS_BASE + 0x14u) == 0xDEADBEEFu, "non-zero .data word must remain untouched");
    CHECK(GuestArena::diff_dirty(a, b).empty(), "seeded .bss must not appear dirty before writes");

    // Verify high-offset heap access (>64 KiB and >384 KiB) succeeds without faulting
    uint32_t fault = 0;
    bool ok_a = a.run_guarded(
        [&]() {
            a.w32(GuestArena::HEAP_BASE + 0x10000u, 0x12345678u);
            a.w32(GuestArena::HEAP_BASE + 0x60000u, 0xCAFEBABEu);
        },
        fault);
    bool ok_b = b.run_guarded(
        [&]() {
            b.w32(GuestArena::HEAP_BASE + 0x10000u, 0x12345678u);
            b.w32(GuestArena::HEAP_BASE + 0x60000u, 0xCAFEBABEu);
        },
        fault);
    CHECK(ok_a && ok_b, "high-offset heap write faulted");
    CHECK(GuestArena::diff_dirty(a, b).empty(), "matching high-offset heap writes should not diff");

    // Verify end_iteration restores seeded .bss back to 0
    a.end_iteration();
    b.end_iteration();
    CHECK(a.r32(BSS_BASE + 0x10u) == 0u, "end_iteration did not restore seeded .bss to 0");
    CHECK(a.r32(GuestArena::HEAP_BASE + 0x10000u) == 0u, "end_iteration did not restore high heap");
    CHECK(a.r32(GuestArena::HEAP_BASE + 0x60000u) == 0u, "end_iteration did not restore 384 KiB+");
}

void test_ppc_lwarx_stwcx_and_frsqrte() {
    // Synthetic PPC32:
    //   lwarx r4, 0, r3        ; (31<<26)|(4<<21)|(0<<16)|(3<<11)|(20<<1)
    //   addi r4, r4, 1         ; 0x38840001
    //   stwcx. r4, 0, r3       ; (31<<26)|(4<<21)|(0<<16)|(3<<11)|(150<<1)|1
    //   frsqrte f1, f1         ; (63<<26)|(1<<21)|(1<<11)|(26<<1)
    //   blr                    ; 0x4e800020
    std::vector<uint8_t> code;
    append_be32(code, (31u << 26) | (4u << 21) | (0u << 16) | (3u << 11) | (20u << 1));
    append_be32(code, 0x38840001u);
    append_be32(code, (31u << 26) | (4u << 21) | (0u << 16) | (3u << 11) | (150u << 1) | 1u);
    append_be32(code, (63u << 26) | (1u << 21) | (1u << 11) | (26u << 1));
    append_be32(code, 0x4e800020u);

    GuestArena a;
    std::string err;
    CHECK(a.init(nullptr, err), "arena init: " + err);
    a.map_extra_region(0x02003000u, code.data(), static_cast<uint32_t>(code.size()), false);

    uint8_t seed[64] = {};
    uint32_t v0 = __builtin_bswap32(41u);
    std::memcpy(seed, &v0, 4);
    a.begin_iteration(seed, sizeof(seed), nullptr, 0);

    PPCState st{};
    st.r[1] = GuestArena::STACK_INIT_SP;
    st.r[3] = GuestArena::HEAP_BASE;
    st.f[1] = 4.0;
    PPCVM vm;
    VMResult res =
        vm.run(a, st, 0x02003000u, 0x02003000u + static_cast<uint32_t>(code.size()), nullptr);
    CHECK(res.ok, "lwarx/frsqrte vm run failed: " + res.error);
    CHECK(a.r32(GuestArena::HEAP_BASE) == 42u, "lwarx/stwcx. increment mismatch");
    CHECK(std::fabs(st.f[1] - 0.5) < 1e-6, "frsqrte(4.0) mismatch");
}

} // namespace

int main() {
    test_sha256();
    test_ppc_xorshift_and_memory_diff();
    test_ppc_paired_singles_and_calls();
    test_gptr_and_guest_local();
    test_bss_seeding_and_large_heap();
    test_ppc_lwarx_stwcx_and_frsqrte();
    if (g_failures == 0) {
        std::cout << "test_oracle: ALL PASSED\n";
        return 0;
    }
    std::cerr << "test_oracle: " << g_failures << " FAILURE(S)\n";
    return 1;
}
