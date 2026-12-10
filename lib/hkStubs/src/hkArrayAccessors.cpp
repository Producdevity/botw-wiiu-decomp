// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

template <u32 PtrOff, u32 Shift> [[maybe_unused]] u32 hkArrayElementPtr(const u8* self, u32 index) {
    const u32 base = *reinterpret_cast<const be<u32>*>(self + PtrOff);
    return base + (index << Shift);
}

template <u32 PtrOff, u32 Shift> [[maybe_unused]] u32 hkArrayElementVal(const u8* self, u32 index) {
    const u32 base = *reinterpret_cast<const be<u32>*>(self + PtrOff);
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(base + (index << Shift));
#else
    return *reinterpret_cast<const be<u32>*>(
        reinterpret_cast<const u8*>(static_cast<uintptr_t>(base)) + (index << Shift));
#endif
}

template <u32 Addr1, u8 Val1, u32 Addr2, u8 Val2> [[maybe_unused]] void hkSetTwoBytes() {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(Addr1) = Val1;
    *botw::guest_to_host<u8>(Addr2) = Val2;
#else
    (void)Addr1;
    (void)Val1;
    (void)Addr2;
    (void)Val2;
#endif
}

template <u32 PtrOff, u32 ElemSize>
[[maybe_unused]] u32 hkArrayElementPtrMul(const u8* self, u32 index) {
    const u32 base = *reinterpret_cast<const be<u32>*>(self + PtrOff);
    return base + index * ElemSize;
}

template <u32 NodeAddr, u32 VtblAddr, u32 FnAddr, u32 NameAddr, u32 HeadAddr>
[[maybe_unused]] void hkRegisterPatchNode() {
#if BOTW_GUEST_LAYOUT
    auto* node = botw::guest_to_host<be<u32>>(NodeAddr);
    auto* head = botw::guest_to_host<be<u32>>(HeadAddr);
    node[0] = VtblAddr;
    node[3] = NameAddr;
    node[1] = FnAddr;
    node[2] = static_cast<u32>(*head);
    *head = NodeAddr;
#else
    (void)NodeAddr;
    (void)VtblAddr;
    (void)FnAddr;
    (void)NameAddr;
    (void)HeadAddr;
#endif
}

} // namespace

BOTW_EXPORT(0x03d676d4, &hkArrayElementPtr<0x00u, 1u>);
BOTW_EXPORT(0x03d686e8, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03e2e82c, &hkArrayElementPtr<0x00u, 6u>);
BOTW_EXPORT(0x03e344d4, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03e344e4, &hkArrayElementPtr<0x00u, 1u>);
BOTW_EXPORT(0x03e34558, &hkArrayElementPtr<0x00u, 5u>);
BOTW_EXPORT(0x03e51360, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03e630cc, &hkArrayElementPtr<0x00u, 1u>);
BOTW_EXPORT(0x03e630dc, &hkArrayElementPtr<0x00u, 1u>);
BOTW_EXPORT(0x03e8376c, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x03e83a70, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03ea8668, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03ea8db0, &hkArrayElementVal<0x00u, 2u>);
BOTW_EXPORT(0x03eafc7c, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03eb0458, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03eb063c, &hkArrayElementPtr<0x00u, 5u>);
BOTW_EXPORT(0x03eb0664, &hkArrayElementVal<0x00u, 3u>);
BOTW_EXPORT(0x03eb0968, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x03eb0a84, &hkArrayElementVal<0x00u, 2u>);
BOTW_EXPORT(0x03eb3d9c, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03ece894, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03ed7238, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x03eeed68, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03eeef1c, &hkArrayElementPtr<0x00u, 6u>);
BOTW_EXPORT(0x03eef32c, &hkArrayElementVal<0x00u, 3u>);
BOTW_EXPORT(0x03eef388, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03ef68f4, &hkArrayElementPtr<0x00u, 7u>);
BOTW_EXPORT(0x03ef6904, &hkArrayElementPtr<0x00u, 5u>);
BOTW_EXPORT(0x03ef6924, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03ef6934, &hkArrayElementPtr<0x00u, 6u>);
BOTW_EXPORT(0x03ef6954, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03ef696c, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03f04e3c, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x03f217c0, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x03f21ff4, &hkArrayElementPtr<0x00u, 5u>);
BOTW_EXPORT(0x03f2260c, &hkArrayElementPtr<0x00u, 5u>);
BOTW_EXPORT(0x03f22624, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x03f22634, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x03f22644, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x03f2a15c, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x03f3dba4, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03f3dd54, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03f4e7e0, &hkArrayElementPtr<0x00u, 7u>);
BOTW_EXPORT(0x03f5f410, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x03f5f5b8, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03fa550c, &hkArrayElementVal<0x50u, 2u>);
BOTW_EXPORT(0x03fc38b4, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03fcadb0, &hkArrayElementPtr<0x00u, 5u>);
BOTW_EXPORT(0x03fd37d8, &hkArrayElementPtr<0x00u, 6u>);
BOTW_EXPORT(0x03fec364, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x03fec79c, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03fed390, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x03fed5fc, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03fedcd0, &hkArrayElementPtr<0x00u, 5u>);
BOTW_EXPORT(0x03fedd64, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x03fee0e8, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x03fee224, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x040213b8, &hkArrayElementVal<0x44u, 2u>);
BOTW_EXPORT(0x040291c4, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x040293dc, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x040296e0, &hkArrayElementPtr<0x00u, 1u>);
BOTW_EXPORT(0x040297a0, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x04035268, &hkArrayElementVal<0x18u, 4u>);
BOTW_EXPORT(0x040460f4, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x040597e0, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x0409a434, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x0409ad38, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x0409ad60, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x0409af8c, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x040b8800, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x040b8a58, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x040b8f00, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x040b91a0, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x040b92a4, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x040ba16c, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x040ba4b0, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x040d7dc8, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x040d7f70, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x040d842c, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x040defe0, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x040f6a98, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x04123d18, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x0414926c, &hkArrayElementPtr<0x00u, 5u>);
BOTW_EXPORT(0x0414f910, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x041743b8, &hkArrayElementPtr<0x00u, 6u>);
BOTW_EXPORT(0x04194fb0, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x041b23ec, &hkArrayElementPtr<0x00u, 6u>);
BOTW_EXPORT(0x041b240c, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x041b243c, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x041bcab0, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x041e46b0, &hkArrayElementVal<0x00u, 3u>);
BOTW_EXPORT(0x041e4824, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x041e4834, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x041e656c, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x041fdd64, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x04255a54, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x04255a64, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x04255b88, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x04255f5c, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x04260624, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x0426b174, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x04270470, &hkArrayElementPtr<0x00u, 1u>);
BOTW_EXPORT(0x0428b81c, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x042c3a3c, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x042c3a4c, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x042c3c54, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x042c449c, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x042c4c8c, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x042d6df0, &hkArrayElementPtr<0x00u, 4u>);
BOTW_EXPORT(0x042d6ee0, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x042d73d0, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x042d76d8, &hkArrayElementPtr<0x00u, 1u>);
BOTW_EXPORT(0x042d76e8, &hkArrayElementPtr<0x00u, 2u>);
BOTW_EXPORT(0x04318c90, &hkArrayElementPtr<0x00u, 6u>);
BOTW_EXPORT(0x04326880, &hkArrayElementPtr<0x00u, 3u>);
BOTW_EXPORT(0x03e6d21c, &hkSetTwoBytes<0x105b9b57u, 0u, 0x105b9b58u, 254u>);
BOTW_EXPORT(0x03e70058, &hkSetTwoBytes<0x105b9b5cu, 0u, 0x105b9b5du, 254u>);
BOTW_EXPORT(0x03e701b0, &hkSetTwoBytes<0x105b9b68u, 0u, 0x105b9b69u, 254u>);
BOTW_EXPORT(0x03e70290, &hkSetTwoBytes<0x105b9b6cu, 0u, 0x105b9b6du, 254u>);
BOTW_EXPORT(0x03e70450, &hkSetTwoBytes<0x105b9b6eu, 0u, 0x105b9b6fu, 254u>);
BOTW_EXPORT(0x03e7046c, &hkSetTwoBytes<0x105b9b70u, 0u, 0x105b9b71u, 254u>);
BOTW_EXPORT(0x03e72684, &hkSetTwoBytes<0x105b9b74u, 0u, 0x105b9b75u, 254u>);
BOTW_EXPORT(0x03e731dc, &hkSetTwoBytes<0x105b9b79u, 0u, 0x105b9b7au, 254u>);
BOTW_EXPORT(0x03e731f8, &hkSetTwoBytes<0x105b9b94u, 0u, 0x105b9b95u, 254u>);
BOTW_EXPORT(0x03e73254, &hkSetTwoBytes<0x105b9b96u, 0u, 0x105b9b97u, 254u>);
BOTW_EXPORT(0x03e732f8, &hkSetTwoBytes<0x105b9b98u, 0u, 0x105b9b99u, 254u>);
BOTW_EXPORT(0x03e73684, &hkSetTwoBytes<0x105b9b9au, 0u, 0x105b9b9bu, 254u>);
BOTW_EXPORT(0x03e74384, &hkSetTwoBytes<0x105b9b9cu, 0u, 0x105b9b9du, 254u>);
BOTW_EXPORT(0x03e77d30, &hkSetTwoBytes<0x105b9ba0u, 0u, 0x105b9ba1u, 254u>);
BOTW_EXPORT(0x03e78ec4, &hkSetTwoBytes<0x105b9cb4u, 0u, 0x105b9cb5u, 254u>);
BOTW_EXPORT(0x03e8343c, &hkSetTwoBytes<0x105b9d90u, 0u, 0x105b9d91u, 254u>);
BOTW_EXPORT(0x03e88ff0, &hkSetTwoBytes<0x105b9ea4u, 0u, 0x105b9ea5u, 254u>);
BOTW_EXPORT(0x03e8aad0, &hkSetTwoBytes<0x105b9ea6u, 0u, 0x105b9ea7u, 254u>);
BOTW_EXPORT(0x03e8abb0, &hkSetTwoBytes<0x105b9ea8u, 0u, 0x105b9ea9u, 254u>);
BOTW_EXPORT(0x03e9427c, &hkSetTwoBytes<0x105b9fb4u, 0u, 0x105b9fb5u, 254u>);
BOTW_EXPORT(0x03e9795c, &hkSetTwoBytes<0x105b9fb6u, 0u, 0x105b9fb7u, 254u>);
BOTW_EXPORT(0x03eafa08, &hkSetTwoBytes<0x105b9ff2u, 0u, 0x105b9ff3u, 254u>);
BOTW_EXPORT(0x03eb3864, &hkSetTwoBytes<0x105b9ff4u, 0u, 0x105b9ff5u, 254u>);
BOTW_EXPORT(0x03eb68b8, &hkSetTwoBytes<0x105b9ff6u, 0u, 0x105b9ff7u, 254u>);
BOTW_EXPORT(0x03eb7970, &hkSetTwoBytes<0x105b9ff8u, 0u, 0x105b9ff9u, 254u>);
BOTW_EXPORT(0x03ebb770, &hkSetTwoBytes<0x105ba044u, 0u, 0x105ba045u, 254u>);
BOTW_EXPORT(0x03ebc740, &hkSetTwoBytes<0x105ba046u, 0u, 0x105ba047u, 254u>);
BOTW_EXPORT(0x03ec1bf0, &hkSetTwoBytes<0x105ba168u, 0u, 0x105ba169u, 254u>);
BOTW_EXPORT(0x03ece65c, &hkSetTwoBytes<0x105ba16au, 0u, 0x105ba16bu, 254u>);
BOTW_EXPORT(0x03ed4c50, &hkSetTwoBytes<0x105ba16cu, 0u, 0x105ba16du, 254u>);
BOTW_EXPORT(0x03ed700c, &hkSetTwoBytes<0x105ba16eu, 0u, 0x105ba16fu, 254u>);
BOTW_EXPORT(0x03eda930, &hkSetTwoBytes<0x105ba170u, 0u, 0x105ba171u, 254u>);
BOTW_EXPORT(0x03edc73c, &hkSetTwoBytes<0x105ba172u, 0u, 0x105ba173u, 254u>);
BOTW_EXPORT(0x03ede340, &hkSetTwoBytes<0x105ba184u, 0u, 0x105ba185u, 254u>);
BOTW_EXPORT(0x03ee0bd0, &hkSetTwoBytes<0x105ba294u, 0u, 0x105ba295u, 254u>);
BOTW_EXPORT(0x03ee1124, &hkSetTwoBytes<0x105ba298u, 0u, 0x105ba299u, 254u>);
BOTW_EXPORT(0x03ee3240, &hkSetTwoBytes<0x105ba374u, 0u, 0x105ba375u, 254u>);
BOTW_EXPORT(0x03ee595c, &hkSetTwoBytes<0x105ba3c4u, 0u, 0x105ba3c5u, 254u>);
BOTW_EXPORT(0x03ee6118, &hkSetTwoBytes<0x105ba3c6u, 0u, 0x105ba3c7u, 254u>);
BOTW_EXPORT(0x03ee6874, &hkSetTwoBytes<0x105ba4e8u, 0u, 0x105ba4e9u, 254u>);
BOTW_EXPORT(0x03eeec00, &hkSetTwoBytes<0x105ba4eau, 0u, 0x105ba4ebu, 254u>);
BOTW_EXPORT(0x03ef1260, &hkSetTwoBytes<0x105ba4ecu, 0u, 0x105ba4edu, 254u>);
BOTW_EXPORT(0x03ef3c58, &hkSetTwoBytes<0x105ba4eeu, 0u, 0x105ba4efu, 254u>);
BOTW_EXPORT(0x03ef6670, &hkSetTwoBytes<0x105ba4f0u, 0u, 0x105ba4f1u, 254u>);
BOTW_EXPORT(0x03ef703c, &hkSetTwoBytes<0x105ba4f2u, 0u, 0x105ba4f3u, 254u>);
BOTW_EXPORT(0x03ef9a60, &hkSetTwoBytes<0x105ba4f4u, 0u, 0x105ba4f5u, 254u>);
BOTW_EXPORT(0x03efe0bc, &hkSetTwoBytes<0x105ba4f6u, 0u, 0x105ba4f7u, 254u>);
BOTW_EXPORT(0x03efe138, &hkSetTwoBytes<0x105ba4f8u, 0u, 0x105ba4f9u, 254u>);
BOTW_EXPORT(0x03f01c24, &hkSetTwoBytes<0x105ba604u, 0u, 0x105ba605u, 254u>);
BOTW_EXPORT(0x03f023fc, &hkSetTwoBytes<0x105ba606u, 0u, 0x105ba607u, 254u>);
BOTW_EXPORT(0x03f06b60, &hkSetTwoBytes<0x105ba754u, 0u, 0x105ba755u, 254u>);
BOTW_EXPORT(0x03f07d38, &hkSetTwoBytes<0x105ba756u, 0u, 0x105ba757u, 254u>);
BOTW_EXPORT(0x03f090e4, &hkSetTwoBytes<0x105ba758u, 0u, 0x105ba759u, 254u>);
BOTW_EXPORT(0x03f096c4, &hkSetTwoBytes<0x105ba75au, 0u, 0x105ba75bu, 254u>);
BOTW_EXPORT(0x03f0b634, &hkSetTwoBytes<0x105ba75cu, 0u, 0x105ba75du, 254u>);
BOTW_EXPORT(0x03f0d97c, &hkSetTwoBytes<0x105ba75eu, 0u, 0x105ba75fu, 254u>);
BOTW_EXPORT(0x03f0dd8c, &hkSetTwoBytes<0x105ba760u, 0u, 0x105ba761u, 254u>);
BOTW_EXPORT(0x03f2102c, &hkSetTwoBytes<0x105ba874u, 0u, 0x105ba875u, 254u>);
BOTW_EXPORT(0x03f279d8, &hkSetTwoBytes<0x105ba878u, 0u, 0x105ba879u, 254u>);
BOTW_EXPORT(0x03f27afc, &hkSetTwoBytes<0x105ba87au, 0u, 0x105ba87bu, 254u>);
BOTW_EXPORT(0x03f29fa0, &hkSetTwoBytes<0x105ba87cu, 0u, 0x105ba87du, 254u>);
BOTW_EXPORT(0x03f2b39c, &hkSetTwoBytes<0x105ba8b2u, 0u, 0x105ba8b3u, 254u>);
BOTW_EXPORT(0x03f2d3d4, &hkSetTwoBytes<0x105ba8b4u, 0u, 0x105ba8b5u, 254u>);
BOTW_EXPORT(0x03f2f088, &hkSetTwoBytes<0x105ba8b6u, 0u, 0x105ba8b7u, 254u>);
BOTW_EXPORT(0x03f2f0a4, &hkSetTwoBytes<0x105ba8b8u, 0u, 0x105ba8b9u, 254u>);
BOTW_EXPORT(0x03f30ed0, &hkSetTwoBytes<0x105ba8bau, 0u, 0x105ba8bbu, 254u>);
BOTW_EXPORT(0x03f3d95c, &hkSetTwoBytes<0x105ba9c4u, 0u, 0x105ba9c5u, 254u>);
BOTW_EXPORT(0x03f41574, &hkSetTwoBytes<0x105ba9c6u, 0u, 0x105ba9c7u, 254u>);
BOTW_EXPORT(0x03f418e8, &hkSetTwoBytes<0x105ba9c8u, 0u, 0x105ba9c9u, 254u>);
BOTW_EXPORT(0x03f4e284, &hkSetTwoBytes<0x105baa14u, 0u, 0x105baa15u, 254u>);
BOTW_EXPORT(0x03f5042c, &hkSetTwoBytes<0x105baa16u, 0u, 0x105baa17u, 254u>);
BOTW_EXPORT(0x03f516f4, &hkSetTwoBytes<0x105baa18u, 0u, 0x105baa19u, 254u>);
BOTW_EXPORT(0x03f52bfc, &hkSetTwoBytes<0x105baa4cu, 0u, 0x105baa4du, 254u>);
BOTW_EXPORT(0x03f542c0, &hkSetTwoBytes<0x105baa4eu, 0u, 0x105baa4fu, 254u>);
BOTW_EXPORT(0x03f623a8, &hkSetTwoBytes<0x105baa50u, 0u, 0x105baa51u, 254u>);
BOTW_EXPORT(0x03f66a6c, &hkSetTwoBytes<0x105baa52u, 0u, 0x105baa53u, 254u>);
BOTW_EXPORT(0x03f6d1d0, &hkSetTwoBytes<0x105baa54u, 0u, 0x105baa55u, 254u>);
BOTW_EXPORT(0x03f6eac4, &hkSetTwoBytes<0x105baa56u, 0u, 0x105baa57u, 254u>);
BOTW_EXPORT(0x03f6ef70, &hkSetTwoBytes<0x105baa58u, 0u, 0x105baa59u, 254u>);
BOTW_EXPORT(0x04005260, &hkSetTwoBytes<0x105bc2b4u, 0u, 0x105bc2b5u, 1u>);
BOTW_EXPORT(0x0424c508, &hkSetTwoBytes<0x105ce4b4u, 0u, 0x105ce4b5u, 254u>);
BOTW_EXPORT(0x0426c8e4, &hkSetTwoBytes<0x105cedc4u, 0u, 0x105cedc5u, 254u>);
BOTW_EXPORT(0x0427a2bc, &hkSetTwoBytes<0x105d0decu, 0u, 0x105d0dedu, 254u>);
BOTW_EXPORT(0x0427a610, &hkSetTwoBytes<0x105d0deeu, 0u, 0x105d0defu, 254u>);
BOTW_EXPORT(0x0427a784, &hkSetTwoBytes<0x105d0df0u, 0u, 0x105d0df1u, 254u>);
BOTW_EXPORT(0x0427cfa0, &hkSetTwoBytes<0x105d0df4u, 0u, 0x105d0df5u, 254u>);
BOTW_EXPORT(0x0427eac8, &hkSetTwoBytes<0x105d0df8u, 0u, 0x105d0df9u, 254u>);
BOTW_EXPORT(0x0428036c, &hkSetTwoBytes<0x105d0dfau, 0u, 0x105d0dfbu, 254u>);
BOTW_EXPORT(0x04289624, &hkSetTwoBytes<0x105d0f04u, 0u, 0x105d0f05u, 254u>);

BOTW_EXPORT(0x03e7ed00, &hkArrayElementPtrMul<0x08u, 144u>);
BOTW_EXPORT(0x03e83a80, &hkArrayElementPtrMul<0x00u, 24u>);
BOTW_EXPORT(0x03e83a90, &hkArrayElementPtrMul<0x00u, 144u>);
BOTW_EXPORT(0x03ea7fb8, &hkArrayElementPtrMul<0x00u, 48u>);
BOTW_EXPORT(0x03ea8c8c, &hkArrayElementPtrMul<0x00u, 24u>);
BOTW_EXPORT(0x03eafc6c, &hkArrayElementPtrMul<0x00u, 40u>);
BOTW_EXPORT(0x03eb0654, &hkArrayElementPtrMul<0x00u, 24u>);
BOTW_EXPORT(0x03eb0b60, &hkArrayElementPtrMul<0x00u, 24u>);
BOTW_EXPORT(0x03eb3880, &hkArrayElementPtrMul<0x00u, 24u>);
BOTW_EXPORT(0x03eb38a0, &hkArrayElementPtrMul<0x00u, 20u>);
BOTW_EXPORT(0x03eb38b8, &hkArrayElementPtrMul<0x00u, 40u>);
BOTW_EXPORT(0x03eb439c, &hkArrayElementPtrMul<0x00u, 48u>);
BOTW_EXPORT(0x03ece87c, &hkArrayElementPtrMul<0x00u, 20u>);
BOTW_EXPORT(0x03ed4c90, &hkArrayElementPtrMul<0x00u, 48u>);
BOTW_EXPORT(0x03eeecf0, &hkArrayElementPtrMul<0x00u, 24u>);
BOTW_EXPORT(0x03efb588, &hkArrayElementPtrMul<0x00u, 12u>);
BOTW_EXPORT(0x03f21d44, &hkArrayElementPtrMul<0x00u, 24u>);
BOTW_EXPORT(0x03f22014, &hkArrayElementPtrMul<0x00u, 48u>);
BOTW_EXPORT(0x03f2a354, &hkArrayElementPtrMul<0x00u, 48u>);
BOTW_EXPORT(0x03f3da18, &hkArrayElementPtrMul<0x00u, 12u>);
BOTW_EXPORT(0x03f45930, &hkArrayElementPtrMul<0x08u, 48u>);
BOTW_EXPORT(0x03f4e814, &hkArrayElementPtrMul<0x00u, 48u>);
BOTW_EXPORT(0x03f5f608, &hkArrayElementPtrMul<0x00u, 12u>);
BOTW_EXPORT(0x03f78bf8, &hkArrayElementPtrMul<0x18u, 24u>);
BOTW_EXPORT(0x03fc4854, &hkArrayElementPtrMul<0x00u, 12u>);
BOTW_EXPORT(0x03fecef4, &hkArrayElementPtrMul<0x00u, 48u>);
BOTW_EXPORT(0x03fecf04, &hkArrayElementPtrMul<0x00u, 48u>);
BOTW_EXPORT(0x03fecfa8, &hkArrayElementPtrMul<0x00u, 48u>);
BOTW_EXPORT(0x0402978c, &hkArrayElementPtrMul<0x00u, 12u>);
BOTW_EXPORT(0x040c720c, &hkArrayElementPtrMul<0x00u, 48u>);
BOTW_EXPORT(0x040d7f50, &hkArrayElementPtrMul<0x00u, 48u>);
BOTW_EXPORT(0x0410cb18, &hkArrayElementPtrMul<0x00u, 12288u>);
BOTW_EXPORT(0x041b23dc, &hkArrayElementPtrMul<0x00u, 112u>);
BOTW_EXPORT(0x041e4590, &hkArrayElementPtrMul<0x00u, 24u>);
BOTW_EXPORT(0x041e4844, &hkArrayElementPtrMul<0x00u, 52u>);
BOTW_EXPORT(0x042704c4, &hkArrayElementPtrMul<0x00u, 48u>);
BOTW_EXPORT(0x04289ad8, &hkArrayElementPtrMul<0x00u, 48u>);
BOTW_EXPORT(0x042c44ac, &hkArrayElementPtrMul<0x00u, 20u>);
BOTW_EXPORT(0x04318af8, &hkArrayElementPtrMul<0x00u, 80u>);
BOTW_EXPORT(0x0432044c, &hkArrayElementPtrMul<0x00u, 48u>);
BOTW_EXPORT(0x04338b94, &hkArrayElementPtrMul<0x00u, 40u>);
BOTW_EXPORT(0x04338ba4, &hkArrayElementPtrMul<0x00u, 224u>);
BOTW_EXPORT(0x03f76df4,
            &hkRegisterPatchNode<0x105bad8cu, 0x103fc370u, 0x03f767e8u, 0x1047fd90u, 0x105bb51cu>);
BOTW_EXPORT(0x03f7f024,
            &hkRegisterPatchNode<0x105bb00cu, 0x103fdbecu, 0x03f7ef68u, 0x1047ff70u, 0x105bb51cu>);
BOTW_EXPORT(0x03fa33f4,
            &hkRegisterPatchNode<0x105bb534u, 0x103fede0u, 0x03fa3208u, 0x10480000u, 0x105bb51cu>);
BOTW_EXPORT(0x04174130,
            &hkRegisterPatchNode<0x105c9b74u, 0x1040ec14u, 0x041647ecu, 0x10480388u, 0x105bb51cu>);
BOTW_EXPORT(0x04194a50,
            &hkRegisterPatchNode<0x105c9b8cu, 0x1040f0a8u, 0x04179000u, 0x10480394u, 0x105bb51cu>);
BOTW_EXPORT(0x041bc898,
            &hkRegisterPatchNode<0x105c9bf0u, 0x104116d8u, 0x041b296cu, 0x104803e8u, 0x105bb51cu>);
BOTW_EXPORT(0x041d241c,
            &hkRegisterPatchNode<0x105ca8a0u, 0x10415154u, 0x041d1f48u, 0x1048098cu, 0x105bb51cu>);
BOTW_EXPORT(0x041fec64,
            &hkRegisterPatchNode<0x105ca95cu, 0x1041679cu, 0x041febe8u, 0x104809a0u, 0x105bb51cu>);
BOTW_EXPORT(0x04207d44,
            &hkRegisterPatchNode<0x105ca96cu, 0x10416b38u, 0x042076f0u, 0x104809a4u, 0x105bb51cu>);
BOTW_EXPORT(0x0420c634,
            &hkRegisterPatchNode<0x105ca97cu, 0x104176a8u, 0x0420c050u, 0x104809acu, 0x105bb51cu>);
BOTW_EXPORT(0x0428ce9c,
            &hkRegisterPatchNode<0x105d19d0u, 0x104382b4u, 0x0428cd68u, 0x10483630u, 0x105bb51cu>);
BOTW_EXPORT(0x0428fa6c,
            &hkRegisterPatchNode<0x105d217cu, 0x10439618u, 0x0428f938u, 0x10483720u, 0x105bb51cu>);
BOTW_EXPORT(0x0428fd34,
            &hkRegisterPatchNode<0x105d21d4u, 0x104396f8u, 0x0428fc38u, 0x10483724u, 0x105bb51cu>);
