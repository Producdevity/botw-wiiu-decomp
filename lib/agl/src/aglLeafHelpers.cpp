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

} // namespace

BOTW_EXPORT(0x03a5c384, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a5c3c4, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a5d114, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a5e668, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a5f914, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a5f954, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a6457c, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a645d0, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a72ad8, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a72b18, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a90b74, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a90bc8, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a91f6c, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a94ad0, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a963a4, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a963e4, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a977c0, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a977fc, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a97d74, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a9a2ac, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a9b420, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a9d3a4, &isSameRttiPtr<0x10u, 0x00u, 0x00u>);
BOTW_EXPORT(0x03a9d3e4, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03aa30e0, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03aa526c, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03aabe00, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03aac62c, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03ab4240, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03aca09c, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03ad5738, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03af1dd8, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03b0b9dc, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03b111f0, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03b11e7c, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03b17800, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03b1d914, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03b228f0, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03b28074, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03b30ed4, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03b37754, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03b4c514, &isSameRttiPtr<0x0cu, 0x00u, 0x00u>);
BOTW_EXPORT(0x03b64b84, &arrayElementPtrMul<0x08u, 1612u>);
