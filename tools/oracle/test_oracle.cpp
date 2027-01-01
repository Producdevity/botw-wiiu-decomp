#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>

#include "allocation_input.h"
#include "botw/abi.h"
#include "botw/mem.h"
#include "fuzz_hints.h"
#include "guest_arena.h"
#include "ppc_vm.h"
#include "rpx_loader.h"
#include "trace_format.h"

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

// Builds a function that keeps r29..r31 with out-of-line helpers, overwrites them, and calls `bl`
// targets at +0x80 (save) and +0xC0 (restore).
struct RegisterHelperRun {
    VMResult result;
    PPCState state;
    std::vector<uint32_t> targets;
};

RegisterHelperRun run_register_helpers(bool link_register, bool damaged) {
    constexpr uint32_t BASE = 0x02002000u;
    auto d_form = [](uint32_t op, uint32_t rd, uint32_t ra, int32_t d) {
        return (op << 26) | (rd << 21) | (ra << 16) | (static_cast<uint32_t>(d) & 0xFFFFu);
    };
    std::vector<uint8_t> code;
    auto pad_to = [&](size_t size) {
        while (code.size() < size)
            append_be32(code, 0u);
    };
    append_be32(code, 0x7C0802A6u);           // mflr r0
    append_be32(code, 0x7C2B0B78u);           // mr r11, r1
    append_be32(code, d_form(37, 1, 1, -32)); // stwu r1, -32(r1)
    append_be32(code, (18u << 26) | 0x75u);   // bl save
    append_be32(code, d_form(14, 29, 0, 1));  // li r29, 1
    append_be32(code, d_form(14, 30, 0, 2));  // li r30, 2
    append_be32(code, d_form(14, 31, 0, 3));  // li r31, 3
    append_be32(code, d_form(14, 3, 3, 5));   // addi r3, r3, 5
    append_be32(code, d_form(14, 11, 1, 32)); // addi r11, r1, 32
    if (link_register) {
        append_be32(code, (18u << 26) | 0x9Cu); // b restore
    } else {
        append_be32(code, (18u << 26) | 0x9Du);  // bl restore
        append_be32(code, d_form(14, 1, 11, 0)); // addi r1, r11, 0
        append_be32(code, 0x7C0803A6u);          // mtlr r0
        append_be32(code, 0x4E800020u);          // blr
    }
    const uint32_t span = static_cast<uint32_t>(code.size());

    pad_to(0x80);
    append_be32(code, d_form(36, 29, 11, -12));
    append_be32(code, d_form(36, 30, 11, damaged ? -16 : -8));
    append_be32(code, d_form(36, 31, 11, -4));
    if (link_register) {
        append_be32(code, d_form(36, 0, 11, 4)); // stw r0, 4(r11)
        append_be32(code, 0x7FE802A6u);          // mflr r31
    }
    append_be32(code, 0x4E800020u);

    pad_to(0xC0);
    append_be32(code, d_form(32, 29, 11, -12));
    append_be32(code, d_form(32, 30, 11, -8));
    if (link_register)
        append_be32(code, d_form(32, 0, 11, 4)); // lwz r0, 4(r11)
    append_be32(code, d_form(32, 31, 11, -4));
    if (link_register) {
        append_be32(code, 0x7C0803A6u); // mtlr r0
        append_be32(code, 0x7D615B78u); // mr r1, r11
    }
    append_be32(code, 0x4E800020u);

    GuestArena a;
    std::string err;
    CHECK(a.init(nullptr, err), "arena init: " + err);
    a.map_extra_region(BASE, code.data(), static_cast<uint32_t>(code.size()), false);
    a.begin_iteration(nullptr, 0, nullptr, 0);

    RegisterHelperRun run;
    run.state.r[1] = GuestArena::STACK_INIT_SP;
    run.state.r[3] = 37;
    for (uint32_t reg = 29; reg < 32; ++reg)
        run.state.r[reg] = 100 + reg;
    PPCVM vm;
    run.result =
        vm.run(a, run.state, BASE, BASE + span, [&](uint32_t target, bool /*is_tail*/, PPCState&) {
            run.targets.push_back(target - BASE);
        });
    return run;
}

void test_ppc_register_save_helpers() {
    for (bool link_register : {false, true}) {
        const RegisterHelperRun run = run_register_helpers(link_register, false);
        CHECK(run.result.ok, "register helper run failed: " + run.result.error);
        CHECK(run.targets.empty() && run.result.calls.empty(), "register helper was mocked");
        CHECK(run.state.r[3] == 42u, "register helper changed the return value");
        CHECK(run.state.r[1] == GuestArena::STACK_INIT_SP, "stack pointer was not restored");
        for (uint32_t reg = 29; reg < 32; ++reg)
            CHECK(run.state.r[reg] == 100u + reg, "register was not restored");

        // Code that only resembles a helper is still an external call.
        const RegisterHelperRun other = run_register_helpers(link_register, true);
        CHECK(!other.targets.empty() && other.targets[0] == 0x80u, "similar code was executed");
    }
}

void test_ppc_signalling_nan_copies() {
    // lfs, stfs, psq_l and psq_st move the bits of a NaN unchanged; only arithmetic makes a
    // signalling NaN quiet:
    //   lfs f1, 0(r3)
    //   stfs f1, 16(r3)
    //   psq_l f2, 0(r3), 0, 0
    //   psq_st f2, 20(r3), 0, 0
    //   fadds f3, f1, f1
    //   stfs f3, 28(r3)
    //   blr
    std::vector<uint8_t> code;
    append_be32(code, (48u << 26) | (1u << 21) | (3u << 16));
    append_be32(code, (52u << 26) | (1u << 21) | (3u << 16) | 16u);
    append_be32(code, (56u << 26) | (2u << 21) | (3u << 16));
    append_be32(code, (60u << 26) | (2u << 21) | (3u << 16) | 20u);
    append_be32(code, (59u << 26) | (3u << 21) | (1u << 16) | (1u << 11) | (21u << 1));
    append_be32(code, (52u << 26) | (3u << 21) | (3u << 16) | 28u);
    append_be32(code, 0x4e800020u);

    GuestArena a;
    std::string err;
    CHECK(a.init(nullptr, err), "arena init: " + err);
    a.map_extra_region(0x02002000u, code.data(), static_cast<uint32_t>(code.size()), false);

    std::vector<uint8_t> seed;
    append_be32(seed, 0x7f812345u);
    append_be32(seed, 0xff800001u);
    seed.resize(64);
    a.begin_iteration(seed.data(), static_cast<uint32_t>(seed.size()), nullptr, 0);

    PPCState st{};
    st.r[1] = GuestArena::STACK_INIT_SP;
    st.r[3] = GuestArena::HEAP_BASE;
    PPCVM vm;
    VMResult res = vm.run(a, st, 0x02002000u, 0x02002000u + static_cast<uint32_t>(code.size()),
                          [](uint32_t, bool, PPCState&) {});
    CHECK(res.ok, "signalling NaN vm run failed: " + res.error);
    CHECK(a.r32(GuestArena::HEAP_BASE + 16u) == 0x7f812345u, "lfs/stfs must keep the NaN bits");
    CHECK(a.r32(GuestArena::HEAP_BASE + 20u) == 0x7f812345u, "psq_st must keep the ps0 NaN bits");
    CHECK(a.r32(GuestArena::HEAP_BASE + 24u) == 0xff800001u, "psq_st must keep the ps1 NaN bits");
    CHECK(a.r32(GuestArena::HEAP_BASE + 28u) == 0x7fc12345u, "fadds must make the NaN quiet");

    BotwCallArgs io{};
    int gi = 0, fi = 0;
    float in;
    const uint32_t bits = 0x7f812345u;
    std::memcpy(&in, &bits, sizeof(in));
    botw::abi::pack_arg(io, gi, fi, in);
    gi = fi = 0;
    const float out = botw::abi::unpack_arg<float>(io, gi, fi);
    CHECK(std::memcmp(&out, &bits, sizeof(out)) == 0, "a float argument must keep the NaN bits");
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

void test_func_hints_and_msg_const_seeding() {
    // Synthetic PPC32 function exercising lis+addi / lis+ori for MessageType IDs,
    // general .text/.bss pointers (which must be filtered out), and cmpwi/cmplwi.
    std::vector<uint8_t> code;
    // lis r11, 0x0300 ; addi r11, r11, 3  -> 0x03000003 (MessageType)
    append_be32(code, (15u << 26) | (11u << 21) | 0x0300u);
    append_be32(code, (14u << 26) | (11u << 21) | (11u << 16) | 3u);
    // lis r10, 0x0800 ; ori r10, r10, 3   -> 0x08000003 (MessageType)
    append_be32(code, (15u << 26) | (10u << 21) | 0x0800u);
    append_be32(code, (24u << 26) | (10u << 21) | (10u << 16) | 3u);
    // lis r9, 0x0211  ; addi r9, r9, 0x2794 -> 0x02112794 (.text addr, filtered)
    append_be32(code, (15u << 26) | (9u << 21) | 0x0211u);
    append_be32(code, (14u << 26) | (9u << 21) | (9u << 16) | 0x2794u);
    // lis r8, 0x1040  ; addi r8, r8, 0x10 -> 0x10400010 (.bss addr, filtered)
    append_be32(code, (15u << 26) | (8u << 21) | 0x1040u);
    append_be32(code, (14u << 26) | (8u << 21) | (8u << 16) | 0x0010u);
    // cmplwi r3, 7 -> jump-table range 0..8
    append_be32(code, (10u << 26) | (3u << 16) | 7u);
    // blr
    append_be32(code, 0x4e800020u);

    GuestArena a;
    std::string err;
    CHECK(a.init(nullptr, err), "arena init: " + err);
    a.map_extra_region(0x02004000u, code.data(), static_cast<uint32_t>(code.size()), false);

    FunctionHints hints =
        collect_func_hints(a, 0x02004000u, 0x02004000u + static_cast<uint32_t>(code.size()));
    auto has_const = [&](uint32_t v) {
        return std::find(hints.consts.begin(), hints.consts.end(), v) != hints.consts.end();
    };
    CHECK(has_const(0x03000003u), "expected 0x03000003 MessageType constant to be harvested");
    CHECK(has_const(0x08000003u), "expected 0x08000003 MessageType constant to be harvested");
    CHECK(!has_const(0x02112794u), "general .text address must not be harvested as const");
    CHECK(!has_const(0x10400010u), ".bss address must not be harvested as const");
    for (uint32_t k = 0u; k <= 8u; ++k) {
        CHECK(has_const(k), "expected cmplwi jump-table range 0..8 to be harvested");
    }

    // Verify msg_const_iter (iter % 31 == 0) seeds BOTH forward heap pointers and scalar
    // constants at +0, while keeping safe small counts at +4/+12.
    std::vector<uint8_t> buf(4096);
    SplitMix64 rng(0x12345678ull);
    fill_heap_seed(buf, rng, 31u, hints.consts, hints.rodata_strs);
    bool saw_ptr_at_0 = false;
    bool saw_msg_const_at_0 = false;
    bool safe_counts_ok = true;
    for (size_t i = 0; i < buf.size(); i += 4) {
        uint32_t raw;
        std::memcpy(&raw, buf.data() + i, 4);
        uint32_t v = __builtin_bswap32(raw);
        if (i % 16 == 0) {
            if (v >= GuestArena::HEAP_BASE && v < GuestArena::HEAP_BASE + buf.size())
                saw_ptr_at_0 = true;
            if (v == 0x03000003u || v == 0x08000003u)
                saw_msg_const_at_0 = true;
        } else if (i % 16 == 4 || i % 16 == 12) {
            if (v != 0u && v != 1u && v != 2u && v != 0xFFFFFFFFu)
                safe_counts_ok = false;
        }
    }
    CHECK(saw_ptr_at_0, "msg_const_iter must retain valid forward heap pointers at +0");
    CHECK(saw_msg_const_at_0, "msg_const_iter must seed harvested scalar constants at +0");
    CHECK(safe_counts_ok, "msg_const_iter must keep safe small counts at +4/+12");

    // Verify const_hint_iter (iter % 29 == 0) keeps +0 strictly acyclic pointers or null.
    fill_heap_seed(buf, rng, 29u, hints.consts, hints.rodata_strs);
    bool const_iter_acyclic = true;
    for (size_t i = 0; i < buf.size(); i += 16) {
        uint32_t raw;
        std::memcpy(&raw, buf.data() + i, 4);
        uint32_t v = __builtin_bswap32(raw);
        if (v != 0u && v <= GuestArena::HEAP_BASE + i)
            const_iter_acyclic = false;
    }
    CHECK(const_iter_acyclic, "const_hint_iter must keep +0 strictly forward-only or null");

    // Verify compute_mock_return on iter % 31 == 0 produces both heap pointers and const hints.
    bool mock_saw_ptr = false;
    bool mock_saw_const = false;
    for (uint32_t seq = 0; seq < 64u; ++seq) {
        uint32_t r3 = 0, r4 = 0;
        double f1 = 0.0;
        compute_mock_return(0xCAFEBABEull, 31u, seq, 0x02004000u, &hints.consts, nullptr, r3, r4,
                            f1);
        if (r3 >= GuestArena::HEAP_BASE && r3 < GuestArena::HEAP_BASE + 0x4000u)
            mock_saw_ptr = true;
        if (r3 == 0x03000003u || r3 == 0x08000003u)
            mock_saw_const = true;
    }
    CHECK(mock_saw_ptr, "compute_mock_return on msg_const_iter must return valid heap pointers");
    CHECK(mock_saw_const, "compute_mock_return on msg_const_iter must return harvested constants");
}

void test_large_rodata_str_hints() {
    // Map 64 distinct C-strings in synthetic .rodata (0x10010000) and reference all of them.
    constexpr uint32_t RODATA_BASE = 0x10010000u;
    constexpr size_t NUM_STRS = 64u;
    std::vector<uint8_t> rodata(NUM_STRS * 16u, 0);
    std::vector<uint8_t> code;
    for (size_t i = 0; i < NUM_STRS; ++i) {
        char tmp[16];
        std::snprintf(tmp, sizeof(tmp), "quest_%02zu", i);
        std::memcpy(rodata.data() + i * 16u, tmp, std::strlen(tmp) + 1);
        uint32_t off = static_cast<uint32_t>(i * 16u);
        // lis r4, 0x1001 ; addi r4, r4, off
        append_be32(code, (15u << 26) | (4u << 21) | 0x1001u);
        append_be32(code, (14u << 26) | (4u << 21) | (4u << 16) | (off & 0xFFFFu));
    }
    append_be32(code, 0x4e800020u);

    GuestArena a;
    std::string err;
    CHECK(a.init(nullptr, err), "arena init: " + err);
    a.map_extra_region(RODATA_BASE, rodata.data(), static_cast<uint32_t>(rodata.size()), false);
    a.map_extra_region(0x02005000u, code.data(), static_cast<uint32_t>(code.size()), false);

    FunctionHints hints =
        collect_func_hints(a, 0x02005000u, 0x02005000u + static_cast<uint32_t>(code.size()));
    CHECK(hints.rodata_strs.size() == NUM_STRS,
          "expected all 64 .rodata string hints (>16 old cap) to be harvested");

    // Verify str_hint_iter places valid heap pointers at +4 (for sead::SafeString::mVtable) and
    // safe small counts at +12, while sweeping across all 64 harvested string pointers at slot +0.
    std::unordered_set<uint32_t> seen_at_slot0;
    std::vector<uint8_t> buf(1024);
    bool vtable_at_4_ok = true;
    bool safe_counts_at_12_ok = true;
    for (uint32_t it = 2u; it < 2000u; ++it) {
        if ((it % 23u) != 0u && (it % 7u) != 0u)
            continue;
        SplitMix64 rng(0xB070208ull ^ (uint64_t(it) * 0x517cc1b727220a95ull));
        fill_heap_seed(buf, rng, it, hints.consts, hints.rodata_strs);
        uint32_t raw;
        std::memcpy(&raw, buf.data(), 4);
        uint32_t v = __builtin_bswap32(raw);
        if (v >= RODATA_BASE && v < RODATA_BASE + rodata.size())
            seen_at_slot0.insert(v);
        std::memcpy(&raw, buf.data() + 4, 4);
        uint32_t v4 = __builtin_bswap32(raw);
        if (v4 < GuestArena::HEAP_BASE || v4 >= GuestArena::HEAP_BASE + buf.size())
            vtable_at_4_ok = false;
        std::memcpy(&raw, buf.data() + 12, 4);
        uint32_t v12 = __builtin_bswap32(raw);
        if (v12 != 0u && v12 != 1u && v12 != 2u && v12 != 0xFFFFFFFFu)
            safe_counts_at_12_ok = false;
    }
    CHECK(seen_at_slot0.size() == NUM_STRS,
          "str_hint_iter sweep must cover all 64 harvested string pointers within 2000 iters");
    CHECK(vtable_at_4_ok, "str_hint_iter must place valid heap pointers at +4 for SafeString vtbl");
    CHECK(safe_counts_at_12_ok, "str_hint_iter must keep safe small counts at +12");

    // Verify compute_mock_return biases r3 toward valid heap pointers on str_hint_iter.
    uint32_t heap_ptr_count = 0;
    for (uint32_t seq = 0; seq < 64u; ++seq) {
        uint32_t r3 = 0, r4 = 0;
        double f1 = 0.0;
        compute_mock_return(0xDEADBEEFull, 23u, seq, 0x02005000u, nullptr, &hints.rodata_strs, r3,
                            r4, f1);
        if (r3 >= GuestArena::HEAP_BASE && r3 < GuestArena::HEAP_BASE + 0x4000u)
            ++heap_ptr_count;
    }
    CHECK(heap_ptr_count >= 32u,
          "compute_mock_return on str_hint_iter must bias r3 toward valid heap pointers");
}

void test_ppc_lswi_stswi_mftb_tw() {
    // 0x02006000:
    //   lswi r5, r3, 6     ; copy 6 bytes from [r3] into r5..r6 (zeroing low 16b of r6)
    //   stswi r5, r4, 6    ; write 6 bytes from r5..r6 to [r4]
    //   mftb r7, 268       ; read lower timebase into r7
    //   tw 4, r3, r4       ; trap if r3 == r4
    //   blr
    std::vector<uint8_t> code;
    append_be32(code, 0x7CA334AAu);
    append_be32(code, 0x7CA435AAu);
    append_be32(code, 0x7CEC42E6u);
    append_be32(code, 0x7C832008u);
    append_be32(code, 0x4E800020u);

    GuestArena a;
    std::string err;
    CHECK(a.init(nullptr, err), "arena init: " + err);
    a.map_extra_region(0x02006000u, code.data(), static_cast<uint32_t>(code.size()), false);

    uint8_t seed[64] = {};
    const uint8_t payload[6] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66};
    std::memcpy(seed, payload, 6);
    a.begin_iteration(seed, sizeof(seed), nullptr, 0);

    PPCState st{};
    st.r[1] = GuestArena::STACK_INIT_SP;
    st.r[3] = GuestArena::HEAP_BASE;
    st.r[4] = GuestArena::HEAP_BASE + 16u;
    PPCVM vm;
    VMResult res =
        vm.run(a, st, 0x02006000u, 0x02006000u + static_cast<uint32_t>(code.size()), nullptr);
    CHECK(res.ok && !res.faulted, "lswi/stswi/mftb/tw non-trapping run failed: " + res.error);
    CHECK(st.r[5] == 0x11223344u, "lswi r5 mismatch");
    CHECK(st.r[6] == 0x55660000u, "lswi r6 zero-pad mismatch");
    CHECK(st.r[7] > 0u, "mftb must return non-zero step counter");
    for (uint32_t i = 0; i < 6u; ++i) {
        CHECK(a.r8(GuestArena::HEAP_BASE + 16u + i) == payload[i], "stswi byte mismatch");
    }

    // With a call handler, the time comes from a mocked call that leaves other registers alone.
    a.begin_iteration(seed, sizeof(seed), nullptr, 0);
    PPCState mocked_st{};
    mocked_st.r[1] = GuestArena::STACK_INIT_SP;
    mocked_st.r[3] = GuestArena::HEAP_BASE;
    mocked_st.r[4] = GuestArena::HEAP_BASE + 16u;
    uint32_t time_target = 0;
    VMResult mocked_res =
        vm.run(a, mocked_st, 0x02006000u, 0x02006000u + static_cast<uint32_t>(code.size()),
               [&](uint32_t target, bool /*is_tail*/, PPCState& s) {
                   time_target = target;
                   s.r[3] = 0x1234u;
                   s.r[4] = 0u;
               });
    CHECK(mocked_res.ok && mocked_res.calls.size() == 1u, "mftb was not reported as a call");
    static_assert(PPCVM::READ_TIME_BASE_TARGET == botw::abi::kReadTimeBaseTarget,
                  "the oracle and candidates must use the same target");
    CHECK(time_target == PPCVM::READ_TIME_BASE_TARGET, "mftb call target mismatch");
    CHECK(mocked_st.r[7] == 0x1234u, "mftb must return the mocked time");
    CHECK(mocked_st.r[3] == GuestArena::HEAP_BASE && mocked_st.r[4] == GuestArena::HEAP_BASE + 16u,
          "mftb changed other registers");

    // Re-run with r3 == r4 so tw traps cleanly.
    a.begin_iteration(seed, sizeof(seed), nullptr, 0);
    PPCState trap_st{};
    trap_st.r[1] = GuestArena::STACK_INIT_SP;
    trap_st.r[3] = GuestArena::HEAP_BASE;
    trap_st.r[4] = GuestArena::HEAP_BASE;
    VMResult trap_res =
        vm.run(a, trap_st, 0x02006000u, 0x02006000u + static_cast<uint32_t>(code.size()), nullptr);
    CHECK(!trap_res.ok && trap_res.faulted, "tw with r3 == r4 must trap");

    // Verify count_reachable_insns excludes unreachable trailing blocks after blr.
    std::vector<uint8_t> dead_code;
    append_be32(dead_code, 0x38600001u); // li r3, 1
    append_be32(dead_code, 0x4E800020u); // blr
    append_be32(dead_code, 0x38600002u); // unreachable li r3, 2
    append_be32(dead_code, 0x60000000u); // unreachable nop
    a.map_extra_region(0x02007000u, dead_code.data(), static_cast<uint32_t>(dead_code.size()),
                       false);
    uint32_t reach = PPCVM::count_reachable_insns(a, 0x02007000u, 0x02007010u);
    CHECK(reach == 2u, "count_reachable_insns must exclude unreachable instructions after blr");

    // Verify count_reachable_insns prunes GHS stack placement-new null check (addi rD, r1, +imm;
    // cmpwi; beq).
    std::vector<uint8_t> stack_null_code;
    append_be32(stack_null_code, 0x38810010u); // addi r4, r1, 16
    append_be32(stack_null_code, 0x2C040000u); // cmpwi cr0, r4, 0
    append_be32(stack_null_code, 0x4182000Cu); // beq +12 (to dead block)
    append_be32(stack_null_code, 0x38600001u); // li r3, 1
    append_be32(stack_null_code, 0x4E800020u); // blr
    append_be32(stack_null_code, 0x38600000u); // dead: li r3, 0
    append_be32(stack_null_code, 0x4E800020u); // dead: blr
    a.map_extra_region(0x02007020u, stack_null_code.data(),
                       static_cast<uint32_t>(stack_null_code.size()), false);
    CHECK(PPCVM::count_reachable_insns(a, 0x02007020u, 0x0200703Cu) == 5u,
          "count_reachable_insns must prune beq on r1 + +imm == 0");

    // Verify count_reachable_insns prunes GHS member-subobject null check (addi rD, r31, +imm;
    // cmpwi cr2; beq).
    std::vector<uint8_t> member_null_code;
    append_be32(member_null_code, 0x38800000u | (31u << 16) | 0x20u); // addi r4, r31, 32
    append_be32(member_null_code, 0x2D040000u);                       // cmpwi cr2, r4, 0
    append_be32(member_null_code, 0x418A000Cu); // beq cr2, +12 (to dead block)
    append_be32(member_null_code, 0x38600001u); // li r3, 1
    append_be32(member_null_code, 0x4E800020u); // blr
    append_be32(member_null_code, 0x38600000u); // dead: li r3, 0
    append_be32(member_null_code, 0x4E800020u); // dead: blr
    a.map_extra_region(0x02007040u, member_null_code.data(),
                       static_cast<uint32_t>(member_null_code.size()), false);
    CHECK(PPCVM::count_reachable_insns(a, 0x02007040u, 0x0200705Cu) == 5u,
          "count_reachable_insns must prune beq cr2 on r31 + +imm == 0");

    // Verify count_reachable_insns prunes GHS stack offset check (addi r5, r1, 8; cmpwi r5, -16;
    // bne).
    std::vector<uint8_t> stack_neg_code;
    append_be32(stack_neg_code, 0x38A10008u); // addi r5, r1, 8
    append_be32(stack_neg_code, 0x2C05FFF0u); // cmpwi cr0, r5, -16
    append_be32(stack_neg_code, 0x4082000Cu); // bne +12 (always taken)
    append_be32(stack_neg_code, 0x38600008u); // dead: li r3, 8
    append_be32(stack_neg_code, 0x48000005u); // dead: bl +4
    append_be32(stack_neg_code, 0x4E800020u); // blr
    a.map_extra_region(0x02007060u, stack_neg_code.data(),
                       static_cast<uint32_t>(stack_neg_code.size()), false);
    CHECK(PPCVM::count_reachable_insns(a, 0x02007060u, 0x02007078u) == 4u,
          "count_reachable_insns must prune bne fallthrough on r1 + +imm == -16");

    // Verify count_reachable_insns prunes addic. r30, r31, +imm; bne fallthrough, while keeping
    // entry this == 0 check.
    std::vector<uint8_t> ctor_code;
    append_be32(ctor_code, 0x7C7F1B79u); // mr. r31, r3
    append_be32(ctor_code, 0x40820008u); // bne +8 (skip null return)
    append_be32(ctor_code, 0x4E800020u); // reachable: blr (if r3 == 0)
    append_be32(ctor_code, 0x37DF01D0u); // addic. r30, r31, 464
    append_be32(ctor_code, 0x4082000Cu); // bne +12 (always taken)
    append_be32(ctor_code, 0x38600010u); // dead: li r3, 16
    append_be32(ctor_code, 0x48000005u); // dead: bl +4
    append_be32(ctor_code, 0x4E800020u); // blr
    a.map_extra_region(0x02007080u, ctor_code.data(), static_cast<uint32_t>(ctor_code.size()),
                       false);
    CHECK(PPCVM::count_reachable_insns(a, 0x02007080u, 0x020070A0u) == 6u,
          "count_reachable_insns must preserve entry r31 null check and prune addic. member null "
          "check");

    // Verify count_reachable_insns does NOT prune when r31 is overwritten by a load or incremented
    // in place.
    std::vector<uint8_t> int_code;
    append_be32(int_code, 0x83E30000u); // lwz r31, 0(r3)
    append_be32(int_code, 0x389F0001u); // addi r4, r31, 1
    append_be32(int_code, 0x2C040000u); // cmpwi cr0, r4, 0
    append_be32(int_code, 0x4182000Cu); // beq +12 (reachable when r31 == -1)
    append_be32(int_code, 0x38600001u); // li r3, 1
    append_be32(int_code, 0x4E800020u); // blr
    append_be32(int_code, 0x38600000u); // li r3, 0
    append_be32(int_code, 0x4E800020u); // blr
    a.map_extra_region(0x020070A0u, int_code.data(), static_cast<uint32_t>(int_code.size()), false);
    CHECK(PPCVM::count_reachable_insns(a, 0x020070A0u, 0x020070C0u) == 8u,
          "count_reachable_insns must not prune integer null checks after lwz r31");

    // Verify has_liveout_f1_return detects float returns and ignores consumed/arg f1 writes.
    std::vector<uint8_t> fret_code;
    append_be32(fret_code, 0xC0230000u); // lfs f1, 0(r3)
    append_be32(fret_code, 0x38210010u); // addi r1, r1, 16
    append_be32(fret_code, 0x4E800020u); // blr
    a.map_extra_region(0x02007100u, fret_code.data(), static_cast<uint32_t>(fret_code.size()),
                       false);
    CHECK(PPCVM::has_liveout_f1_return(a, 0x02007100u, 0x0200710Cu),
          "has_liveout_f1_return must detect live-out f1 before epilogue + blr");

    std::vector<uint8_t> fstore_code;
    append_be32(fstore_code, 0xC0230000u); // lfs f1, 0(r3)
    append_be32(fstore_code, 0xD0240000u); // stfs f1, 0(r4)
    append_be32(fstore_code, 0x4E800020u); // blr
    a.map_extra_region(0x02007200u, fstore_code.data(), static_cast<uint32_t>(fstore_code.size()),
                       false);
    CHECK(!PPCVM::has_liveout_f1_return(a, 0x02007200u, 0x0200720Cu),
          "has_liveout_f1_return must ignore f1 consumed by stfs");

    std::vector<uint8_t> fcall_code;
    append_be32(fcall_code, 0xC0230000u); // lfs f1, 0(r3)
    append_be32(fcall_code, 0x48000001u); // bl self
    append_be32(fcall_code, 0x4E800020u); // blr
    a.map_extra_region(0x02007300u, fcall_code.data(), static_cast<uint32_t>(fcall_code.size()),
                       false);
    CHECK(!PPCVM::has_liveout_f1_return(a, 0x02007300u, 0x0200730Cu),
          "has_liveout_f1_return must stop at bl boundary");
}

void test_trace_format_and_replay() {
    TraceCase tc;
    tc.entry_addr = 0x02008000u;
    tc.gpr[0] = 0x20004000u;
    tc.fpr[0] = 2.5;
    tc.mem_patches.push_back({0x20004000u, {0x00, 0x00, 0x00, 0x2Au}});
    TraceCallMock cm;
    cm.target = 0x02009000u;
    cm.ret_r3 = 1u;
    cm.out_writes.push_back({0u, 1u, 0u, {0x00, 0x00, 0x00, 0x07u}});
    tc.calls.push_back(cm);

    const std::string path = "/tmp/botw_test_oracle_trace.btrc";
    std::string err;
    CHECK(save_trace_file(path, {tc}, err), "save_trace_file: " + err);
    std::unordered_map<uint32_t, std::vector<TraceCase>> loaded;
    CHECK(load_trace_file(path, loaded, err), "load_trace_file: " + err);
    std::remove(path.c_str());

    CHECK(loaded.size() == 1u && loaded[0x02008000u].size() == 1u, "trace load count mismatch");
    const auto& rt = loaded[0x02008000u][0];
    CHECK(rt.gpr[0] == 0x20004000u && rt.fpr[0] == 2.5, "trace reg roundtrip mismatch");
    CHECK(rt.calls.size() == 1u && rt.calls[0].out_writes.size() == 1u,
          "trace call roundtrip mismatch");

    // 0x02008000: read MEM2 patch [r3] into r31, pass stack ptr in r4 to bl 0x02009000
    // (mock writes 7 to [r4]), then return r5 + r31 == 49.
    std::vector<uint8_t> code;
    append_be32(code, 0x9421FFE0u); // stwu r1, -0x20(r1)
    append_be32(code, 0x7C0802A6u); // mflr r0
    append_be32(code, 0x90010024u); // stw r0, 0x24(r1)
    append_be32(code, 0x83E30000u); // lwz r31, 0(r3) -> 42
    append_be32(code, 0x38810008u); // addi r4, r1, 8
    append_be32(code, 0x48000FEdu); // bl +0xFEC -> 0x02009000
    append_be32(code, 0x80A10008u); // lwz r5, 8(r1) -> 7
    append_be32(code, 0x7C65FA14u); // add r3, r5, r31 -> 49
    append_be32(code, 0x80010024u); // lwz r0, 0x24(r1)
    append_be32(code, 0x7C0803A6u); // mtlr r0
    append_be32(code, 0x38210020u); // addi r1, r1, 0x20
    append_be32(code, 0x4E800020u); // blr

    GuestArena a;
    CHECK(a.init(nullptr, err), "arena init: " + err);
    a.map_extra_region(0x02008000u, code.data(), static_cast<uint32_t>(code.size()), false);
    a.begin_iteration(nullptr, 0, nullptr, 0);
    for (const auto& mp : rt.mem_patches)
        a.seed_trace_bytes(mp.addr, mp.bytes.data(), static_cast<uint32_t>(mp.bytes.size()));
    CHECK(a.is_mapped(0x20004000u), "MEM2 trace page must be mapped");

    PPCState st{};
    st.r[1] = GuestArena::STACK_INIT_SP;
    st.r[3] = rt.gpr[0];
    PPCVM vm;
    VMResult res = vm.run(a, st, 0x02008000u, 0x02008000u + static_cast<uint32_t>(code.size()),
                          [&](uint32_t target, bool, PPCState& s) {
                              CHECK(target == 0x02009000u, "trace mock target mismatch");
                              uint32_t gpr[8];
                              for (int k = 0; k < 8; ++k)
                                  gpr[k] = s.r[3 + k];
                              apply_trace_out_writes(a, rt.calls[0], gpr);
                              s.r[3] = rt.calls[0].ret_r3;
                          });
    CHECK(res.ok && !res.faulted, "trace replay VM run failed: " + res.error);
    CHECK(st.r[3] == 49u, "trace replay must sum MEM2 patch (42) + relative stack out-write (7)");

    a.end_iteration();
    CHECK(!a.is_mapped(0x20004000u), "end_iteration must unmap temporary MEM2 trace pages");
}

void test_recursive_collect_bss_refs() {
    // Chain of 5 functions:
    //   f0 (0x02009000) -> bl f1 (depth 1)
    //   f1 (0x02009100) -> bl f2 (depth 2) + lwz from BSS+0x10
    //   f2 (0x02009200) -> b  f3 (depth 3, tail call) + lwz from BSS+0x20
    //   f3 (0x02009300) -> bl f4 (depth 4, beyond max_depth=3) + lwz from BSS+0x30
    //   f4 (0x02009400) -> lwz from BSS+0x40 (must NOT be collected at max_depth=3)
    constexpr uint32_t BSS_BASE = 0x10410000u;
    uint8_t bss_zeros[0x100] = {};

    auto make_bss_load_and_call = [](uint32_t bss_off, uint32_t call_delta, bool is_bl) {
        std::vector<uint8_t> code;
        if (bss_off != 0u) {
            // lis r9, 0x1041 ; lwz r9, bss_off(r9)
            append_be32(code, (15u << 26) | (9u << 21) | 0x1041u);
            append_be32(code, (32u << 26) | (9u << 21) | (9u << 16) | (bss_off & 0xFFFFu));
        }
        if (call_delta != 0u) {
            uint32_t rel = call_delta - static_cast<uint32_t>(code.size());
            append_be32(code, (18u << 26) | (rel & 0x03FFFFFCu) | (is_bl ? 1u : 0u));
        }
        append_be32(code, 0x4E800020u); // blr
        return code;
    };

    auto f0 = make_bss_load_and_call(0u, 0x100u, true);
    auto f1 = make_bss_load_and_call(0x10u, 0x100u, true);
    auto f2 = make_bss_load_and_call(0x20u, 0x100u, false);
    auto f3 = make_bss_load_and_call(0x30u, 0x100u, true);
    auto f4 = make_bss_load_and_call(0x40u, 0u, false);

    GuestArena a;
    std::string err;
    CHECK(a.init(nullptr, err), "arena init: " + err);
    a.map_extra_region(BSS_BASE, bss_zeros, sizeof(bss_zeros), true);
    a.register_bss_range(BSS_BASE, sizeof(bss_zeros));
    a.map_extra_region(0x02009000u, f0.data(), static_cast<uint32_t>(f0.size()), false);
    a.map_extra_region(0x02009100u, f1.data(), static_cast<uint32_t>(f1.size()), false);
    a.map_extra_region(0x02009200u, f2.data(), static_cast<uint32_t>(f2.size()), false);
    a.map_extra_region(0x02009300u, f3.data(), static_cast<uint32_t>(f3.size()), false);
    a.map_extra_region(0x02009400u, f4.data(), static_cast<uint32_t>(f4.size()), false);

    std::unordered_map<uint32_t, uint32_t> follow_spans = {
        {0x02009100u, static_cast<uint32_t>(f1.size())},
        {0x02009200u, static_cast<uint32_t>(f2.size())},
        {0x02009300u, static_cast<uint32_t>(f3.size())},
        {0x02009400u, static_cast<uint32_t>(f4.size())},
    };

    auto refs = collect_bss_refs(a, 0x02009000u, 0x02009000u + static_cast<uint32_t>(f0.size()),
                                 &follow_spans, 3u);
    auto has_ref = [&](uint32_t addr) {
        return std::find(refs.begin(), refs.end(), addr) != refs.end();
    };
    CHECK(has_ref(BSS_BASE + 0x10u), "expected depth-1 .bss ref");
    CHECK(has_ref(BSS_BASE + 0x20u), "expected depth-2 .bss ref");
    CHECK(has_ref(BSS_BASE + 0x30u), "expected depth-3 tail-call .bss ref");
    CHECK(!has_ref(BSS_BASE + 0x40u), "depth-4 .bss ref must not be collected with max_depth=3");

    auto shallow = collect_bss_refs(a, 0x02009000u, 0x02009000u + static_cast<uint32_t>(f0.size()),
                                    nullptr, 3u);
    CHECK(shallow.empty(), "collect_bss_refs with null follow_spans must not recurse");
}

void test_switch_table_hints_and_seeding() {
    // Synthetic PPC32 switch with 46 cases (0..45, > 32) followed by bctr:
    //   cmplwi r3, 45
    //   bgt +24
    //   rlwinm r3, r3, 2, 0, 29
    //   mtctr r3
    //   bctr
    //   blr
    std::vector<uint8_t> sw_code;
    append_be32(sw_code, (10u << 26) | (3u << 16) | 45u); // cmplwi r3, 45
    append_be32(sw_code, 0x41810018u);                    // bgt +24
    append_be32(sw_code, 0x5463103Au);                    // slwi r3, r3, 2
    append_be32(sw_code, 0x7C6903A6u);                    // mtctr r3
    append_be32(sw_code, 0x4E800420u);                    // bctr
    append_be32(sw_code, 0x4E800020u);                    // blr

    // Non-switch cmplwi (no bctr nearby) must NOT populate switch_vals.
    std::vector<uint8_t> nosw_code;
    append_be32(nosw_code, (10u << 26) | (3u << 16) | 20u); // cmplwi r3, 20
    append_be32(nosw_code, 0x4E800020u);                    // blr

    GuestArena a;
    std::string err;
    CHECK(a.init(nullptr, err), "arena init: " + err);
    a.map_extra_region(0x0200A000u, sw_code.data(), static_cast<uint32_t>(sw_code.size()), false);
    a.map_extra_region(0x0200A100u, nosw_code.data(), static_cast<uint32_t>(nosw_code.size()),
                       false);

    FunctionHints sw_hints =
        collect_func_hints(a, 0x0200A000u, 0x0200A000u + static_cast<uint32_t>(sw_code.size()));
    CHECK(sw_hints.switch_vals.size() == 46u,
          "expected cmplwi r3, 45 before bctr to harvest 46 switch values (0..45)");
    for (uint32_t k = 0u; k <= 45u; ++k) {
        CHECK(std::find(sw_hints.switch_vals.begin(), sw_hints.switch_vals.end(), k) !=
                  sw_hints.switch_vals.end(),
              "missing switch value in 0..45");
    }

    FunctionHints nosw_hints =
        collect_func_hints(a, 0x0200A100u, 0x0200A100u + static_cast<uint32_t>(nosw_code.size()));
    CHECK(nosw_hints.switch_vals.empty(),
          "cmplwi without nearby bctr must not populate switch_vals");

    // Verify fill_heap_seed sweeps all 46 switch values while retaining valid heap pointers.
    std::unordered_set<uint32_t> seen_vals;
    bool saw_ptr = false;
    std::vector<uint8_t> buf(1024);
    for (uint32_t it = 3u; it < 400u; it += 4u) {
        SplitMix64 rng(0xB070208ull ^ (uint64_t(it) * 0x517cc1b727220a95ull));
        fill_heap_seed(buf, rng, it, sw_hints.consts, sw_hints.rodata_strs, &sw_hints.switch_vals);
        for (size_t off = 0; off < 64; off += 4) {
            uint32_t raw;
            std::memcpy(&raw, buf.data() + off, 4);
            uint32_t v = __builtin_bswap32(raw);
            if (v <= 45u)
                seen_vals.insert(v);
            if (v >= GuestArena::HEAP_BASE && v < GuestArena::HEAP_BASE + buf.size())
                saw_ptr = true;
        }
    }
    CHECK(seen_vals.size() == 46u, "switch_hint_iter must cover all 0..45 values in heap seed");
    CHECK(saw_ptr, "switch_hint_iter must retain valid heap pointers alongside switch values");
}

void test_abi_call_arg_counts() {
    GuestArena arena;
    std::string err;
    CHECK(arena.init(nullptr, err), "arena init: " + err);
    uint8_t seed[64] = {};
    arena.begin_iteration(seed, sizeof(seed), nullptr, 0);

    static BotwCallArgs last_io{};
    static uint32_t last_target = 0;
    auto handler = [](uint32_t target, BotwCallArgs* io, bool /*is_tail*/) {
        last_target = target;
        last_io = *io;
        io->ret_r3 = 0;
        io->ret_r4 = 0;
        io->ret_f1 = 0.0;
    };
    botw_bind_runtime(arena.base(), GuestArena::STACK_INIT_SP, handler);

    auto* obj = botw::guest_to_host<uint32_t>(GuestArena::HEAP_BASE);
    botw::abi::call<void>(0x02001234u, obj, uint32_t{42}, float{1.5f},
                          uint64_t{0x1122334455667788ull}, double{2.25});
    CHECK(last_target == 0x02001234u, "abi::call target mismatch");
    CHECK(last_io.num_gpr == 4u, "expected 4 GPRs (ptr, u32, aligned u64 pair)");
    CHECK(last_io.num_fpr == 2u, "expected 2 FPRs (f32, f64)");

    // Dropping trailing integer/float args reduces num_gpr/num_fpr measurably.
    botw::abi::call<void>(0x02001234u, obj, uint32_t{42});
    CHECK(last_io.num_gpr == 2u && last_io.num_fpr == 0u && last_io.num_stack == 0u,
          "dropped trailing args must yield smaller num_gpr/num_fpr");

    // 10 GPR arguments: first 8 in r3..r10, 9th & 10th on stack at stack_sp+8 and stack_sp+12.
    static uint32_t captured_stack0 = 0;
    static uint32_t captured_stack1 = 0;
    static GuestArena* active_arena = &arena;
    auto stack_handler = [](uint32_t target, BotwCallArgs* io, bool /*is_tail*/) {
        last_target = target;
        last_io = *io;
        if (io->num_stack >= 2u && io->stack_sp != 0u) {
            captured_stack0 = active_arena->r32(io->stack_sp + 8u);
            captured_stack1 = active_arena->r32(io->stack_sp + 12u);
        }
        io->ret_r3 = 0;
    };
    botw_bind_runtime(arena.base(), GuestArena::STACK_INIT_SP, stack_handler);
    uint32_t fault = 0;
    bool stack_call_ok = arena.run_guarded(
        [&]() {
            botw::abi::call<void>(0x02005678u, uint32_t{1}, uint32_t{2}, uint32_t{3}, uint32_t{4},
                                  uint32_t{5}, uint32_t{6}, uint32_t{7}, uint32_t{8},
                                  uint32_t{0xAAAA1111u}, uint32_t{0xBBBB2222u});
        },
        fault);
    CHECK(stack_call_ok, "10-arg abi::call faulted");
    CHECK(last_io.num_gpr == 8u && last_io.num_stack == 2u,
          "10-arg call must record num_gpr=8 and num_stack=2");
    CHECK(last_io.stack_sp != 0u && last_io.stack_sp < GuestArena::STACK_INIT_SP,
          "10-arg call must record allocated stack_sp");
    CHECK(captured_stack0 == 0xAAAA1111u && captured_stack1 == 0xBBBB2222u,
          "9th and 10th stack args must be readable at stack_sp+8 and stack_sp+12");

    arena.end_iteration();
}

void test_stack_arg_and_fixed_safestring_capture() {
    // PPC function at 0x0200B000:
    //   stwu r1, -0x40(r1)
    //   mflr r0
    //   stw r0, 0x44(r1)
    //   ; Store 9th arg = 0x11223344 at 8(r1), 10th arg = &FixedSafeString at 12(r1)
    //   lis r11, 0x1122
    //   ori r11, r11, 0x3344
    //   stw r11, 8(r1)
    //   addi r4, r1, 0x18       ; FixedSafeString at r1+0x18
    //   stw r4, 12(r1)
    //   bl +0x200               ; external call
    //   lwz r0, 0x44(r1)
    //   mtlr r0
    //   addi r1, r1, 0x40
    //   blr
    std::vector<uint8_t> code;
    append_be32(code, 0x9421FFC0u); // stwu r1, -0x40(r1)
    append_be32(code, 0x7C0802A6u); // mflr r0
    append_be32(code, 0x90010044u); // stw r0, 0x44(r1)
    append_be32(code, 0x3D601122u); // lis r11, 0x1122
    append_be32(code, 0x616B3344u); // ori r11, r11, 0x3344
    append_be32(code, 0x91610008u); // stw r11, 8(r1)
    append_be32(code, 0x38810018u); // addi r4, r1, 0x18
    append_be32(code, 0x9081000Cu); // stw r4, 12(r1)
    append_be32(code, 0x48000201u); // bl +0x200
    append_be32(code, 0x80010044u); // lwz r0, 0x44(r1)
    append_be32(code, 0x7C0803A6u); // mtlr r0
    append_be32(code, 0x38210040u); // addi r1, r1, 0x40
    append_be32(code, 0x4E800020u); // blr

    GuestArena a;
    std::string err;
    CHECK(a.init(nullptr, err), "arena init: " + err);
    a.map_extra_region(0x0200B000u, code.data(), static_cast<uint32_t>(code.size()), false);
    a.begin_iteration(nullptr, 0, nullptr, 0);

    // Pre-populate a FixedSafeString<32> at STACK_INIT_SP - 0x40 + 0x18
    const uint32_t fss_addr = GuestArena::STACK_INIT_SP - 0x40u + 0x18u;
    uint32_t fault = 0;
    bool prep_ok = a.run_guarded(
        [&]() {
            a.w32(fss_addr + 0u, fss_addr + 12u); // mStringTop -> mBuffer
            a.w32(fss_addr + 4u, 0x10270000u);    // TU-local FixedSafeString vtable in .rodata
            a.w32(fss_addr + 8u, 32u);            // mBufferSize
            const char* txt = "ParamName";
            for (uint32_t i = 0; i <= std::strlen(txt); ++i)
                a.w8(fss_addr + 12u + i, static_cast<uint8_t>(txt[i]));
        },
        fault);
    CHECK(prep_ok, "FixedSafeString setup faulted");

    PPCState st{};
    st.r[1] = GuestArena::STACK_INIT_SP;
    PPCVM vm;
    VMResult res = vm.run(a, st, 0x0200B000u, 0x0200B000u + static_cast<uint32_t>(code.size()),
                          [](uint32_t, bool, PPCState&) {});
    CHECK(res.ok && res.calls.size() == 1u, "stack arg capture vm run failed: " + res.error);
    if (res.calls.size() == 1u) {
        const auto& ev = res.calls[0];
        CHECK(ev.num_stack_captured >= 2u, "expected at least 2 stack args captured");
        CHECK(ev.stack_args[0] == 0x11223344u, "stack_args[0] mismatch");
        CHECK(ev.stack_args[1] == fss_addr, "stack_args[1] mismatch");
        CHECK(ev.str_arg[1] == "SS:ParamName",
              "FixedSafeString in r4 must be captured as SS:ParamName, got: " + ev.str_arg[1]);
        CHECK(ev.stack_str_arg[1] == "SS:ParamName",
              "FixedSafeString in stack_args[1] must be captured as SS:ParamName");
    }
    a.end_iteration();
}

void test_allocator_input_capture() {
    GuestArena arena;
    std::string err;
    CHECK(arena.init(nullptr, err), "arena init: " + err);
    constexpr uint32_t base = 0x03f76000u;
    std::vector<uint8_t> code;
    for (unsigned i = 0; i < 1024; ++i)
        append_be32(code, (19u << 26) | (20u << 21) | (528u << 1));
    arena.map_extra_region(base, code.data(), static_cast<uint32_t>(code.size()), false);
    constexpr auto addr = GuestArena::STACK_INIT_SP - 32u;
    CHECK(!read_stack_size(arena, addr + 1), "misaligned size");
    CHECK(!read_stack_size(arena, GuestArena::STACK_INIT_SP), "size outside frame");
    CHECK(!read_stack_size(arena, GuestArena::HEAP_BASE), "non-stack size");
    PPCVM vm;
    for (auto [pc, index] : {std::pair{0x03f765ccu, 3},
                             {0x03f765f0u, 1},
                             {0x03f766b4u, 3},
                             {0x03f766d8u, 1},
                             {base, 0}}) {
        arena.begin_iteration(nullptr, 0, nullptr, 0);
        PPCState st{};
        st.r[1] = addr - 16u;
        st.ctr = 0x50000000u;
        st.r[3 + index] = addr;
        constexpr uint8_t input[] = {'A', 'B', 'C', 'D', 'x', 0};
        arena.seed_trace_bytes(addr, input, sizeof(input));
        auto res =
            vm.run(arena, st, pc, pc + 4, [&](uint32_t, bool, PPCState&) { arena.w32(addr, 64); });
        CHECK(res.ok && res.calls.size() == 1, "allocator call missing");
        if (res.calls.size() != 1)
            continue;
        const auto& call = res.calls.front();
        CHECK(call.allocation_size_index == index, "wrong size argument");
        if (index) {
            CHECK(call.allocation_size == 0x41424344u, "expected size before mock writeback");
            CHECK(call.str_arg[index].empty(), "captured size as text");
            CHECK(read_stack_size(arena, addr) == 64, "mock writeback missing");
        } else {
            CHECK(!call.allocation_size && call.str_arg[0] == "CS:ABCDx", "lost C string");
        }
    }
    arena.end_iteration();
}

void test_infer_min_arg_counts() {
    GuestArena a;
    std::string err;
    CHECK(a.init(nullptr, err), "arena init: " + err);

    // 1. Basic GPR (r3, r5) + FPR (f2), with r6 written before read: min_gpr=3, min_fpr=2.
    std::vector<uint8_t> fn1;
    append_be32(fn1, 0x38C00007u); // li r6, 7 (writes r6 before read)
    append_be32(fn1, 0x7C632A14u); // add r3, r3, r5 (reads r3, r5)
    append_be32(fn1, 0x7C633214u); // add r3, r3, r6 (r6 already written)
    append_be32(fn1,
                (63u << 26) | (1u << 21) | (2u << 16) | (2u << 11) | (21u << 1)); // fadd f1, f2, f2
    append_be32(fn1, 0x4E800020u);                                                // blr
    a.map_extra_region(0x0200C000u, fn1.data(), static_cast<uint32_t>(fn1.size()), false);
    auto m1 = PPCVM::infer_min_arg_counts(a, 0x0200C000u,
                                          0x0200C000u + static_cast<uint32_t>(fn1.size()));
    CHECK(m1.min_gpr == 3u && m1.min_fpr == 2u && m1.min_stack == 0u,
          "fn1 expected min_gpr=3, min_fpr=2, min_stack=0");

    // 2. Reads after bl must NOT be counted as incoming arguments.
    std::vector<uint8_t> fn2;
    append_be32(fn2, 0x48000101u); // bl +0x100 (clobbers r3..r10, f1..f8)
    append_be32(fn2, 0x7CA32B78u); // mr r3, r5 (after bl -> not live-in)
    append_be32(fn2, 0x4E800020u); // blr
    a.map_extra_region(0x0200C100u, fn2.data(), static_cast<uint32_t>(fn2.size()), false);
    auto m2 = PPCVM::infer_min_arg_counts(a, 0x0200C100u,
                                          0x0200C100u + static_cast<uint32_t>(fn2.size()));
    CHECK(m2.min_gpr == 0u && m2.min_fpr == 0u && m2.min_stack == 0u,
          "fn2 reads after bl must yield 0/0/0");

    // 3. Correlated branch with uninitialized local r5 written on one branch, read after join.
    std::vector<uint8_t> fn3;
    append_be32(fn3, 0x2C030000u); // cmpwi r3, 0
    append_be32(fn3, 0x41820008u); // beq +8 (skip li r5)
    append_be32(fn3, 0x38A00001u); // li r5, 1
    append_be32(fn3, 0x7C632A14u); // add r3, r3, r5 (join point: r5 written on one path)
    append_be32(fn3, 0x4E800020u); // blr
    a.map_extra_region(0x0200C200u, fn3.data(), static_cast<uint32_t>(fn3.size()), false);
    auto m3 = PPCVM::infer_min_arg_counts(a, 0x0200C200u,
                                          0x0200C200u + static_cast<uint32_t>(fn3.size()));
    CHECK(m3.min_gpr == 1u && m3.min_fpr == 0u && m3.min_stack == 0u,
          "fn3 correlated branch must not false-positive on r5");

    // 4. Stack-passed arguments after stwu r1, -0x30(r1): LR at 0x34(r1) ignored,
    //    slot 0 at 0x38(r1) and slot 1 byte at 0x3F(r1) => min_gpr=8, min_stack=2.
    std::vector<uint8_t> fn4;
    append_be32(fn4, 0x9421FFD0u); // stwu r1, -0x30(r1)
    append_be32(fn4, 0x80010034u); // lwz r0, 0x34(r1) (LR slot -> entry_off=4 < 8)
    append_be32(fn4, 0x80610038u); // lwz r3, 0x38(r1) (slot 0 -> entry_off=8)
    append_be32(fn4, 0x8881003Fu); // lbz r4, 0x3F(r1) (slot 1 -> entry_off=15)
    append_be32(fn4, 0x38210030u); // addi r1, r1, 0x30
    append_be32(fn4, 0x4E800020u); // blr
    a.map_extra_region(0x0200C300u, fn4.data(), static_cast<uint32_t>(fn4.size()), false);
    auto m4 = PPCVM::infer_min_arg_counts(a, 0x0200C300u,
                                          0x0200C300u + static_cast<uint32_t>(fn4.size()));
    CHECK(m4.min_gpr == 8u && m4.min_fpr == 0u && m4.min_stack == 2u,
          "fn4 expected min_gpr=8, min_fpr=0, min_stack=2");

    // 5. Variadic prologue (cr1 bit 6 branch + stw r5..r10 + stfd f1..f8):
    //    must NOT count r5..r10 or f1..f8, while still detecting fixed args r3, r4.
    std::vector<uint8_t> fn5;
    append_be32(fn5, 0x9421FF80u); // stwu r1, -0x80(r1)
    append_be32(fn5, 0x90A10010u); // stw r5, 0x10(r1)
    append_be32(fn5, 0x90C10014u); // stw r6, 0x14(r1)
    append_be32(fn5, 0x90E10018u); // stw r7, 0x18(r1)
    append_be32(fn5, 0x9101001Cu); // stw r8, 0x1C(r1)
    append_be32(fn5, 0x91210020u); // stw r9, 0x20(r1)
    append_be32(fn5, 0x91410024u); // stw r10, 0x24(r1)
    append_be32(fn5, 0x40860024u); // bne cr1, +0x24 (bi == 6)
    append_be32(fn5, 0xD8210028u); // stfd f1, 0x28(r1)
    append_be32(fn5, 0xD8410030u); // stfd f2, 0x30(r1)
    append_be32(fn5, 0xD8610038u); // stfd f3, 0x38(r1)
    append_be32(fn5, 0xD8810040u); // stfd f4, 0x40(r1)
    append_be32(fn5, 0xD8A10048u); // stfd f5, 0x48(r1)
    append_be32(fn5, 0xD8C10050u); // stfd f6, 0x50(r1)
    append_be32(fn5, 0xD8E10058u); // stfd f7, 0x58(r1)
    append_be32(fn5, 0xD9010060u); // stfd f8, 0x60(r1)
    append_be32(fn5, 0x7C632214u); // add r3, r3, r4 (fixed args r3, r4)
    append_be32(fn5, 0x38210080u); // addi r1, r1, 0x80
    append_be32(fn5, 0x4E800020u); // blr
    a.map_extra_region(0x0200C400u, fn5.data(), static_cast<uint32_t>(fn5.size()), false);
    auto m5 = PPCVM::infer_min_arg_counts(a, 0x0200C400u,
                                          0x0200C400u + static_cast<uint32_t>(fn5.size()));
    CHECK(m5.min_gpr == 2u && m5.min_fpr == 0u && m5.min_stack == 0u,
          "fn5 variadic prologue must yield min_gpr=2, min_fpr=0, min_stack=0");

    // 6. GHS idioms: ps_sum0 f6, f5, f6, f5 (dummy self-lane rc==rd) and rlwimi r9, r3, 27, 24, 31
    //    into an uninitialized scratch register must NOT count f6 or r9 as live-in args.
    std::vector<uint8_t> fn6;
    append_be32(fn6, (56u << 26) | (5u << 21) | (3u << 16)); // psq_l f5, 0(r3), 0, 0
    append_be32(fn6, (4u << 26) | (6u << 21) | (5u << 16) | (5u << 11) | (6u << 6) |
                         (10u << 1)); // ps_sum0 f6, f5, f6, f5
    append_be32(fn6, (20u << 26) | (3u << 21) | (9u << 16) | (27u << 11) | (24u << 6) |
                         (31u << 1)); // rlwimi r9, r3, 27, 24, 31
    append_be32(fn6, 0x5523063Eu);    // clrlwi r3, r9, 24
    append_be32(fn6, 0x4E800020u);    // blr
    a.map_extra_region(0x0200C500u, fn6.data(), static_cast<uint32_t>(fn6.size()), false);
    auto m6 = PPCVM::infer_min_arg_counts(a, 0x0200C500u,
                                          0x0200C500u + static_cast<uint32_t>(fn6.size()));
    CHECK(m6.min_gpr == 1u && m6.min_fpr == 0u && m6.min_stack == 0u,
          "fn6 ps_sum0 dummy lane and rlwimi scratch init must yield 1/0/0");
}

} // namespace

int main() {
    test_sha256();
    test_ppc_xorshift_and_memory_diff();
    test_ppc_paired_singles_and_calls();
    test_ppc_register_save_helpers();
    test_ppc_signalling_nan_copies();
    test_gptr_and_guest_local();
    test_bss_seeding_and_large_heap();
    test_ppc_lwarx_stwcx_and_frsqrte();
    test_func_hints_and_msg_const_seeding();
    test_large_rodata_str_hints();
    test_ppc_lswi_stswi_mftb_tw();
    test_trace_format_and_replay();
    test_recursive_collect_bss_refs();
    test_switch_table_hints_and_seeding();
    test_abi_call_arg_counts();
    test_stack_arg_and_fixed_safestring_capture();
    test_allocator_input_capture();
    test_infer_min_arg_counts();
    if (g_failures == 0) {
        std::cout << "test_oracle: ALL PASSED\n";
        return 0;
    }
    std::cerr << "test_oracle: " << g_failures << " FAILURE(S)\n";
    return 1;
}
