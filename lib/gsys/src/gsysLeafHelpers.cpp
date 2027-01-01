// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

template <u32 Off1, u32 Off2, u32 Off3>
[[maybe_unused]] u32 isSameRttiPtr(const u8* a, const u8* b) {
    const u32 va = *reinterpret_cast<const be<u32>*>(a + Off1);
    const u32 pb = *reinterpret_cast<const be<u32>*>(b + Off2);
#if BOTW_GUEST_LAYOUT
    const u32 vb = *botw::guest_to_host<be<u32>>(pb + Off3);
#else
    const u32 vb = *reinterpret_cast<const be<u32>*>(
        reinterpret_cast<const u8*>(static_cast<uintptr_t>(pb)) + Off3);
#endif
    return va == vb ? 1u : 0u;
}

template <u32 PtrOff, u32 ElemSize>
[[maybe_unused]] u32 arrayElementPtrMul(const u8* self, u32 index) {
    const u32 base = *reinterpret_cast<const be<u32>*>(self + PtrOff);
    return base + index * ElemSize;
}

template <u32 Dst1, u32 Imm1, u32 Dst2, u32 Src2, u32 Dst3, u32 Src3>
[[maybe_unused]] void initThreeWords() {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(Dst1) = Imm1;
    *botw::guest_to_host<be<u32>>(Dst2) = *botw::guest_to_host<const be<u32>>(Src2);
    *botw::guest_to_host<be<u32>>(Dst3) = *botw::guest_to_host<const be<u32>>(Src3);
#else
    (void)Dst1;
    (void)Imm1;
    (void)Dst2;
    (void)Src2;
    (void)Dst3;
    (void)Src3;
#endif
}

/// Passes a call on to the object at Offset, if there is one.
template <u32 Offset, u32 Function>
[[maybe_unused]] u32 callMemberIfPresent(const u8* self, u32 a, u32 b, u32 c) {
    const u32 member = *reinterpret_cast<const be<u32>*>(self + Offset);
    if (member == 0)
        return 0;
    return botw::abi::tail_call<u32>(Function, member, a, b, c);
}

} // namespace

BOTW_EXPORT(0x039d7b1c, (&callMemberIfPresent<0x3a8u, 0x039d9370u>));
BOTW_EXPORT(0x039a5744, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x039bc8bc, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x039bc8dc, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x039c93b0, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x039d22a4, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x039d867c, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x039dab04, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x039e1d78, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x039f6aac, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x039fb044, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x039fb080, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a02e40, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a0f77c, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a17af0, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a19dcc, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a21f4c, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x039bd5cc, &arrayElementPtrMul<0x214u, 40u>);
BOTW_EXPORT(
    0x03a271e8,
    &initThreeWords<0x10596274u, 0x008004efu, 0x10596270u, 0x1035b18cu, 0x1059626cu, 0x1035b188u>);
BOTW_EXPORT(
    0x03a27b38,
    &initThreeWords<0x10596280u, 0x008004efu, 0x1059627cu, 0x1035b2e0u, 0x10596278u, 0x1035b2dcu>);
BOTW_EXPORT(
    0x03a28834,
    &initThreeWords<0x1059628cu, 0x008004efu, 0x10596288u, 0x1035b3e4u, 0x10596284u, 0x1035b3e0u>);
BOTW_EXPORT(
    0x03a28b90,
    &initThreeWords<0x10596298u, 0x008004efu, 0x10596294u, 0x1035b428u, 0x10596290u, 0x1035b424u>);
BOTW_EXPORT(
    0x03a28dcc,
    &initThreeWords<0x105962a4u, 0x008004efu, 0x105962a0u, 0x1035b57cu, 0x1059629cu, 0x1035b578u>);
BOTW_EXPORT(
    0x03a29a44,
    &initThreeWords<0x105962b0u, 0x008004efu, 0x105962acu, 0x1035b790u, 0x105962a8u, 0x1035b78cu>);
BOTW_EXPORT(
    0x03a29c24,
    &initThreeWords<0x105962bcu, 0x008004efu, 0x105962b8u, 0x1035b7c0u, 0x105962b4u, 0x1035b7bcu>);
BOTW_EXPORT(
    0x03a2a0b0,
    &initThreeWords<0x105962c8u, 0x008004efu, 0x105962c4u, 0x1035b95cu, 0x105962c0u, 0x1035b958u>);
BOTW_EXPORT(
    0x03a2b320,
    &initThreeWords<0x105962d4u, 0x008004efu, 0x105962d0u, 0x1035baecu, 0x105962ccu, 0x1035bae8u>);
BOTW_EXPORT(
    0x03a2b7cc,
    &initThreeWords<0x105962e0u, 0x008004efu, 0x105962dcu, 0x1035bc78u, 0x105962d8u, 0x1035bc74u>);
BOTW_EXPORT(
    0x03a2c864,
    &initThreeWords<0x105962ecu, 0x008004efu, 0x105962e8u, 0x1035beb4u, 0x105962e4u, 0x1035beb0u>);
BOTW_EXPORT(
    0x03a2d8c0,
    &initThreeWords<0x105962f8u, 0x008004efu, 0x105962f4u, 0x1035c174u, 0x105962f0u, 0x1035c170u>);
BOTW_EXPORT(
    0x03a2ecb0,
    &initThreeWords<0x10596304u, 0x008004efu, 0x10596300u, 0x1035c300u, 0x105962fcu, 0x1035c310u>);
BOTW_EXPORT(
    0x03a2f254,
    &initThreeWords<0x10596310u, 0x008004efu, 0x1059630cu, 0x1035c350u, 0x10596308u, 0x1035c34cu>);
BOTW_EXPORT(
    0x03a2f50c,
    &initThreeWords<0x1059631cu, 0x008004efu, 0x10596318u, 0x1035c3a8u, 0x10596314u, 0x1035c3a4u>);
BOTW_EXPORT(
    0x03a32440,
    &initThreeWords<0x10596328u, 0x008004efu, 0x10596324u, 0x1035c510u, 0x10596320u, 0x1035c50cu>);
BOTW_EXPORT(
    0x03a32edc,
    &initThreeWords<0x10596334u, 0x008004efu, 0x10596330u, 0x1035c5f8u, 0x1059632cu, 0x1035c5f4u>);
BOTW_EXPORT(
    0x03a36040,
    &initThreeWords<0x10596340u, 0x008004efu, 0x1059633cu, 0x1035ccfcu, 0x10596338u, 0x1035cd24u>);
BOTW_EXPORT(
    0x03a3c07c,
    &initThreeWords<0x10596350u, 0x008004efu, 0x1059634cu, 0x1035d414u, 0x10596348u, 0x1035d410u>);
BOTW_EXPORT(
    0x03a3ddb0,
    &initThreeWords<0x1059635cu, 0x008004efu, 0x10596358u, 0x1035d868u, 0x10596354u, 0x1035d864u>);
BOTW_EXPORT(
    0x03a416b8,
    &initThreeWords<0x10596368u, 0x008004efu, 0x10596364u, 0x1035db44u, 0x10596360u, 0x1035db40u>);
BOTW_EXPORT(
    0x03a42ee0,
    &initThreeWords<0x10596374u, 0x008004efu, 0x10596370u, 0x1035ddc8u, 0x1059636cu, 0x1035ddc4u>);
BOTW_EXPORT(
    0x03a47478,
    &initThreeWords<0x10596380u, 0x008004efu, 0x1059637cu, 0x1035e1bcu, 0x10596378u, 0x1035e1b8u>);
BOTW_EXPORT(
    0x03a47c80,
    &initThreeWords<0x1059638cu, 0x008004efu, 0x10596388u, 0x1035e1d4u, 0x10596384u, 0x1035e1d0u>);
BOTW_EXPORT(
    0x03a48188,
    &initThreeWords<0x10596398u, 0x008004efu, 0x10596394u, 0x1035e334u, 0x10596390u, 0x1035e330u>);
BOTW_EXPORT(
    0x03a499e4,
    &initThreeWords<0x105963a4u, 0x008004efu, 0x105963a0u, 0x1035e4f4u, 0x1059639cu, 0x1035e4f0u>);
BOTW_EXPORT(
    0x03a4b8e0,
    &initThreeWords<0x105963b0u, 0x008004efu, 0x105963acu, 0x1035e758u, 0x105963a8u, 0x1035e754u>);
BOTW_EXPORT(
    0x03a4c328,
    &initThreeWords<0x105963bcu, 0x008004efu, 0x105963b8u, 0x1035e848u, 0x105963b4u, 0x1035e844u>);
BOTW_EXPORT(
    0x03a4d4dc,
    &initThreeWords<0x105963c8u, 0x008004efu, 0x105963c4u, 0x1035eadcu, 0x105963c0u, 0x1035ead8u>);
