// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "gfx/seadViewport.h"

namespace {

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }
[[maybe_unused]] inline u32 readU16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }
[[maybe_unused]] inline u32 readU8(const u8* p) { return *p; }
[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }
[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }
[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }
[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u32 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u16>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] inline void writeGuestU16(u32 addr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u16>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] void branchlessFn_03a54670() {
    writeGuestU32(0x105963ccu, 0x00000000u);
    writeGuestU32(0x105963d0u, 0x80000000u);
}

[[maybe_unused]] u32 branchlessFn_03a73284(u32 a0) {
    [[maybe_unused]] const u32 v0 = (a0 * 0x0019660du);
    [[maybe_unused]] const u32 v1 = static_cast<u32>(v0 + 0x3c6f0000u);
    [[maybe_unused]] const u32 v2 = static_cast<u32>(v1 - 3233u);
    return v2;
}

[[maybe_unused]] void branchlessFn_03a75464() {
    writeGuestU8(0x1047e6c1u, static_cast<u8>(0x00000001u));
}

[[maybe_unused]] u32 branchlessFn_03a7a9e8(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a7a778u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a7a7e0u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a7a848u, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a7a8b0u, a0);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c4 = botw::abi::call<u32>(0x03a7a918u, a0);
#else
    [[maybe_unused]] const u32 c4 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c5 = botw::abi::call<u32>(0x03a7a980u, a0);
#else
    [[maybe_unused]] const u32 c5 = 0u;
#endif
    return c5;
}

[[maybe_unused]] u32 branchlessFn_03a7dbec(u8* a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a7ce58u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] const u32 v1 = readU16(a0 + 62u);
    [[maybe_unused]] const u32 v2 = (v1 & 0x00000001u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a7dac8u, a0, v2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] u32 branchlessFn_03a7e6a0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    [[maybe_unused]] const u32 v0 = static_cast<u32>(static_cast<s32>(a4) * 6);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 =
        botw::abi::call<u32>(0x03a7e618u, a0, 0x3u, a1, a2, a3, (a4 * 0x6u), a5, a6, 0u, 1u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return c1;
}

[[maybe_unused]] u32 branchlessFn_03a80500(u32 a0, u32 a1, u32 a2, u32 a3) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a80078u, a0, a2, a3);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a802a0u, a0, a1, a2);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a804b8u, a0, a1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 branchlessFn_03a9b1fc(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a9ac08u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a9afd8u, a0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a9b0c8u, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 branchlessFn_03aa3664(u8* a0) {
    [[maybe_unused]] const u32 v0 = readU32(a0 + 5012u);
    [[maybe_unused]] const u32 v1 = (v0 | 0x00020000u);
    writeU32(a0 + 5012u, v1);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03aa332cu, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03aa352cu, a0);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    return c3;
}

[[maybe_unused]] u32 branchlessFn_03ad5dd8(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a84ae4u, a0, 0x0u, 0x811u, 0x0u, 0x0u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a84ae4u, a0, 0x1u, 0x811u, 0xcu, 0x0u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 =
        botw::abi::call<u32>(0x03a84ae4u, a0, 0x2u, 0x80du, 0x18u, 0x0u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

struct RenderView {
    BOTW_PAD(0x00, 0x0c);
    gptr<sead::LogicalFrameBuffer> frameBuffer;
    BOTW_PAD(0x10, 0x10);
    gptr<const sead::Viewport> viewport;
};
BOTW_CHECK_SIZE(RenderView, 0x24);
BOTW_CHECK_OFFSET(RenderView, frameBuffer, 0x0c);
BOTW_CHECK_OFFSET(RenderView, viewport, 0x20);

[[maybe_unused]] void applyRenderView(const RenderView* view, sead::DrawContext* context) {
    auto* frameBuffer = static_cast<sead::LogicalFrameBuffer*>(view->frameBuffer);
    botw::abi::call<void>(0x030c078cu, frameBuffer, context);
    view->viewport->apply(context, *view->frameBuffer);
}

[[maybe_unused]] u32 branchlessFn_03b22540(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b1f4e4u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b1f740u, a0, 0x80u, 0x0u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    return c1;
}

[[maybe_unused]] u32 branchlessFn_03b492fc(u8* a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b50168u, a0, 0x1u, a1);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeU32(a0 + 40u, 0x00000000u);
    return c0;
}

[[maybe_unused]] u32 branchlessFn_03b4aac4(u8* a0, u32 a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a82028u, a1, 0x0u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeU8(a0, static_cast<u8>(c0));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03a82028u, a1, 0x1u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeU8(a0 + 1u, static_cast<u8>(c1));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03a82028u, a1, 0x2u);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    writeU8(a0 + 2u, static_cast<u8>(c2));
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a82028u, a1, 0x3u);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    writeU8(a0 + 3u, static_cast<u8>(c3));
    return c3;
}

[[maybe_unused]] u32 branchlessFn_03b4aca4(u8* a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b485f8u);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] const u32 v1 = readU32(a0 + 20u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b48584u, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c3 = botw::abi::call<u32>(0x03a81f2cu, c2);
#else
    [[maybe_unused]] const u32 c3 = 0u;
#endif
    [[maybe_unused]] const u32 v4 = readU32(a0 + 60u);
    [[maybe_unused]] const u32 v5 = (v4 * c3);
    writeU32(a0 + 120u, v5);
    return c3;
}

[[maybe_unused]] void branchlessFn_03b4cf84() {
    writeGuestU32(0x10597b54u, 0x10263910u);
    writeGuestU32(0x10597b50u, 0x103a4b04u);
}

[[maybe_unused]] u32 branchlessFn_03b4ee48(u32 a0, u32 a1, u32 a2, u32 a3) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b4eab0u, a0, a1, a2, a3);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 =
        botw::abi::call<u32>(0x03b4ec40u, a0, a1, a2, 0x7u, a3, 0x0u, 0x0u);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b4ede0u, a0, a1, a2, a3);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] u32 branchlessFn_03b4ffe8(u8* a0, u8* a1) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03a7478cu, a0, a1);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] const u32 v1 = readU32(a0 + 40u);
    [[maybe_unused]] const u32 v2 = readU32(a0 + 44u);
    writeU32(a1 + 40u, v1);
    writeU32(a1 + 44u, v2);
    [[maybe_unused]] const u32 v3 = readU32(a0 + 48u);
    [[maybe_unused]] const u32 v4 = readU32(a0 + 52u);
    writeU32(a1 + 48u, v3);
    writeU32(a1 + 52u, v4);
    [[maybe_unused]] const u32 v5 = readU32(a0 + 32u);
    writeU32(a1 + 32u, v5);
    [[maybe_unused]] const u32 v6 = readU8(a0 + 56u);
    writeU8(a1 + 56u, static_cast<u8>(v6));
    [[maybe_unused]] const u32 v7 = readU32(a0 + 36u);
    writeU32(a1 + 36u, v7);
    return c0;
}

[[maybe_unused]] u32 branchlessFn_03b639ac(u8* a0) {
    writeU32(a0 + 1216u, 0xffffffffu);
    writeU32(a0 + 1204u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b64ef4u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeU8(a0 + 1212u, static_cast<u8>(0x00000000u));
    return c0;
}

[[maybe_unused]] u32 branchlessFn_03b65204(u8* a0, [[maybe_unused]] u32 a1, u32 a2, u32 a3,
                                           u32 a4) {
    writeU8(a0 + 1200u, static_cast<u8>(0x00000000u));
    writeU32(a0 + 44u, 0x00000000u);
    writeU32(a0 + 40u, 0x00000000u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03c6f3a8u, a3, a2);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeU32(a0, c0);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03c6f528u, a4, a2);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    writeU32(a0 + 4u, c1);
    return c1;
}

[[maybe_unused]] u32 branchlessFn_03b68620(u8* a0, u32 a1, u32 a2) {
    writeU32(a0 + 4u, a2);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b66e44u, a1, a2);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    writeU32(a0, c0);
    return c0;
}

[[maybe_unused]] void branchlessFn_03b6ac80() {
    writeGuestU32(0x10597c34u, 0x00000000u);
    writeGuestU32(0x10597c38u, 0x00000000u);
    writeGuestU32(0x10597c3cu, 0x103a68b0u);
}

[[maybe_unused]] u32 branchlessFn_03b79894(u32 a0, u8* a1, u8* a2, u32 a3, u32 a4, u32 a5, u32 a6,
                                           f32 f1) {
    [[maybe_unused]] const u32 v0 = readU32(a1);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03b79748u, a0, v0, a3, a4, a5, a6, f1);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
    [[maybe_unused]] const u32 v2 = readU32(a2);
    [[maybe_unused]] const u32 v3 = static_cast<u32>(v2 + 2u);
    writeU32(a2, v3);
    [[maybe_unused]] const u32 v4 = readU32(a1);
    [[maybe_unused]] const u32 v5 = static_cast<u32>(v4 + 1u);
    writeU32(a1, v5);
    return c1;
}

} // namespace

BOTW_EXPORT(0x03a54670, &branchlessFn_03a54670);
BOTW_EXPORT(0x03a73284, &branchlessFn_03a73284);
BOTW_EXPORT(0x03a75464, &branchlessFn_03a75464);
BOTW_EXPORT(0x03a7a9e8, &branchlessFn_03a7a9e8);
BOTW_EXPORT(0x03a7dbec, &branchlessFn_03a7dbec);
BOTW_EXPORT(0x03a7e6a0, &branchlessFn_03a7e6a0);
BOTW_EXPORT(0x03a80500, &branchlessFn_03a80500);
BOTW_EXPORT(0x03a9b1fc, &branchlessFn_03a9b1fc);
BOTW_EXPORT(0x03aa3664, &branchlessFn_03aa3664);
BOTW_EXPORT(0x03ad5dd8, &branchlessFn_03ad5dd8);
BOTW_EXPORT(0x03aea874, &applyRenderView);
BOTW_EXPORT(0x03b22540, &branchlessFn_03b22540);
BOTW_EXPORT(0x03b492fc, &branchlessFn_03b492fc);
BOTW_EXPORT(0x03b4aac4, &branchlessFn_03b4aac4);
BOTW_EXPORT(0x03b4aca4, &branchlessFn_03b4aca4);
BOTW_EXPORT(0x03b4cf84, &branchlessFn_03b4cf84);
BOTW_EXPORT(0x03b4ee48, &branchlessFn_03b4ee48);
BOTW_EXPORT(0x03b4ffe8, &branchlessFn_03b4ffe8);
BOTW_EXPORT(0x03b639ac, &branchlessFn_03b639ac);
BOTW_EXPORT(0x03b65204, &branchlessFn_03b65204);
BOTW_EXPORT(0x03b68620, &branchlessFn_03b68620);
BOTW_EXPORT(0x03b6ac80, &branchlessFn_03b6ac80);
BOTW_EXPORT(0x03b79894, &branchlessFn_03b79894);
