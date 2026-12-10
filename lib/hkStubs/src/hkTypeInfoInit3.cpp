// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kHkClassCtorAddr = 0x03f78708u;
constexpr u32 kHkTypeInfoFinishAddr = 0x0420ce94u;
#endif

[[maybe_unused]] inline void registerHkClass(u32 cls, u32 name, u32 parent, u32 size,
                                             u32 num_ifaces, u32 enums, u32 num_enums, u32 members,
                                             u32 num_members, u32 defaults, u32 attrs, u32 flags,
                                             u32 version, u32 described) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kHkClassCtorAddr, cls, name, parent, size, num_ifaces, enums, num_enums,
                          members, num_members, defaults, attrs, flags, version, described);
#else
    (void)cls;
    (void)name;
    (void)parent;
    (void)size;
    (void)num_ifaces;
    (void)enums;
    (void)num_enums;
    (void)members;
    (void)num_members;
    (void)defaults;
    (void)attrs;
    (void)flags;
    (void)version;
    (void)described;
#endif
}

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 finishHkTypeInfo(u32 cls_ptr) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(kHkTypeInfoFinishAddr, cls_ptr);
#else
    (void)cls_ptr;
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

[[maybe_unused]] void initHkType_03ceba40() {
    registerHkClass(0x105b8db4u, 0x103ef364u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ef578u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b8decu, 0x03ceb53cu);
    writeGuestU32(0x105b8df0u, 0x03ceb5ecu);
    writeGuestU32(0x105b8df8u, 0x00000030u);
    writeGuestU32(0x105b8df4u, 0x00000000u);
    writeGuestU32(0x105b8de4u, 0x103ef364u);
    writeGuestU32(0x105b8de8u, 0x103ef38cu);
    registerHkClass(0x105b8dfcu, 0x103ef3b4u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x103ef434u, 0x00000002u, 0x103ef45cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105b8e2cu, 0x103ef3b4u);
    writeGuestU32(0x105b8e40u, 0x00000010u);
    writeGuestU32(0x105b8e30u, 0x103ef3ccu);
    writeGuestU32(0x105b8e34u, 0x03ceb6f0u);
    writeGuestU32(0x105b8e3cu, 0x00000000u);
    writeGuestU32(0x105b8e38u, 0x03ceb744u);
}

[[maybe_unused]] void initHkType_03cf0098() {
    const u32 rd0 = readGuestU32(0x1047f78cu);
    writeGuestU32(0x1047f6a4u, rd0);
    registerHkClass(0x105b8ebcu, 0x103ef9a4u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1047f69cu, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd1 = readGuestU32(0x1047f694u);
    writeGuestU32(0x1047f704u, rd1);
    writeGuestU32(0x105b8f00u, 0x00000004u);
    writeGuestU32(0x105b8eecu, 0x103ef9a4u);
    writeGuestU32(0x105b8efcu, 0x00000000u);
    writeGuestU32(0x105b8ef8u, 0x03cf0008u);
    writeGuestU32(0x105b8ef0u, 0x103ef9c4u);
    writeGuestU32(0x105b8ef4u, 0x03cefff0u);
    registerHkClass(0x105b8f04u, 0x103ef9e4u, 0x00000000u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1047f6fcu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd2 = readGuestU32(0x1047f698u);
    writeGuestU32(0x1047f77cu, rd2);
    writeGuestU32(0x105b8f40u, 0x03cf0024u);
    writeGuestU32(0x105b8f48u, 0x00000002u);
    writeGuestU32(0x105b8f44u, 0x00000000u);
    writeGuestU32(0x105b8f34u, 0x103ef9e4u);
    writeGuestU32(0x105b8f3cu, 0x03cf000cu);
    writeGuestU32(0x105b8f38u, 0x103ef9f8u);
    registerHkClass(0x105b8f4cu, 0x103efa10u, 0x00000000u, 0x0000001au, 0x00000000u, 0x00000000u,
                    0x103efa84u, 0x00000002u, 0x1047f72cu, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b8f7cu, 0x103efa10u);
    writeGuestU32(0x105b8f80u, 0x103efa20u);
    writeGuestU32(0x105b8f8cu, 0x00000000u);
    writeGuestU32(0x105b8f84u, 0x03cf0028u);
    writeGuestU32(0x105b8f90u, 0x0000001au);
    writeGuestU32(0x105b8f88u, 0x03cf0094u);
}

[[maybe_unused]] void initHkType_03cf0384() {
    registerHkClass(0x105b8f94u, 0x103efb90u, 0x00000000u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x103efbf8u, 0x00000002u, 0x103efc20u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b8fc4u, 0x103efb90u);
    writeGuestU32(0x105b8fd8u, 0x00000005u);
    writeGuestU32(0x105b8fc8u, 0x103efba0u);
    writeGuestU32(0x105b8fccu, 0x00000000u);
    writeGuestU32(0x105b8fd0u, 0x03cf0380u);
    writeGuestU32(0x105b8fd4u, 0x00000000u);
}

[[maybe_unused]] void initHkType_03cf2520() {
    registerHkClass(0x105b900cu, 0x103f0068u, 0x00000000u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f02e4u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd0 = readGuestU32(0x1047f78cu);
    writeGuestU32(0x105b903cu, 0x103f0068u);
    writeGuestU32(0x105b9048u, 0x03cf2514u);
    writeGuestU32(0x1047f7c8u, rd0);
    writeGuestU32(0x105b9040u, 0x103f0090u);
    writeGuestU32(0x105b9044u, 0x00000000u);
    writeGuestU32(0x105b9050u, 0x00000007u);
    writeGuestU32(0x105b904cu, 0x00000000u);
    registerHkClass(0x105b9054u, 0x103f00bcu, 0x00000000u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1047f790u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b908cu, 0x00000000u);
    writeGuestU32(0x105b9088u, 0x103f00e8u);
    writeGuestU32(0x105b9098u, 0x00000003u);
    writeGuestU32(0x105b9084u, 0x103f00bcu);
    writeGuestU32(0x105b9094u, 0x00000000u);
    writeGuestU32(0x105b9090u, 0x03cf2518u);
    registerHkClass(0x105b909cu, 0x103f0118u, 0x00000000u, 0x0000002au, 0x00000000u, 0x00000000u,
                    0x103f0178u, 0x00000001u, 0x103f0344u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b90d4u, 0x00000000u);
    writeGuestU32(0x105b90e0u, 0x0000002au);
    writeGuestU32(0x105b90d0u, 0x103f0134u);
    writeGuestU32(0x105b90ccu, 0x103f0118u);
    writeGuestU32(0x105b90d8u, 0x03cf251cu);
    writeGuestU32(0x105b90dcu, 0x00000000u);
}

[[maybe_unused]] void initHkType_03e5f4d4() {
    const u32 rd0 = readGuestU32(0x1047f81cu);
    writeGuestU32(0x1047f828u, rd0);
    registerHkClass(0x105b9528u, 0x103f542cu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x103f5480u, 0x00000001u, 0x1047f820u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b9558u, 0x103f542cu);
    writeGuestU32(0x105b9568u, 0x00000000u);
    writeGuestU32(0x105b956cu, 0x0000000cu);
    writeGuestU32(0x105b955cu, 0x103f5440u);
    writeGuestU32(0x105b9560u, 0x03e5f468u);
    writeGuestU32(0x105b9564u, 0x03e5f4c0u);
}

[[maybe_unused]] void initHkType_03e5f60c() {
    const u32 rd0 = readGuestU32(0x1047f868u);
    writeGuestU32(0x1047f874u, rd0);
    registerHkClass(0x105b9570u, 0x103f54e0u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x103f553cu, 0x00000001u, 0x1047f86cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b95a0u, 0x103f54e0u);
    writeGuestU32(0x105b95b0u, 0x00000000u);
    writeGuestU32(0x105b95b4u, 0x00000008u);
    writeGuestU32(0x105b95a4u, 0x103f54f8u);
    writeGuestU32(0x105b95a8u, 0x03e5f5a0u);
    writeGuestU32(0x105b95acu, 0x03e5f5f8u);
}

[[maybe_unused]] void initHkType_03e60830() {
    registerHkClass(0x105b96d8u, 0x103f59b8u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f5a30u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b970cu, 0x103f59d8u);
    writeGuestU32(0x105b9710u, 0x03e605ecu);
    writeGuestU32(0x105b971cu, 0x00000008u);
    writeGuestU32(0x105b9708u, 0x103f59b8u);
    writeGuestU32(0x105b9718u, 0x00000000u);
    writeGuestU32(0x105b9714u, 0x03e60624u);
    registerHkClass(0x105b9720u, 0x103f59f8u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f5a60u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b9750u, 0x103f59f8u);
    writeGuestU32(0x105b9764u, 0x00000010u);
    writeGuestU32(0x105b9754u, 0x103f5a0cu);
    writeGuestU32(0x105b9758u, 0x03e60638u);
    writeGuestU32(0x105b9760u, 0x00000000u);
    writeGuestU32(0x105b975cu, 0x03e606a8u);
}

[[maybe_unused]] void initHkType_03e65a64() {
    registerHkClass(0x105b9a24u, 0x103f64c8u, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f680cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b9a54u, 0x103f64c8u);
    writeGuestU32(0x105b9a60u, 0x03e65a1cu);
    writeGuestU32(0x105b9a68u, 0x00000040u);
    writeGuestU32(0x105b9a58u, 0x103f64ecu);
    writeGuestU32(0x105b9a64u, 0x00000000u);
    writeGuestU32(0x105b9a5cu, 0x00000000u);
    registerHkClass(0x105b9a6cu, 0x103f6514u, 0x00000000u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f6854u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b9a9cu, 0x103f6514u);
    writeGuestU32(0x105b9aa4u, 0x00000000u);
    writeGuestU32(0x105b9ab0u, 0x00000070u);
    writeGuestU32(0x105b9aa8u, 0x03e65a20u);
    writeGuestU32(0x105b9aa0u, 0x103f6538u);
    writeGuestU32(0x105b9aacu, 0x00000000u);
    registerHkClass(0x105b9ab4u, 0x103f6560u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f660cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd0 = readGuestU32(0x1047f9c4u);
    writeGuestU32(0x105b9aecu, 0x00000000u);
    writeGuestU32(0x105b9af4u, 0x00000000u);
    writeGuestU32(0x1047fac0u, rd0);
    writeGuestU32(0x105b9af8u, 0x00000008u);
    writeGuestU32(0x105b9ae4u, 0x103f6560u);
    writeGuestU32(0x105b9ae8u, 0x103f658cu);
    writeGuestU32(0x105b9af0u, 0x03e65a24u);
    registerHkClass(0x105b9afcu, 0x103f65bcu, 0x00000000u, 0x00000090u, 0x00000000u, 0x00000000u,
                    0x103f664cu, 0x00000001u, 0x1047f9c8u, 0x0000000bu, 0x103f6660u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105b9b2cu, 0x103f65bcu);
    writeGuestU32(0x105b9b3cu, 0x00000000u);
    writeGuestU32(0x105b9b40u, 0x00000090u);
    writeGuestU32(0x105b9b30u, 0x103f65d4u);
    writeGuestU32(0x105b9b34u, 0x03e65a28u);
    writeGuestU32(0x105b9b38u, 0x03e65a5cu);
}

[[maybe_unused]] void initHkType_03e7a5cc() {
    registerHkClass(0x105b9cb8u, 0x103f72f0u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f7448u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 rd0 = readGuestU32(0x1047fad0u);
    writeGuestU32(0x105b9cf4u, 0x03e7a570u);
    writeGuestU32(0x105b9cfcu, 0x00000008u);
    writeGuestU32(0x1047faf4u, rd0);
    writeGuestU32(0x105b9cf8u, 0x00000000u);
    writeGuestU32(0x105b9cf0u, 0x00000000u);
    writeGuestU32(0x105b9ce8u, 0x103f72f0u);
    writeGuestU32(0x105b9cecu, 0x103f7314u);
    registerHkClass(0x105b9d00u, 0x103f733cu, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1047fad4u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105b9d30u, 0x103f733cu);
    writeGuestU32(0x105b9d3cu, 0x03e7a574u);
    writeGuestU32(0x105b9d44u, 0x00000008u);
    writeGuestU32(0x105b9d40u, 0x00000000u);
    writeGuestU32(0x105b9d38u, 0x00000000u);
    writeGuestU32(0x105b9d34u, 0x103f7360u);
    registerHkClass(0x105b9d48u, 0x103f7388u, 0x105bacb4u, 0x00000058u, 0x00000000u, 0x00000000u,
                    0x103f7420u, 0x00000002u, 0x103f75c0u, 0x00000008u, 0x103f7488u, 0x00000000u,
                    0x00000000u, 0x00000007u);
    const u32 res1 = finishHkTypeInfo(0x103f7478u);
    writeGuestU32(0x105b9d80u, 0x03e7a578u);
    writeGuestU32(0x105b9d7cu, 0x103f73a8u);
    writeGuestU32(0x105b9d8cu, 0x00000058u);
    writeGuestU32(0x105b9d78u, 0x103f7388u);
    writeGuestU32(0x105b9d88u, res1);
    writeGuestU32(0x105b9d84u, 0x03e7a5acu);
}

[[maybe_unused]] void initHkType_03ebc7b8() {
    registerHkClass(0x105ba048u, 0x103f7fe4u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f8538u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000006u);
    writeGuestU32(0x105ba088u, 0x00000000u);
    writeGuestU32(0x105ba08cu, 0x00000010u);
    const u32 rd0 = readGuestU32(0x1047fb1cu);
    writeGuestU32(0x105ba07cu, 0x103f7ff4u);
    writeGuestU32(0x1047fb88u, rd0);
    writeGuestU32(0x105ba084u, 0x03ebc75cu);
    writeGuestU32(0x105ba080u, 0x00000000u);
    writeGuestU32(0x105ba078u, 0x103f7fe4u);
    registerHkClass(0x105ba090u, 0x103f8008u, 0x00000000u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1047fb20u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000008u);
    writeGuestU32(0x105ba0c0u, 0x103f8008u);
    writeGuestU32(0x105ba0ccu, 0x03ebc760u);
    writeGuestU32(0x105ba0c8u, 0x00000000u);
    writeGuestU32(0x105ba0d0u, 0x00000000u);
    writeGuestU32(0x105ba0c4u, 0x103f8018u);
    writeGuestU32(0x105ba0d4u, 0x00000014u);
    registerHkClass(0x105ba0d8u, 0x103f802cu, 0x105bacb4u, 0x00000090u, 0x00000000u, 0x00000000u,
                    0x103f84e8u, 0x00000004u, 0x103f83c8u, 0x0000000cu, 0x103f8104u, 0x00000000u,
                    0x00000000u, 0x0000000eu);
    const u32 res1 = finishHkTypeInfo(0x103f7a98u);
    writeGuestU32(0x105ba108u, 0x103f802cu);
    writeGuestU32(0x105ba110u, 0x03ebc764u);
    writeGuestU32(0x105ba11cu, 0x00000090u);
    writeGuestU32(0x105ba10cu, 0x103f8038u);
    writeGuestU32(0x105ba114u, 0x03ebc798u);
    writeGuestU32(0x105ba118u, res1);
}

[[maybe_unused]] void initHkType_03ee15d4() {
    registerHkClass(0x105ba29cu, 0x103f93acu, 0x105bacb4u, 0x00000038u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f94a8u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x103f94d8u);
    writeGuestU32(0x105ba2d8u, 0x03ee1554u);
    writeGuestU32(0x105ba2d0u, 0x103f93c4u);
    writeGuestU32(0x105ba2d4u, 0x03ee14acu);
    const u32 rd1 = readGuestU32(0x1047fbc8u);
    writeGuestU32(0x105ba2dcu, res0);
    const u32 rd2 = readGuestU32(0x1047fbccu);
    writeGuestU32(0x1047fbd8u, rd1);
    writeGuestU32(0x105ba2e0u, 0x00000038u);
    writeGuestU32(0x105ba2ccu, 0x103f93acu);
    writeGuestU32(0x1047fbf0u, rd2);
    registerHkClass(0x105ba2e4u, 0x103f93e0u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1047fbd0u, 0x0000000eu, 0x103f970cu, 0x00000000u,
                    0x00000000u, 0x00000004u);
    writeGuestU32(0x105ba314u, 0x103f93e0u);
    writeGuestU32(0x105ba318u, 0x103f9404u);
    writeGuestU32(0x105ba328u, 0x00000030u);
    writeGuestU32(0x105ba31cu, 0x03ee1568u);
    writeGuestU32(0x105ba324u, 0x00000000u);
    writeGuestU32(0x105ba320u, 0x03ee15bcu);
    registerHkClass(0x105ba32cu, 0x103f9428u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x103f9518u, 0x00000002u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ba36cu, 0x00000000u);
    writeGuestU32(0x105ba368u, 0x03ee15d0u);
    writeGuestU32(0x105ba35cu, 0x103f9428u);
    writeGuestU32(0x105ba360u, 0x103f9444u);
    writeGuestU32(0x105ba370u, 0x00000001u);
    writeGuestU32(0x105ba364u, 0x00000000u);
}

[[maybe_unused]] void initHkType_03ee36b8() {
    writeGuestU8(0x105ba3c0u, static_cast<u8>(0x00u));
    writeGuestU8(0x105ba3c1u, static_cast<u8>(0xfeu));
    registerHkClass(0x105ba378u, 0x103f9a38u, 0x105ba880u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f9a90u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x103f9a04u);
    writeGuestU32(0x105ba3b0u, 0x03ee3664u);
    writeGuestU32(0x105ba3acu, 0x103f9a5cu);
    writeGuestU32(0x105ba3bcu, 0x00000010u);
    writeGuestU32(0x105ba3a8u, 0x103f9a38u);
    writeGuestU32(0x105ba3b8u, res0);
    writeGuestU32(0x105ba3b4u, 0x03ee3698u);
}

[[maybe_unused]] void initHkType_03ee65f4() {
    registerHkClass(0x105ba3c8u, 0x103f9b2cu, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f9da4u, 0x00000004u, 0x103f9c64u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ba408u, 0x00000000u);
    writeGuestU32(0x105ba400u, 0x00000000u);
    writeGuestU32(0x105ba404u, 0x03ee642cu);
    writeGuestU32(0x105ba40cu, 0x00000010u);
    writeGuestU32(0x105ba3f8u, 0x103f9b2cu);
    writeGuestU32(0x105ba3fcu, 0x103f9b50u);
    registerHkClass(0x105ba410u, 0x103f9b78u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f9e04u, 0x00000004u, 0x103f9c84u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    writeGuestU32(0x105ba448u, 0x00000000u);
    writeGuestU32(0x105ba44cu, 0x03ee6430u);
    writeGuestU32(0x105ba444u, 0x103f9b98u);
    writeGuestU32(0x105ba450u, 0x00000000u);
    writeGuestU32(0x105ba454u, 0x00000010u);
    writeGuestU32(0x105ba440u, 0x103f9b78u);
    registerHkClass(0x105ba458u, 0x103f9bbcu, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f9c34u, 0x00000002u, 0x103f9c9cu, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ba48cu, 0x103f9be0u);
    writeGuestU32(0x105ba490u, 0x00000000u);
    writeGuestU32(0x105ba49cu, 0x00000008u);
    writeGuestU32(0x105ba494u, 0x03ee6434u);
    writeGuestU32(0x105ba488u, 0x103f9bbcu);
    writeGuestU32(0x105ba498u, 0x00000000u);
    registerHkClass(0x105ba4a0u, 0x103f9c04u, 0x00000000u, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f9e64u, 0x00000005u, 0x103f9cbcu, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ba4d0u, 0x103f9c04u);
    writeGuestU32(0x105ba4d4u, 0x103f9c18u);
    writeGuestU32(0x105ba4e0u, 0x00000000u);
    writeGuestU32(0x105ba4d8u, 0x03ee6438u);
    writeGuestU32(0x105ba4e4u, 0x0000002cu);
    writeGuestU32(0x105ba4dcu, 0x03ee64e8u);
}

[[maybe_unused]] void initHkType_03f2a5fc() {
    writeGuestU8(0x105ba8b0u, static_cast<u8>(0x00u));
    writeGuestU8(0x105ba8b1u, static_cast<u8>(0xfeu));
    registerHkClass(0x105ba880u, 0x103fb318u, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_03f7551c() {
    registerHkClass(0x105bacfcu, 0x103fc224u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103fc25cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bad2cu, 0x103fc224u);
    writeGuestU32(0x105bad38u, 0x03f75514u);
    writeGuestU32(0x105bad40u, 0x00000020u);
    writeGuestU32(0x105bad30u, 0x103fc22cu);
    writeGuestU32(0x105bad3cu, 0x00000000u);
    writeGuestU32(0x105bad34u, 0x00000000u);
    registerHkClass(0x105bad44u, 0x103fc234u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103fc2ccu, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bad84u, 0x00000000u);
    writeGuestU32(0x105bad78u, 0x103fc244u);
    writeGuestU32(0x105bad7cu, 0x00000000u);
    writeGuestU32(0x105bad80u, 0x03f75518u);
    writeGuestU32(0x105bad88u, 0x00000020u);
    writeGuestU32(0x105bad74u, 0x103fc234u);
}

[[maybe_unused]] void initHkType_03f775fc() {
    registerHkClass(0x105bada0u, 0x103fc41cu, 0x105bade8u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105bade0u, 0x00000000u);
    writeGuestU32(0x105badd8u, 0x03f77264u);
    writeGuestU32(0x105bade4u, 0x00000010u);
    writeGuestU32(0x105badd4u, 0x103fc428u);
    writeGuestU32(0x105badd0u, 0x103fc41cu);
    writeGuestU32(0x105baddcu, 0x03f772b8u);
    registerHkClass(0x105bade8u, 0x103fc434u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103fc73cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bae24u, 0x03f7733cu);
    writeGuestU32(0x105bae1cu, 0x103fc480u);
    writeGuestU32(0x105bae2cu, 0x00000010u);
    writeGuestU32(0x105bae28u, 0x00000000u);
    writeGuestU32(0x105bae20u, 0x03f77338u);
    writeGuestU32(0x105bae18u, 0x103fc434u);
    registerHkClass(0x105bae30u, 0x103fc4d4u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103fc754u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bae60u, 0x103fc4d4u);
    writeGuestU32(0x105bae74u, 0x00000010u);
    writeGuestU32(0x105bae68u, 0x03f773b4u);
    writeGuestU32(0x105bae70u, 0x00000000u);
    writeGuestU32(0x105bae6cu, 0x03f773b8u);
    writeGuestU32(0x105bae64u, 0x103fc524u);
    registerHkClass(0x105bae78u, 0x103fc580u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103fc6dcu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105baebcu, 0x00000010u);
    writeGuestU32(0x105baeb4u, 0x03f77434u);
    writeGuestU32(0x105baea8u, 0x103fc580u);
    writeGuestU32(0x105baeb0u, 0x03f77430u);
    writeGuestU32(0x105baeacu, 0x103fc5bcu);
    writeGuestU32(0x105baeb8u, 0x00000000u);
    registerHkClass(0x105baec0u, 0x103fc604u, 0x105bae30u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105baefcu, 0x03f77500u);
    writeGuestU32(0x105baef4u, 0x103fc618u);
    writeGuestU32(0x105baef0u, 0x103fc604u);
    writeGuestU32(0x105baf04u, 0x00000010u);
    writeGuestU32(0x105baf00u, 0x00000000u);
    writeGuestU32(0x105baef8u, 0x03f774acu);
    registerHkClass(0x105baf08u, 0x103fc62cu, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103fc70cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105baf48u, 0x00000000u);
    writeGuestU32(0x105baf40u, 0x03f77580u);
    writeGuestU32(0x105baf3cu, 0x103fc670u);
    writeGuestU32(0x105baf38u, 0x103fc62cu);
    writeGuestU32(0x105baf4cu, 0x00000010u);
    writeGuestU32(0x105baf44u, 0x03f77584u);
}

[[maybe_unused]] void initHkType_03f8de8c() {
    registerHkClass(0x105bb01cu, 0x103fdf44u, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    registerHkClass(0x105bb04cu, 0x103fdf54u, 0x105bacb4u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103fdfbcu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x103fdffcu);
    writeGuestU32(0x105bb07cu, 0x103fdf54u);
    writeGuestU32(0x105bb08cu, res0);
    writeGuestU32(0x105bb090u, 0x0000000cu);
    writeGuestU32(0x105bb084u, 0x03f8dd44u);
    writeGuestU32(0x105bb080u, 0x103fdf68u);
    writeGuestU32(0x105bb088u, 0x03f8ddbcu);
    registerHkClass(0x105bb094u, 0x103fdf7cu, 0x105bb01cu, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103fe044u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x103ff260u);
    writeGuestU32(0x105bb0c4u, 0x103fdf7cu);
    writeGuestU32(0x105bb0d8u, 0x00000070u);
    writeGuestU32(0x105bb0ccu, 0x03f8ddd0u);
    writeGuestU32(0x105bb0d0u, 0x03f8de78u);
    writeGuestU32(0x105bb0d4u, res1);
    writeGuestU32(0x105bb0c8u, 0x103fdf90u);
}

[[maybe_unused]] void initHkType_03fb0010() {
    registerHkClass(0x105bb750u, 0x103ff430u, 0x105bb870u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bb780u, 0x103ff430u);
    writeGuestU32(0x105bb78cu, 0x03fafc34u);
    writeGuestU32(0x105bb790u, 0x00000000u);
    writeGuestU32(0x105bb784u, 0x103ff454u);
    writeGuestU32(0x105bb788u, 0x03fafc30u);
    writeGuestU32(0x105bb794u, 0x00000030u);
    registerHkClass(0x105bb798u, 0x103ff47cu, 0x105bb8b8u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bb7d0u, 0x03fafcacu);
    writeGuestU32(0x105bb7d4u, 0x03fafcb0u);
    writeGuestU32(0x105bb7ccu, 0x103ff4a0u);
    writeGuestU32(0x105bb7d8u, 0x00000000u);
    writeGuestU32(0x105bb7dcu, 0x00000030u);
    writeGuestU32(0x105bb7c8u, 0x103ff47cu);
    registerHkClass(0x105bb7e0u, 0x103ff4c8u, 0x105bb900u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bb818u, 0x03fafd28u);
    writeGuestU32(0x105bb81cu, 0x03fafd2cu);
    writeGuestU32(0x105bb820u, 0x00000000u);
    writeGuestU32(0x105bb810u, 0x103ff4c8u);
    writeGuestU32(0x105bb824u, 0x00000030u);
    writeGuestU32(0x105bb814u, 0x103ff4ecu);
    registerHkClass(0x105bb828u, 0x103ff514u, 0x105bb948u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bb860u, 0x03fafda8u);
    writeGuestU32(0x105bb864u, 0x03fafdacu);
    writeGuestU32(0x105bb868u, 0x00000000u);
    writeGuestU32(0x105bb858u, 0x103ff514u);
    writeGuestU32(0x105bb85cu, 0x103ff538u);
    writeGuestU32(0x105bb86cu, 0x00000030u);
    registerHkClass(0x105bb870u, 0x103ff560u, 0x105bb990u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ff71cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bb8b4u, 0x00000030u);
    writeGuestU32(0x105bb8acu, 0x03fafe34u);
    writeGuestU32(0x105bb8a4u, 0x103ff594u);
    writeGuestU32(0x105bb8a0u, 0x103ff560u);
    writeGuestU32(0x105bb8b0u, 0x00000000u);
    writeGuestU32(0x105bb8a8u, 0x03fafe30u);
    registerHkClass(0x105bb8b8u, 0x103ff5d0u, 0x105bb9d8u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ff734u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bb8e8u, 0x103ff5d0u);
    writeGuestU32(0x105bb8f4u, 0x03fafea8u);
    writeGuestU32(0x105bb8ecu, 0x103ff600u);
    writeGuestU32(0x105bb8f0u, 0x03fafea4u);
    writeGuestU32(0x105bb8fcu, 0x00000030u);
    writeGuestU32(0x105bb8f8u, 0x00000000u);
    registerHkClass(0x105bb900u, 0x103ff63cu, 0x105bba20u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ff74cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bb944u, 0x00000030u);
    writeGuestU32(0x105bb934u, 0x103ff66cu);
    writeGuestU32(0x105bb93cu, 0x03faff1cu);
    writeGuestU32(0x105bb940u, 0x00000000u);
    writeGuestU32(0x105bb938u, 0x03faff18u);
    writeGuestU32(0x105bb930u, 0x103ff63cu);
    registerHkClass(0x105bb948u, 0x103ff6a8u, 0x105bba68u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ff764u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bb988u, 0x00000000u);
    writeGuestU32(0x105bb980u, 0x03faff90u);
    writeGuestU32(0x105bb97cu, 0x103ff6d8u);
    writeGuestU32(0x105bb978u, 0x103ff6a8u);
    writeGuestU32(0x105bb98cu, 0x00000030u);
    writeGuestU32(0x105bb984u, 0x03faff94u);
}

[[maybe_unused]] void initHkType_03fb0838() {
    registerHkClass(0x105bb990u, 0x103ff77cu, 0x105bbb88u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bb9c0u, 0x103ff77cu);
    writeGuestU32(0x105bb9ccu, 0x03fb046cu);
    writeGuestU32(0x105bb9d0u, 0x00000000u);
    writeGuestU32(0x105bb9c4u, 0x103ff79cu);
    writeGuestU32(0x105bb9c8u, 0x03fb0468u);
    writeGuestU32(0x105bb9d4u, 0x0000000cu);
    registerHkClass(0x105bb9d8u, 0x103ff7c0u, 0x105bbab0u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bba10u, 0x03fb04e4u);
    writeGuestU32(0x105bba14u, 0x03fb04e8u);
    writeGuestU32(0x105bba0cu, 0x103ff7e0u);
    writeGuestU32(0x105bba18u, 0x00000000u);
    writeGuestU32(0x105bba1cu, 0x0000000cu);
    writeGuestU32(0x105bba08u, 0x103ff7c0u);
    registerHkClass(0x105bba20u, 0x103ff804u, 0x105bbaf8u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bba58u, 0x03fb0560u);
    writeGuestU32(0x105bba5cu, 0x03fb0564u);
    writeGuestU32(0x105bba60u, 0x00000000u);
    writeGuestU32(0x105bba50u, 0x103ff804u);
    writeGuestU32(0x105bba64u, 0x0000000cu);
    writeGuestU32(0x105bba54u, 0x103ff824u);
    registerHkClass(0x105bba68u, 0x103ff848u, 0x105bbb40u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bbaa0u, 0x03fb05e0u);
    writeGuestU32(0x105bbaa4u, 0x03fb05e4u);
    writeGuestU32(0x105bbaa8u, 0x00000000u);
    writeGuestU32(0x105bba98u, 0x103ff848u);
    writeGuestU32(0x105bba9cu, 0x103ff868u);
    writeGuestU32(0x105bbaacu, 0x0000000cu);
    registerHkClass(0x105bbab0u, 0x103ff88cu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ffa70u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bbaf4u, 0x0000000cu);
    writeGuestU32(0x105bbaecu, 0x03fb0664u);
    writeGuestU32(0x105bbae0u, 0x103ff88cu);
    writeGuestU32(0x105bbaf0u, 0x00000000u);
    writeGuestU32(0x105bbae8u, 0x03fb0660u);
    writeGuestU32(0x105bbae4u, 0x103ff8c4u);
    registerHkClass(0x105bbaf8u, 0x103ff904u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ffa88u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bbb38u, 0x00000000u);
    writeGuestU32(0x105bbb30u, 0x03fb06d4u);
    writeGuestU32(0x105bbb28u, 0x103ff904u);
    writeGuestU32(0x105bbb34u, 0x03fb06d8u);
    writeGuestU32(0x105bbb3cu, 0x0000000cu);
    writeGuestU32(0x105bbb2cu, 0x103ff93cu);
    registerHkClass(0x105bbb40u, 0x103ff97cu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ffaa0u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bbb84u, 0x0000000cu);
    writeGuestU32(0x105bbb7cu, 0x03fb0750u);
    writeGuestU32(0x105bbb80u, 0x00000000u);
    writeGuestU32(0x105bbb70u, 0x103ff97cu);
    writeGuestU32(0x105bbb78u, 0x03fb074cu);
    writeGuestU32(0x105bbb74u, 0x103ff9b4u);
    registerHkClass(0x105bbb88u, 0x103ff9f4u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ffab8u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bbbc8u, 0x00000000u);
    writeGuestU32(0x105bbbc0u, 0x03fb07c4u);
    writeGuestU32(0x105bbbbcu, 0x103ffa28u);
    writeGuestU32(0x105bbbb8u, 0x103ff9f4u);
    writeGuestU32(0x105bbbccu, 0x0000000cu);
    writeGuestU32(0x105bbbc4u, 0x03fb07c8u);
}

[[maybe_unused]] void initHkType_03fb0c98() {
    registerHkClass(0x105bbbd0u, 0x103ffad0u, 0x00000000u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ffc14u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bbc08u, 0x00000000u);
    writeGuestU32(0x105bbc04u, 0x103ffaecu);
    writeGuestU32(0x105bbc00u, 0x103ffad0u);
    writeGuestU32(0x105bbc10u, 0x00000000u);
    writeGuestU32(0x105bbc0cu, 0x03fb0c84u);
    writeGuestU32(0x105bbc14u, 0x00000003u);
    registerHkClass(0x105bbc18u, 0x103ffb08u, 0x105bbbd0u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ffc2cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bbc48u, 0x103ffb08u);
    writeGuestU32(0x105bbc5cu, 0x00000004u);
    writeGuestU32(0x105bbc58u, 0x00000000u);
    writeGuestU32(0x105bbc54u, 0x03fb0c88u);
    writeGuestU32(0x105bbc50u, 0x00000000u);
    writeGuestU32(0x105bbc4cu, 0x103ffb24u);
    registerHkClass(0x105bbc60u, 0x103ffb44u, 0x105bbbd0u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ffc44u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bbc90u, 0x103ffb44u);
    writeGuestU32(0x105bbc9cu, 0x03fb0c8cu);
    writeGuestU32(0x105bbca4u, 0x00000005u);
    writeGuestU32(0x105bbc94u, 0x103ffb60u);
    writeGuestU32(0x105bbca0u, 0x00000000u);
    writeGuestU32(0x105bbc98u, 0x00000000u);
    registerHkClass(0x105bbca8u, 0x103ffb80u, 0x105bbbd0u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ffc74u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bbce8u, 0x00000000u);
    writeGuestU32(0x105bbcd8u, 0x103ffb80u);
    writeGuestU32(0x105bbcdcu, 0x103ffb9cu);
    writeGuestU32(0x105bbce0u, 0x00000000u);
    writeGuestU32(0x105bbce4u, 0x03fb0c90u);
    writeGuestU32(0x105bbcecu, 0x00000006u);
    registerHkClass(0x105bbcf0u, 0x103ffbbcu, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ffca4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bbd28u, 0x00000000u);
    writeGuestU32(0x105bbd20u, 0x103ffbbcu);
    writeGuestU32(0x105bbd24u, 0x103ffbd4u);
    writeGuestU32(0x105bbd34u, 0x00000020u);
    writeGuestU32(0x105bbd2cu, 0x03fb0c94u);
    writeGuestU32(0x105bbd30u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04077018() {
    registerHkClass(0x105bd060u, 0x104088f0u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10408f50u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105bd090u, 0x104088f0u);
    writeGuestU32(0x105bd0a0u, 0x00000000u);
    writeGuestU32(0x105bd094u, 0x1040891cu);
    writeGuestU32(0x105bd0a4u, 0x00000008u);
    writeGuestU32(0x105bd098u, 0x00000000u);
    writeGuestU32(0x105bd09cu, 0x04076f18u);
    registerHkClass(0x105bd0a8u, 0x10408948u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10408f98u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bd0ecu, 0x00000008u);
    writeGuestU32(0x105bd0e0u, 0x04076f1cu);
    writeGuestU32(0x105bd0d8u, 0x10408948u);
    writeGuestU32(0x105bd0e4u, 0x04076f20u);
    writeGuestU32(0x105bd0dcu, 0x10408968u);
    writeGuestU32(0x105bd0e8u, 0x00000000u);
    registerHkClass(0x105bd0f0u, 0x1040898cu, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10408a48u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bd120u, 0x1040898cu);
    writeGuestU32(0x105bd130u, 0x00000000u);
    writeGuestU32(0x105bd128u, 0x00000000u);
    writeGuestU32(0x105bd134u, 0x00000010u);
    writeGuestU32(0x105bd124u, 0x104089a8u);
    writeGuestU32(0x105bd12cu, 0x04076f24u);
    registerHkClass(0x105bd138u, 0x104089c8u, 0x105bd514u, 0x00000220u, 0x00000000u, 0x00000000u,
                    0x10408ae0u, 0x00000001u, 0x10408d40u, 0x00000016u, 0x10408ff8u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    const u32 res0 = finishHkTypeInfo(0x1040882cu);
    writeGuestU32(0x105bd170u, 0x04076fd0u);
    writeGuestU32(0x105bd16cu, 0x104089d4u);
    writeGuestU32(0x105bd17cu, 0x00000220u);
    writeGuestU32(0x105bd168u, 0x104089c8u);
    writeGuestU32(0x105bd178u, res0);
    writeGuestU32(0x105bd174u, 0x04077004u);
}

[[maybe_unused]] void initHkType_040778c8() {
    registerHkClass(0x105bd180u, 0x104092d0u, 0x105bd450u, 0x00000120u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104092a8u);
    writeGuestU32(0x105bd1b0u, 0x104092d0u);
    writeGuestU32(0x105bd1c0u, res0);
    writeGuestU32(0x105bd1c4u, 0x00000120u);
    writeGuestU32(0x105bd1b8u, 0x040776f8u);
    writeGuestU32(0x105bd1bcu, 0x040777ccu);
    writeGuestU32(0x105bd1b4u, 0x104092e8u);
    registerHkClass(0x105bd1c8u, 0x10409304u, 0x105bd180u, 0x00000120u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10409334u);
    writeGuestU32(0x105bd20cu, 0x00000120u);
    writeGuestU32(0x105bd1fcu, 0x10409318u);
    writeGuestU32(0x105bd208u, res1);
    writeGuestU32(0x105bd204u, 0x040778b4u);
    writeGuestU32(0x105bd200u, 0x040777e0u);
    writeGuestU32(0x105bd1f8u, 0x10409304u);
}

[[maybe_unused]] void initHkType_04077acc() {
    const u32 rd0 = readGuestU32(0x104801a8u);
    writeGuestU32(0x104801b4u, rd0);
    registerHkClass(0x105bd210u, 0x10409460u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x104094dcu, 0x00000001u, 0x104801acu, 0x00000004u, 0x104094a4u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105bd240u, 0x10409460u);
    writeGuestU32(0x105bd244u, 0x1040946cu);
    writeGuestU32(0x105bd250u, 0x00000000u);
    writeGuestU32(0x105bd248u, 0x04077ab0u);
    writeGuestU32(0x105bd254u, 0x0000000cu);
    writeGuestU32(0x105bd24cu, 0x04077ac8u);
}

[[maybe_unused]] void initHkType_04077c68() {
    registerHkClass(0x105bd258u, 0x1040957cu, 0x105bd330u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104097bcu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bd288u, 0x1040957cu);
    writeGuestU32(0x105bd294u, 0x04077bbcu);
    writeGuestU32(0x105bd298u, 0x00000000u);
    writeGuestU32(0x105bd290u, 0x04077ba4u);
    writeGuestU32(0x105bd29cu, 0x00000040u);
    writeGuestU32(0x105bd28cu, 0x104095acu);
    registerHkClass(0x105bd2a0u, 0x104095dcu, 0x105bd330u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bd2e4u, 0x00000020u);
    writeGuestU32(0x105bd2d0u, 0x104095dcu);
    writeGuestU32(0x105bd2dcu, 0x04077bd8u);
    writeGuestU32(0x105bd2d8u, 0x04077bc0u);
    writeGuestU32(0x105bd2e0u, 0x00000000u);
    writeGuestU32(0x105bd2d4u, 0x104095fcu);
    registerHkClass(0x105bd2e8u, 0x10409620u, 0x105bd330u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104097ecu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105bd328u, 0x00000000u);
    writeGuestU32(0x105bd324u, 0x04077bf4u);
    writeGuestU32(0x105bd31cu, 0x10409648u);
    writeGuestU32(0x105bd318u, 0x10409620u);
    writeGuestU32(0x105bd32cu, 0x00000040u);
    writeGuestU32(0x105bd320u, 0x04077bdcu);
    registerHkClass(0x105bd330u, 0x10409670u, 0x105d69bcu, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104098c0u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105bd370u, 0x00000000u);
    writeGuestU32(0x105bd368u, 0x04077bf8u);
    writeGuestU32(0x105bd364u, 0x1040968cu);
    writeGuestU32(0x105bd360u, 0x10409670u);
    writeGuestU32(0x105bd374u, 0x00000020u);
    writeGuestU32(0x105bd36cu, 0x04077c10u);
    registerHkClass(0x105bd378u, 0x104096a8u, 0x105bd330u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1040981cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bd3b8u, 0x00000000u);
    writeGuestU32(0x105bd3b4u, 0x04077c2cu);
    writeGuestU32(0x105bd3bcu, 0x00000030u);
    writeGuestU32(0x105bd3acu, 0x104096d0u);
    writeGuestU32(0x105bd3a8u, 0x104096a8u);
    writeGuestU32(0x105bd3b0u, 0x04077c14u);
    registerHkClass(0x105bd3c0u, 0x104096f8u, 0x105bd330u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10409834u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bd3f8u, 0x04077c30u);
    writeGuestU32(0x105bd3fcu, 0x04077c48u);
    writeGuestU32(0x105bd3f4u, 0x10409720u);
    writeGuestU32(0x105bd400u, 0x00000000u);
    writeGuestU32(0x105bd404u, 0x00000030u);
    writeGuestU32(0x105bd3f0u, 0x104096f8u);
    registerHkClass(0x105bd408u, 0x10409748u, 0x105bd330u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bd438u, 0x10409748u);
    writeGuestU32(0x105bd444u, 0x04077c64u);
    writeGuestU32(0x105bd448u, 0x00000000u);
    writeGuestU32(0x105bd43cu, 0x10409770u);
    writeGuestU32(0x105bd44cu, 0x00000020u);
    writeGuestU32(0x105bd440u, 0x04077c4cu);
}

[[maybe_unused]] void initHkType_041c3570() {
    registerHkClass(0x105c9c50u, 0x10411a64u, 0x105ca2c8u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10411ae4u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10411b14u);
    writeGuestU32(0x105c9c80u, 0x10411a64u);
    writeGuestU32(0x105c9c90u, res0);
    writeGuestU32(0x105c9c94u, 0x0000001cu);
    writeGuestU32(0x105c9c88u, 0x041c3400u);
    writeGuestU32(0x105c9c84u, 0x10411a7cu);
    writeGuestU32(0x105c9c8cu, 0x041c3508u);
    registerHkClass(0x105c9c98u, 0x10411a98u, 0x105bacb4u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10411b24u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x10413f20u);
    writeGuestU32(0x105c9cd0u, 0x041c351cu);
    writeGuestU32(0x105c9cccu, 0x10411aa0u);
    writeGuestU32(0x105c9cdcu, 0x00000020u);
    writeGuestU32(0x105c9cc8u, 0x10411a98u);
    writeGuestU32(0x105c9cd8u, res1);
    writeGuestU32(0x105c9cd4u, 0x041c3550u);
}

[[maybe_unused]] void initHkType_041c6a34() {
    const u32 rd0 = readGuestU32(0x104803ecu);
    writeGuestU32(0x10480458u, rd0);
    writeGuestU32(0x10480440u, rd0);
    registerHkClass(0x105c9db8u, 0x104121bcu, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104803f0u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105c9de8u, 0x104121bcu);
    writeGuestU32(0x105c9df0u, 0x00000000u);
    writeGuestU32(0x105c9df4u, 0x041c6990u);
    writeGuestU32(0x105c9decu, 0x104121d4u);
    writeGuestU32(0x105c9dfcu, 0x00000040u);
    writeGuestU32(0x105c9df8u, 0x00000000u);
    registerHkClass(0x105c9e00u, 0x104121f0u, 0x105bacb4u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x104122b8u, 0x00000001u, 0x10412278u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x104122a8u);
    writeGuestU32(0x105c9e38u, 0x041c6994u);
    writeGuestU32(0x105c9e34u, 0x104121fcu);
    writeGuestU32(0x105c9e44u, 0x00000018u);
    writeGuestU32(0x105c9e30u, 0x104121f0u);
    writeGuestU32(0x105c9e40u, res1);
    writeGuestU32(0x105c9e3cu, 0x041c6a20u);
}

[[maybe_unused]] void initHkType_041c811c() {
    registerHkClass(0x105c9fb0u, 0x104127b4u, 0x00000000u, 0x00000054u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041290cu, 0x0000000bu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105c9fe0u, 0x104127b4u);
    writeGuestU32(0x105c9fe8u, 0x041c7e60u);
    writeGuestU32(0x105c9fe4u, 0x104127d0u);
    writeGuestU32(0x105c9ff4u, 0x00000054u);
    writeGuestU32(0x105c9fecu, 0x041c7f58u);
    writeGuestU32(0x105c9ff0u, 0x00000000u);
    registerHkClass(0x105c9ff8u, 0x104127f0u, 0x105bacb4u, 0x00000068u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041282cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x1041285cu);
    writeGuestU32(0x105ca030u, 0x041c80d4u);
    writeGuestU32(0x105ca02cu, 0x10412800u);
    writeGuestU32(0x105ca03cu, 0x00000068u);
    writeGuestU32(0x105ca028u, 0x104127f0u);
    writeGuestU32(0x105ca038u, res0);
    writeGuestU32(0x105ca034u, 0x041c8108u);
}

[[maybe_unused]] void initHkType_041c854c() {
    const u32 rd0 = readGuestU32(0x104804b0u);
    const u32 rd1 = readGuestU32(0x104804b4u);
    writeGuestU32(0x104804d8u, rd0);
    writeGuestU32(0x104804f0u, rd1);
    registerHkClass(0x105ca040u, 0x10412a14u, 0x00000000u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104804b8u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000004u);
    writeGuestU32(0x105ca080u, 0x00000000u);
    writeGuestU32(0x105ca074u, 0x10412a34u);
    writeGuestU32(0x105ca078u, 0x041c8318u);
    writeGuestU32(0x105ca084u, 0x00000014u);
    writeGuestU32(0x105ca070u, 0x10412a14u);
    writeGuestU32(0x105ca07cu, 0x041c8384u);
    registerHkClass(0x105ca088u, 0x10412a58u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x10412ac8u, 0x00000002u, 0x10412af0u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105ca0b8u, 0x10412a58u);
    writeGuestU32(0x105ca0c8u, 0x00000000u);
    writeGuestU32(0x105ca0ccu, 0x0000000cu);
    writeGuestU32(0x105ca0bcu, 0x10412a70u);
    writeGuestU32(0x105ca0c0u, 0x041c8398u);
    writeGuestU32(0x105ca0c4u, 0x041c83ccu);
}

[[maybe_unused]] void initHkType_041cacb8() {
    const u32 rd0 = readGuestU32(0x10480798u);
    writeGuestU32(0x1048095cu, rd0);
    registerHkClass(0x105ca430u, 0x10413734u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1048093cu, 0x00000003u, 0x1041384cu, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105ca460u, 0x10413734u);
    writeGuestU32(0x105ca470u, 0x00000000u);
    writeGuestU32(0x105ca474u, 0x0000000cu);
    writeGuestU32(0x105ca468u, 0x041caa60u);
    writeGuestU32(0x105ca464u, 0x1041374cu);
    writeGuestU32(0x105ca46cu, 0x041caa78u);
    registerHkClass(0x105ca478u, 0x10413768u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041381cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd1 = readGuestU32(0x104807a0u);
    writeGuestU32(0x105ca4acu, 0x1041377cu);
    writeGuestU32(0x105ca4b8u, 0x00000000u);
    writeGuestU32(0x105ca4b0u, 0x041cab18u);
    const u32 rd2 = readGuestU32(0x1048079cu);
    writeGuestU32(0x105ca4a8u, 0x10413768u);
    writeGuestU32(0x104808b4u, rd2);
    writeGuestU32(0x105ca4b4u, 0x041cab1cu);
    writeGuestU32(0x105ca4bcu, 0x00000008u);
    writeGuestU32(0x104808fcu, rd1);
    registerHkClass(0x105ca4c0u, 0x10413794u, 0x105ca2c8u, 0x000000c0u, 0x00000000u, 0x00000000u,
                    0x10413df0u, 0x00000004u, 0x104807a4u, 0x00000011u, 0x10413e40u, 0x00000000u,
                    0x00000000u, 0x00000005u);
    const u32 res3 = finishHkTypeInfo(0x10413718u);
    writeGuestU32(0x105ca4f0u, 0x10413794u);
    writeGuestU32(0x105ca4f8u, 0x041cab20u);
    writeGuestU32(0x105ca504u, 0x000000c0u);
    writeGuestU32(0x105ca4f4u, 0x104137a0u);
    writeGuestU32(0x105ca4fcu, 0x041caca4u);
    writeGuestU32(0x105ca500u, res3);
}

[[maybe_unused]] void initHkType_041cc924() {
    registerHkClass(0x105ca628u, 0x104142fcu, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10414418u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ca664u, 0x041cc75cu);
    writeGuestU32(0x105ca65cu, 0x10414308u);
    writeGuestU32(0x105ca660u, 0x041cc724u);
    writeGuestU32(0x105ca668u, 0x00000000u);
    writeGuestU32(0x105ca66cu, 0x00000008u);
    writeGuestU32(0x105ca658u, 0x104142fcu);
    registerHkClass(0x105ca670u, 0x10414318u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10414448u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10414460u);
    writeGuestU32(0x105ca6a0u, 0x10414318u);
    writeGuestU32(0x105ca6a8u, 0x041cc770u);
    writeGuestU32(0x105ca6b0u, res0);
    writeGuestU32(0x105ca6a4u, 0x10414320u);
    writeGuestU32(0x105ca6b4u, 0x00000014u);
    writeGuestU32(0x105ca6acu, 0x041cc7fcu);
    registerHkClass(0x105ca6b8u, 0x1041432cu, 0x105ca700u, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10414470u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x10414488u);
    writeGuestU32(0x105ca6f0u, 0x041cc810u);
    writeGuestU32(0x105ca6ecu, 0x10414344u);
    writeGuestU32(0x105ca6fcu, 0x00000024u);
    writeGuestU32(0x105ca6e8u, 0x1041432cu);
    writeGuestU32(0x105ca6f8u, res1);
    writeGuestU32(0x105ca6f4u, 0x041cc910u);
}

[[maybe_unused]] void initHkType_041cf65c() {
    registerHkClass(0x105ca810u, 0x10414cd4u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10414d90u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105ca840u, 0x10414cd4u);
    writeGuestU32(0x105ca848u, 0x041cf2ccu);
    writeGuestU32(0x105ca844u, 0x10414cf8u);
    writeGuestU32(0x105ca854u, 0x0000000cu);
    writeGuestU32(0x105ca84cu, 0x041cf300u);
    writeGuestU32(0x105ca850u, 0x00000000u);
    registerHkClass(0x105ca858u, 0x10414d1cu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10414d5cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ca898u, 0x00000000u);
    writeGuestU32(0x105ca890u, 0x041cf3b8u);
    writeGuestU32(0x105ca88cu, 0x10414d34u);
    writeGuestU32(0x105ca888u, 0x10414d1cu);
    writeGuestU32(0x105ca89cu, 0x0000000cu);
    writeGuestU32(0x105ca894u, 0x041cf3ecu);
}

[[maybe_unused]] void initHkType_0421ad1c() {
    registerHkClass(0x105cafd4u, 0x1041a978u, 0x00000000u, 0x000001c0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041ab6cu, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb004u, 0x1041a978u);
    writeGuestU32(0x105cb010u, 0x0421abc4u);
    writeGuestU32(0x105cb00cu, 0x00000000u);
    writeGuestU32(0x105cb018u, 0x000001c0u);
    writeGuestU32(0x105cb008u, 0x1041a998u);
    writeGuestU32(0x105cb014u, 0x00000000u);
    registerHkClass(0x105cb01cu, 0x1041a9bcu, 0x00000000u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041ac2cu, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb05cu, 0x00000000u);
    writeGuestU32(0x105cb058u, 0x0421abc8u);
    writeGuestU32(0x105cb060u, 0x0000001cu);
    writeGuestU32(0x105cb054u, 0x00000000u);
    writeGuestU32(0x105cb04cu, 0x1041a9bcu);
    writeGuestU32(0x105cb050u, 0x1041a9e0u);
    registerHkClass(0x105cb064u, 0x1041aa04u, 0x105b8fdcu, 0x00000028u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041aa4cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10422198u);
    writeGuestU32(0x105cb09cu, 0x0421abccu);
    writeGuestU32(0x105cb098u, 0x1041aa20u);
    writeGuestU32(0x105cb0a8u, 0x00000028u);
    writeGuestU32(0x105cb094u, 0x1041aa04u);
    writeGuestU32(0x105cb0a4u, res0);
    writeGuestU32(0x105cb0a0u, 0x0421ad08u);
}

[[maybe_unused]] void initHkType_0421b030() {
    registerHkClass(0x105cb0acu, 0x1041acecu, 0x00000000u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041ade4u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb0dcu, 0x1041acecu);
    writeGuestU32(0x105cb0ecu, 0x00000000u);
    writeGuestU32(0x105cb0e0u, 0x1041ad0cu);
    writeGuestU32(0x105cb0f0u, 0x00000014u);
    writeGuestU32(0x105cb0e4u, 0x00000000u);
    writeGuestU32(0x105cb0e8u, 0x0421aefcu);
    registerHkClass(0x105cb0f4u, 0x1041ad2cu, 0x105b8fdcu, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041ad6cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104220e8u);
    writeGuestU32(0x105cb12cu, 0x0421af00u);
    writeGuestU32(0x105cb128u, 0x1041ad48u);
    writeGuestU32(0x105cb138u, 0x0000001cu);
    writeGuestU32(0x105cb124u, 0x1041ad2cu);
    writeGuestU32(0x105cb134u, res0);
    writeGuestU32(0x105cb130u, 0x0421b01cu);
}

[[maybe_unused]] void initHkType_0421b2dc() {
    registerHkClass(0x105cb13cu, 0x1041ae74u, 0x00000000u, 0x00000300u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041b0d0u, 0x0000000eu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb16cu, 0x1041ae74u);
    writeGuestU32(0x105cb178u, 0x0421b184u);
    writeGuestU32(0x105cb174u, 0x00000000u);
    writeGuestU32(0x105cb180u, 0x00000300u);
    writeGuestU32(0x105cb170u, 0x1041ae9cu);
    writeGuestU32(0x105cb17cu, 0x00000000u);
    registerHkClass(0x105cb184u, 0x1041aec4u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041b220u, 0x0000000eu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb1c4u, 0x00000000u);
    writeGuestU32(0x105cb1c0u, 0x0421b188u);
    writeGuestU32(0x105cb1c8u, 0x00000030u);
    writeGuestU32(0x105cb1bcu, 0x00000000u);
    writeGuestU32(0x105cb1b4u, 0x1041aec4u);
    writeGuestU32(0x105cb1b8u, 0x1041aeecu);
    registerHkClass(0x105cb1ccu, 0x1041af18u, 0x105b8fdcu, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041b370u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10422320u);
    writeGuestU32(0x105cb204u, 0x0421b18cu);
    writeGuestU32(0x105cb200u, 0x1041af38u);
    writeGuestU32(0x105cb210u, 0x0000002cu);
    writeGuestU32(0x105cb1fcu, 0x1041af18u);
    writeGuestU32(0x105cb20cu, res0);
    writeGuestU32(0x105cb208u, 0x0421b2c8u);
}

[[maybe_unused]] void initHkType_0421bb24() {
    registerHkClass(0x105cb334u, 0x1041b82cu, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041b940u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb364u, 0x1041b82cu);
    writeGuestU32(0x105cb374u, 0x00000000u);
    writeGuestU32(0x105cb368u, 0x1041b850u);
    writeGuestU32(0x105cb378u, 0x00000020u);
    writeGuestU32(0x105cb36cu, 0x00000000u);
    writeGuestU32(0x105cb370u, 0x0421b9f0u);
    registerHkClass(0x105cb37cu, 0x1041b878u, 0x105b8fdcu, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041b8b0u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104223f4u);
    writeGuestU32(0x105cb3c0u, 0x00000020u);
    writeGuestU32(0x105cb3b0u, 0x1041b894u);
    writeGuestU32(0x105cb3bcu, res0);
    writeGuestU32(0x105cb3b8u, 0x0421bb10u);
    writeGuestU32(0x105cb3b4u, 0x0421b9f4u);
    writeGuestU32(0x105cb3acu, 0x1041b878u);
}

[[maybe_unused]] void initHkType_0421bf4c() {
    registerHkClass(0x105cb3c4u, 0x1041b9a0u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041c020u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105cb3fcu, 0x00000000u);
    writeGuestU32(0x105cb408u, 0x00000030u);
    writeGuestU32(0x105cb400u, 0x0421bc7cu);
    writeGuestU32(0x105cb3f8u, 0x1041b9c8u);
    writeGuestU32(0x105cb3f4u, 0x1041b9a0u);
    writeGuestU32(0x105cb404u, 0x00000000u);
    registerHkClass(0x105cb40cu, 0x1041b9f4u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041c068u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105cb44cu, 0x00000000u);
    writeGuestU32(0x105cb448u, 0x0421bc80u);
    writeGuestU32(0x105cb440u, 0x1041ba20u);
    writeGuestU32(0x105cb444u, 0x00000000u);
    writeGuestU32(0x105cb450u, 0x00000030u);
    writeGuestU32(0x105cb43cu, 0x1041b9f4u);
    registerHkClass(0x105cb454u, 0x1041ba4cu, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041bddcu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb48cu, 0x00000000u);
    writeGuestU32(0x105cb498u, 0x00000030u);
    writeGuestU32(0x105cb490u, 0x0421bc84u);
    writeGuestU32(0x105cb488u, 0x1041ba74u);
    writeGuestU32(0x105cb484u, 0x1041ba4cu);
    writeGuestU32(0x105cb494u, 0x00000000u);
    registerHkClass(0x105cb49cu, 0x1041baa0u, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041be0cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb4dcu, 0x00000000u);
    writeGuestU32(0x105cb4d4u, 0x00000000u);
    writeGuestU32(0x105cb4d0u, 0x1041bac8u);
    writeGuestU32(0x105cb4e0u, 0x00000040u);
    writeGuestU32(0x105cb4ccu, 0x1041baa0u);
    writeGuestU32(0x105cb4d8u, 0x0421bc88u);
    registerHkClass(0x105cb4e4u, 0x1041baf4u, 0x00000000u, 0x00000100u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041be3cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb524u, 0x00000000u);
    writeGuestU32(0x105cb520u, 0x0421bc8cu);
    writeGuestU32(0x105cb518u, 0x1041bb14u);
    writeGuestU32(0x105cb514u, 0x1041baf4u);
    writeGuestU32(0x105cb51cu, 0x00000000u);
    writeGuestU32(0x105cb528u, 0x00000100u);
    registerHkClass(0x105cb52cu, 0x1041bb38u, 0x00000000u, 0x00000180u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041be54u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb55cu, 0x1041bb38u);
    writeGuestU32(0x105cb570u, 0x00000180u);
    writeGuestU32(0x105cb564u, 0x00000000u);
    writeGuestU32(0x105cb560u, 0x1041bb5cu);
    writeGuestU32(0x105cb568u, 0x0421bc90u);
    writeGuestU32(0x105cb56cu, 0x00000000u);
    registerHkClass(0x105cb574u, 0x1041bb80u, 0x00000000u, 0x00000200u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041c0b0u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb5acu, 0x00000000u);
    writeGuestU32(0x105cb5a4u, 0x1041bb80u);
    writeGuestU32(0x105cb5a8u, 0x1041bba4u);
    writeGuestU32(0x105cb5b8u, 0x00000200u);
    writeGuestU32(0x105cb5b4u, 0x00000000u);
    writeGuestU32(0x105cb5b0u, 0x0421bc94u);
    registerHkClass(0x105cb5bcu, 0x1041bbccu, 0x00000000u, 0x00000280u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041c0f8u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb5fcu, 0x00000000u);
    writeGuestU32(0x105cb5f0u, 0x1041bbf0u);
    writeGuestU32(0x105cb5ecu, 0x1041bbccu);
    writeGuestU32(0x105cb600u, 0x00000280u);
    writeGuestU32(0x105cb5f8u, 0x0421bc98u);
    writeGuestU32(0x105cb5f4u, 0x00000000u);
    registerHkClass(0x105cb604u, 0x1041bc18u, 0x00000000u, 0x00000100u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041be84u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb63cu, 0x00000000u);
    writeGuestU32(0x105cb640u, 0x0421bc9cu);
    writeGuestU32(0x105cb638u, 0x1041bc40u);
    writeGuestU32(0x105cb634u, 0x1041bc18u);
    writeGuestU32(0x105cb644u, 0x00000000u);
    writeGuestU32(0x105cb648u, 0x00000100u);
    registerHkClass(0x105cb64cu, 0x1041bc6cu, 0x00000000u, 0x00000200u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041be9cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb67cu, 0x1041bc6cu);
    writeGuestU32(0x105cb688u, 0x0421bca0u);
    writeGuestU32(0x105cb680u, 0x1041bc98u);
    writeGuestU32(0x105cb68cu, 0x00000000u);
    writeGuestU32(0x105cb690u, 0x00000200u);
    writeGuestU32(0x105cb684u, 0x00000000u);
    registerHkClass(0x105cb694u, 0x1041bcc4u, 0x00000000u, 0x00000300u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041c158u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb6d4u, 0x00000000u);
    writeGuestU32(0x105cb6c4u, 0x1041bcc4u);
    writeGuestU32(0x105cb6ccu, 0x00000000u);
    writeGuestU32(0x105cb6c8u, 0x1041bcf0u);
    writeGuestU32(0x105cb6d8u, 0x00000300u);
    writeGuestU32(0x105cb6d0u, 0x0421bca4u);
    registerHkClass(0x105cb6dcu, 0x1041bd20u, 0x00000000u, 0x00000400u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041c1a0u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb70cu, 0x1041bd20u);
    writeGuestU32(0x105cb718u, 0x0421bca8u);
    writeGuestU32(0x105cb71cu, 0x00000000u);
    writeGuestU32(0x105cb714u, 0x00000000u);
    writeGuestU32(0x105cb720u, 0x00000400u);
    writeGuestU32(0x105cb710u, 0x1041bd4cu);
    registerHkClass(0x105cb724u, 0x1041bd7cu, 0x00000000u, 0x00000044u, 0x00000000u, 0x00000000u,
                    0x1041beecu, 0x00000001u, 0x1041c200u, 0x00000009u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb754u, 0x1041bd7cu);
    writeGuestU32(0x105cb758u, 0x1041bd94u);
    writeGuestU32(0x105cb764u, 0x00000000u);
    writeGuestU32(0x105cb75cu, 0x0421bcacu);
    writeGuestU32(0x105cb768u, 0x00000044u);
    writeGuestU32(0x105cb760u, 0x0421bda4u);
}

[[maybe_unused]] void initHkType_0421e7e0() {
    registerHkClass(0x105cba54u, 0x1041cba8u, 0x00000000u, 0x00000140u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041cd84u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cba84u, 0x1041cba8u);
    writeGuestU32(0x105cba90u, 0x0421e688u);
    writeGuestU32(0x105cba8cu, 0x00000000u);
    writeGuestU32(0x105cba98u, 0x00000140u);
    writeGuestU32(0x105cba88u, 0x1041cbd0u);
    writeGuestU32(0x105cba94u, 0x00000000u);
    registerHkClass(0x105cba9cu, 0x1041cbfcu, 0x00000000u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041ce14u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cbadcu, 0x00000000u);
    writeGuestU32(0x105cbad8u, 0x0421e68cu);
    writeGuestU32(0x105cbae0u, 0x00000014u);
    writeGuestU32(0x105cbad4u, 0x00000000u);
    writeGuestU32(0x105cbaccu, 0x1041cbfcu);
    writeGuestU32(0x105cbad0u, 0x1041cc28u);
    registerHkClass(0x105cbae4u, 0x1041cc54u, 0x105b8fdcu, 0x00000028u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041ccacu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1042256cu);
    writeGuestU32(0x105cbb1cu, 0x0421e690u);
    writeGuestU32(0x105cbb18u, 0x1041cc78u);
    writeGuestU32(0x105cbb28u, 0x00000028u);
    writeGuestU32(0x105cbb14u, 0x1041cc54u);
    writeGuestU32(0x105cbb24u, res0);
    writeGuestU32(0x105cbb20u, 0x0421e7ccu);
}

[[maybe_unused]] void initHkType_0421eaf4() {
    registerHkClass(0x105cbb2cu, 0x1041cea4u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041cfa0u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cbb5cu, 0x1041cea4u);
    writeGuestU32(0x105cbb6cu, 0x00000000u);
    writeGuestU32(0x105cbb60u, 0x1041ceccu);
    writeGuestU32(0x105cbb70u, 0x00000010u);
    writeGuestU32(0x105cbb64u, 0x00000000u);
    writeGuestU32(0x105cbb68u, 0x0421e9c0u);
    registerHkClass(0x105cbb74u, 0x1041cef4u, 0x105b8fdcu, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041cf44u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104224a8u);
    writeGuestU32(0x105cbbacu, 0x0421e9c4u);
    writeGuestU32(0x105cbba8u, 0x1041cf18u);
    writeGuestU32(0x105cbbb8u, 0x0000001cu);
    writeGuestU32(0x105cbba4u, 0x1041cef4u);
    writeGuestU32(0x105cbbb4u, res0);
    writeGuestU32(0x105cbbb0u, 0x0421eae0u);
}

[[maybe_unused]] void initHkType_04223f2c() {
    registerHkClass(0x105cbf94u, 0x1041df08u, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041e020u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cbfc4u, 0x1041df08u);
    writeGuestU32(0x105cbfd4u, 0x00000000u);
    writeGuestU32(0x105cbfc8u, 0x1041df34u);
    writeGuestU32(0x105cbfd8u, 0x00000050u);
    writeGuestU32(0x105cbfccu, 0x00000000u);
    writeGuestU32(0x105cbfd0u, 0x04223dd8u);
    registerHkClass(0x105cbfdcu, 0x1041df64u, 0x105b8accu, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041e068u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x103f2fe4u);
    writeGuestU32(0x105cc014u, 0x04223ddcu);
    writeGuestU32(0x105cc010u, 0x1041df80u);
    writeGuestU32(0x105cc020u, 0x00000030u);
    writeGuestU32(0x105cc00cu, 0x1041df64u);
    writeGuestU32(0x105cc01cu, res0);
    writeGuestU32(0x105cc018u, 0x04223f18u);
}

[[maybe_unused]] void initHkType_04224aa0() {
    registerHkClass(0x105cc144u, 0x1041e514u, 0x00000000u, 0x00000220u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041eda4u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc174u, 0x1041e514u);
    writeGuestU32(0x105cc180u, 0x04224614u);
    writeGuestU32(0x105cc17cu, 0x00000000u);
    writeGuestU32(0x105cc188u, 0x00000220u);
    writeGuestU32(0x105cc178u, 0x1041e540u);
    writeGuestU32(0x105cc184u, 0x00000000u);
    registerHkClass(0x105cc18cu, 0x1041e570u, 0x00000000u, 0x000001e0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041edecu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc1c4u, 0x00000000u);
    writeGuestU32(0x105cc1d0u, 0x000001e0u);
    writeGuestU32(0x105cc1bcu, 0x1041e570u);
    writeGuestU32(0x105cc1ccu, 0x00000000u);
    writeGuestU32(0x105cc1c8u, 0x04224618u);
    writeGuestU32(0x105cc1c0u, 0x1041e59cu);
    registerHkClass(0x105cc1d4u, 0x1041e5ccu, 0x00000000u, 0x000001a0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041ee34u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc214u, 0x00000000u);
    writeGuestU32(0x105cc204u, 0x1041e5ccu);
    writeGuestU32(0x105cc208u, 0x1041e5f8u);
    writeGuestU32(0x105cc20cu, 0x00000000u);
    writeGuestU32(0x105cc210u, 0x0422461cu);
    writeGuestU32(0x105cc218u, 0x000001a0u);
    registerHkClass(0x105cc21cu, 0x1041e624u, 0x00000000u, 0x00000160u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041ee7cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc24cu, 0x1041e624u);
    writeGuestU32(0x105cc25cu, 0x00000000u);
    writeGuestU32(0x105cc250u, 0x1041e650u);
    writeGuestU32(0x105cc258u, 0x04224620u);
    writeGuestU32(0x105cc254u, 0x00000000u);
    writeGuestU32(0x105cc260u, 0x00000160u);
    registerHkClass(0x105cc264u, 0x1041e680u, 0x00000000u, 0x000000e0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041eec4u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc294u, 0x1041e680u);
    writeGuestU32(0x105cc2a8u, 0x000000e0u);
    writeGuestU32(0x105cc29cu, 0x00000000u);
    writeGuestU32(0x105cc298u, 0x1041e6acu);
    writeGuestU32(0x105cc2a0u, 0x04224624u);
    writeGuestU32(0x105cc2a4u, 0x00000000u);
    registerHkClass(0x105cc2acu, 0x1041e6dcu, 0x00000000u, 0x000000b0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041ef0cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc2e4u, 0x00000000u);
    writeGuestU32(0x105cc2ecu, 0x00000000u);
    writeGuestU32(0x105cc2e0u, 0x1041e708u);
    writeGuestU32(0x105cc2f0u, 0x000000b0u);
    writeGuestU32(0x105cc2e8u, 0x04224628u);
    writeGuestU32(0x105cc2dcu, 0x1041e6dcu);
    registerHkClass(0x105cc2f4u, 0x1041e738u, 0x00000000u, 0x00000080u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041ef54u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc334u, 0x00000000u);
    writeGuestU32(0x105cc330u, 0x0422462cu);
    writeGuestU32(0x105cc324u, 0x1041e738u);
    writeGuestU32(0x105cc32cu, 0x00000000u);
    writeGuestU32(0x105cc338u, 0x00000080u);
    writeGuestU32(0x105cc328u, 0x1041e764u);
    registerHkClass(0x105cc33cu, 0x1041e790u, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041eac0u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc374u, 0x00000000u);
    writeGuestU32(0x105cc370u, 0x1041e7bcu);
    writeGuestU32(0x105cc378u, 0x04224630u);
    writeGuestU32(0x105cc380u, 0x00000040u);
    writeGuestU32(0x105cc37cu, 0x00000000u);
    writeGuestU32(0x105cc36cu, 0x1041e790u);
    registerHkClass(0x105cc384u, 0x1041e7e8u, 0x00000000u, 0x00000080u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041eaf0u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc3b4u, 0x1041e7e8u);
    writeGuestU32(0x105cc3b8u, 0x1041e80cu);
    writeGuestU32(0x105cc3c0u, 0x04224634u);
    writeGuestU32(0x105cc3bcu, 0x00000000u);
    writeGuestU32(0x105cc3c4u, 0x00000000u);
    writeGuestU32(0x105cc3c8u, 0x00000080u);
    registerHkClass(0x105cc3ccu, 0x1041e834u, 0x00000000u, 0x00000100u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041eb08u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc40cu, 0x00000000u);
    writeGuestU32(0x105cc3fcu, 0x1041e834u);
    writeGuestU32(0x105cc400u, 0x1041e858u);
    writeGuestU32(0x105cc404u, 0x00000000u);
    writeGuestU32(0x105cc408u, 0x04224638u);
    writeGuestU32(0x105cc410u, 0x00000100u);
    registerHkClass(0x105cc414u, 0x1041e880u, 0x00000000u, 0x00000180u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041ef9cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc444u, 0x1041e880u);
    writeGuestU32(0x105cc454u, 0x00000000u);
    writeGuestU32(0x105cc450u, 0x0422463cu);
    writeGuestU32(0x105cc44cu, 0x00000000u);
    writeGuestU32(0x105cc448u, 0x1041e8a4u);
    writeGuestU32(0x105cc458u, 0x00000180u);
    registerHkClass(0x105cc45cu, 0x1041e8ccu, 0x00000000u, 0x00000200u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041efe4u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc494u, 0x00000000u);
    writeGuestU32(0x105cc490u, 0x1041e8f4u);
    writeGuestU32(0x105cc48cu, 0x1041e8ccu);
    writeGuestU32(0x105cc4a0u, 0x00000200u);
    writeGuestU32(0x105cc498u, 0x04224640u);
    writeGuestU32(0x105cc49cu, 0x00000000u);
    registerHkClass(0x105cc4a4u, 0x1041e91cu, 0x00000000u, 0x00000100u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041eb38u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc4e8u, 0x00000100u);
    writeGuestU32(0x105cc4e0u, 0x04224644u);
    writeGuestU32(0x105cc4dcu, 0x00000000u);
    writeGuestU32(0x105cc4d8u, 0x1041e948u);
    writeGuestU32(0x105cc4e4u, 0x00000000u);
    writeGuestU32(0x105cc4d4u, 0x1041e91cu);
    registerHkClass(0x105cc4ecu, 0x1041e978u, 0x00000000u, 0x00000200u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041eb50u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc51cu, 0x1041e978u);
    writeGuestU32(0x105cc520u, 0x1041e9a4u);
    writeGuestU32(0x105cc52cu, 0x00000000u);
    writeGuestU32(0x105cc528u, 0x04224648u);
    writeGuestU32(0x105cc530u, 0x00000200u);
    writeGuestU32(0x105cc524u, 0x00000000u);
    registerHkClass(0x105cc534u, 0x1041e9d4u, 0x00000000u, 0x00000300u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041f044u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc564u, 0x1041e9d4u);
    writeGuestU32(0x105cc568u, 0x1041ea00u);
    writeGuestU32(0x105cc56cu, 0x00000000u);
    writeGuestU32(0x105cc578u, 0x00000300u);
    writeGuestU32(0x105cc574u, 0x00000000u);
    writeGuestU32(0x105cc570u, 0x0422464cu);
    registerHkClass(0x105cc57cu, 0x1041ea30u, 0x00000000u, 0x00000400u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041f08cu, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc5bcu, 0x00000000u);
    writeGuestU32(0x105cc5b4u, 0x00000000u);
    writeGuestU32(0x105cc5c0u, 0x00000400u);
    writeGuestU32(0x105cc5b8u, 0x04224650u);
    writeGuestU32(0x105cc5b0u, 0x1041ea60u);
    writeGuestU32(0x105cc5acu, 0x1041ea30u);
    registerHkClass(0x105cc5c4u, 0x1041ea90u, 0x00000000u, 0x00000074u, 0x00000000u, 0x00000000u,
                    0x1041ebb0u, 0x00000001u, 0x1041f0ecu, 0x0000000du, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105cc5f4u, 0x1041ea90u);
    writeGuestU32(0x105cc604u, 0x00000000u);
    writeGuestU32(0x105cc608u, 0x00000074u);
    writeGuestU32(0x105cc5f8u, 0x1041eaa8u);
    writeGuestU32(0x105cc5fcu, 0x04224654u);
    writeGuestU32(0x105cc600u, 0x042247dcu);
}

[[maybe_unused]] void initHkType_04228f14() {
    registerHkClass(0x105ccbc4u, 0x104206a0u, 0x00000000u, 0x00000100u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042083cu, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ccbf4u, 0x104206a0u);
    writeGuestU32(0x105ccc00u, 0x04228dbcu);
    writeGuestU32(0x105ccbfcu, 0x00000000u);
    writeGuestU32(0x105ccc08u, 0x00000100u);
    writeGuestU32(0x105ccbf8u, 0x104206c4u);
    writeGuestU32(0x105ccc04u, 0x00000000u);
    registerHkClass(0x105ccc0cu, 0x104206ecu, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104208b4u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ccc4cu, 0x00000000u);
    writeGuestU32(0x105ccc48u, 0x04228dc0u);
    writeGuestU32(0x105ccc50u, 0x00000010u);
    writeGuestU32(0x105ccc44u, 0x00000000u);
    writeGuestU32(0x105ccc3cu, 0x104206ecu);
    writeGuestU32(0x105ccc40u, 0x10420714u);
    registerHkClass(0x105ccc54u, 0x1042073cu, 0x105b8fdcu, 0x00000028u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042078cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104229d0u);
    writeGuestU32(0x105ccc8cu, 0x04228dc4u);
    writeGuestU32(0x105ccc88u, 0x1042075cu);
    writeGuestU32(0x105ccc98u, 0x00000028u);
    writeGuestU32(0x105ccc84u, 0x1042073cu);
    writeGuestU32(0x105ccc94u, res0);
    writeGuestU32(0x105ccc90u, 0x04228f00u);
}

[[maybe_unused]] void initHkType_04229228() {
    registerHkClass(0x105ccc9cu, 0x1042092cu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10420a04u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cccccu, 0x1042092cu);
    writeGuestU32(0x105cccdcu, 0x00000000u);
    writeGuestU32(0x105cccd0u, 0x10420950u);
    writeGuestU32(0x105ccce0u, 0x0000000cu);
    writeGuestU32(0x105cccd4u, 0x00000000u);
    writeGuestU32(0x105cccd8u, 0x042290f4u);
    registerHkClass(0x105ccce4u, 0x10420974u, 0x105b8fdcu, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104209bcu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10422918u);
    writeGuestU32(0x105ccd1cu, 0x042290f8u);
    writeGuestU32(0x105ccd18u, 0x10420994u);
    writeGuestU32(0x105ccd28u, 0x0000001cu);
    writeGuestU32(0x105ccd14u, 0x10420974u);
    writeGuestU32(0x105ccd24u, res0);
    writeGuestU32(0x105ccd20u, 0x04229214u);
}

[[maybe_unused]] void initHkType_04229a7c() {
    registerHkClass(0x105ccd74u, 0x10420be4u, 0x00000000u, 0x000000c0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10420d5cu, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ccda4u, 0x10420be4u);
    writeGuestU32(0x105ccdb0u, 0x04229924u);
    writeGuestU32(0x105ccdacu, 0x00000000u);
    writeGuestU32(0x105ccdb8u, 0x000000c0u);
    writeGuestU32(0x105ccda8u, 0x10420c08u);
    writeGuestU32(0x105ccdb4u, 0x00000000u);
    registerHkClass(0x105ccdbcu, 0x10420c30u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10420dbcu, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ccdfcu, 0x00000000u);
    writeGuestU32(0x105ccdf8u, 0x04229928u);
    writeGuestU32(0x105cce00u, 0x00000010u);
    writeGuestU32(0x105ccdf4u, 0x00000000u);
    writeGuestU32(0x105ccdecu, 0x10420c30u);
    writeGuestU32(0x105ccdf0u, 0x10420c54u);
    registerHkClass(0x105cce04u, 0x10420c7cu, 0x105b8fdcu, 0x00000028u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10420cccu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10422b54u);
    writeGuestU32(0x105cce3cu, 0x0422992cu);
    writeGuestU32(0x105cce38u, 0x10420c9cu);
    writeGuestU32(0x105cce48u, 0x00000028u);
    writeGuestU32(0x105cce34u, 0x10420c7cu);
    writeGuestU32(0x105cce44u, res0);
    writeGuestU32(0x105cce40u, 0x04229a68u);
}

[[maybe_unused]] void initHkType_04229d90() {
    registerHkClass(0x105cce4cu, 0x10420e1cu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10420eecu, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cce7cu, 0x10420e1cu);
    writeGuestU32(0x105cce8cu, 0x00000000u);
    writeGuestU32(0x105cce80u, 0x10420e3cu);
    writeGuestU32(0x105cce90u, 0x0000000cu);
    writeGuestU32(0x105cce84u, 0x00000000u);
    writeGuestU32(0x105cce88u, 0x04229c5cu);
    registerHkClass(0x105cce94u, 0x10420e60u, 0x105b8fdcu, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10420ea4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10422aa0u);
    writeGuestU32(0x105cceccu, 0x04229c60u);
    writeGuestU32(0x105ccec8u, 0x10420e7cu);
    writeGuestU32(0x105cced8u, 0x0000001cu);
    writeGuestU32(0x105ccec4u, 0x10420e60u);
    writeGuestU32(0x105cced4u, res0);
    writeGuestU32(0x105cced0u, 0x04229d7cu);
}

[[maybe_unused]] void initHkType_0422c324() {
    registerHkClass(0x105ccffcu, 0x1042182cu, 0x00000000u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104218d8u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cd02cu, 0x1042182cu);
    writeGuestU32(0x105cd03cu, 0x00000000u);
    writeGuestU32(0x105cd030u, 0x10421858u);
    writeGuestU32(0x105cd040u, 0x00000006u);
    writeGuestU32(0x105cd034u, 0x00000000u);
    writeGuestU32(0x105cd038u, 0x0422c0d0u);
    registerHkClass(0x105cd044u, 0x10421888u, 0x105b8accu, 0x00000088u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10421a04u, 0x0000000eu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    const u32 res0 = finishHkTypeInfo(0x103f0910u);
    writeGuestU32(0x105cd07cu, 0x0422c0d4u);
    writeGuestU32(0x105cd078u, 0x104218acu);
    writeGuestU32(0x105cd088u, 0x00000088u);
    writeGuestU32(0x105cd074u, 0x10421888u);
    writeGuestU32(0x105cd084u, res0);
    writeGuestU32(0x105cd080u, 0x0422c310u);
}

[[maybe_unused]] void initHkType_0422c624() {
    registerHkClass(0x105cd08cu, 0x10421b54u, 0x00000000u, 0x00000160u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10421d34u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cd0bcu, 0x10421b54u);
    writeGuestU32(0x105cd0c8u, 0x0422c47cu);
    writeGuestU32(0x105cd0c4u, 0x00000000u);
    writeGuestU32(0x105cd0d0u, 0x00000160u);
    writeGuestU32(0x105cd0c0u, 0x10421b78u);
    writeGuestU32(0x105cd0ccu, 0x00000000u);
    registerHkClass(0x105cd0d4u, 0x10421ba0u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10421d7cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cd10cu, 0x00000000u);
    writeGuestU32(0x105cd118u, 0x00000020u);
    writeGuestU32(0x105cd104u, 0x10421ba0u);
    writeGuestU32(0x105cd114u, 0x00000000u);
    writeGuestU32(0x105cd110u, 0x0422c480u);
    writeGuestU32(0x105cd108u, 0x10421bc8u);
    registerHkClass(0x105cd11cu, 0x10421bf0u, 0x00000000u, 0x00000160u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10421dc4u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cd154u, 0x00000000u);
    writeGuestU32(0x105cd158u, 0x0422c484u);
    writeGuestU32(0x105cd160u, 0x00000160u);
    writeGuestU32(0x105cd150u, 0x10421c14u);
    writeGuestU32(0x105cd15cu, 0x00000000u);
    writeGuestU32(0x105cd14cu, 0x10421bf0u);
    registerHkClass(0x105cd164u, 0x10421c3cu, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10421e0cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cd1a4u, 0x00000000u);
    writeGuestU32(0x105cd1a0u, 0x0422c488u);
    writeGuestU32(0x105cd198u, 0x10421c64u);
    writeGuestU32(0x105cd19cu, 0x00000000u);
    writeGuestU32(0x105cd1a8u, 0x00000020u);
    writeGuestU32(0x105cd194u, 0x10421c3cu);
    registerHkClass(0x105cd1acu, 0x10421c8cu, 0x105b8fdcu, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10421e54u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10422e68u);
    writeGuestU32(0x105cd1e4u, 0x0422c48cu);
    writeGuestU32(0x105cd1e0u, 0x10421ca4u);
    writeGuestU32(0x105cd1f0u, 0x00000040u);
    writeGuestU32(0x105cd1dcu, 0x10421c8cu);
    writeGuestU32(0x105cd1ecu, res0);
    writeGuestU32(0x105cd1e8u, 0x0422c610u);
}

[[maybe_unused]] void initHkType_0422ca4c() {
    registerHkClass(0x105cd1f4u, 0x10421eb4u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10421fd8u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cd224u, 0x10421eb4u);
    writeGuestU32(0x105cd230u, 0x0422c8f4u);
    writeGuestU32(0x105cd22cu, 0x00000000u);
    writeGuestU32(0x105cd238u, 0x00000020u);
    writeGuestU32(0x105cd228u, 0x10421ed4u);
    writeGuestU32(0x105cd234u, 0x00000000u);
    registerHkClass(0x105cd23cu, 0x10421ef4u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10422020u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cd274u, 0x00000000u);
    writeGuestU32(0x105cd270u, 0x10421f14u);
    writeGuestU32(0x105cd278u, 0x0422c8f8u);
    writeGuestU32(0x105cd26cu, 0x10421ef4u);
    writeGuestU32(0x105cd280u, 0x00000020u);
    writeGuestU32(0x105cd27cu, 0x00000000u);
    registerHkClass(0x105cd284u, 0x10421f34u, 0x105b8fdcu, 0x00000028u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10421f68u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x10422d4cu);
    writeGuestU32(0x105cd2bcu, 0x0422c8fcu);
    writeGuestU32(0x105cd2b8u, 0x10421f48u);
    writeGuestU32(0x105cd2c8u, 0x00000028u);
    writeGuestU32(0x105cd2b4u, 0x10421f34u);
    writeGuestU32(0x105cd2c4u, res0);
    writeGuestU32(0x105cd2c0u, 0x0422ca38u);
}

[[maybe_unused]] void initHkType_0423d914() {
    registerHkClass(0x105cd4acu, 0x1042327cu, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10423504u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cd4e0u, 0x104232a8u);
    writeGuestU32(0x105cd4e4u, 0x0423d644u);
    writeGuestU32(0x105cd4f0u, 0x00000040u);
    writeGuestU32(0x105cd4dcu, 0x1042327cu);
    writeGuestU32(0x105cd4ecu, 0x00000000u);
    writeGuestU32(0x105cd4e8u, 0x0423d678u);
    registerHkClass(0x105cd4f4u, 0x104232d4u, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042357cu, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cd524u, 0x104232d4u);
    writeGuestU32(0x105cd52cu, 0x0423d6d4u);
    writeGuestU32(0x105cd528u, 0x104232f8u);
    writeGuestU32(0x105cd530u, 0x0423d708u);
    writeGuestU32(0x105cd534u, 0x00000000u);
    writeGuestU32(0x105cd538u, 0x00000040u);
    registerHkClass(0x105cd53cu, 0x10423320u, 0x00000000u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104235f4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cd57cu, 0x00000000u);
    writeGuestU32(0x105cd570u, 0x1042334cu);
    writeGuestU32(0x105cd56cu, 0x10423320u);
    writeGuestU32(0x105cd574u, 0x0423d764u);
    writeGuestU32(0x105cd578u, 0x0423d798u);
    writeGuestU32(0x105cd580u, 0x00000070u);
    registerHkClass(0x105cd584u, 0x10423378u, 0x105b95e8u, 0x0000003cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104236b4u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x10425df4u);
    writeGuestU32(0x105cd5bcu, 0x0423d80cu);
    writeGuestU32(0x105cd5b8u, 0x10423394u);
    writeGuestU32(0x105cd5c8u, 0x0000003cu);
    writeGuestU32(0x105cd5b4u, 0x10423378u);
    writeGuestU32(0x105cd5c4u, res0);
    writeGuestU32(0x105cd5c0u, 0x0423d900u);
}

[[maybe_unused]] void initHkType_0423dd40() {
    const u32 rd0 = readGuestU32(0x10480cbcu);
    writeGuestU32(0x10480cc8u, rd0);
    registerHkClass(0x105cd614u, 0x104237dcu, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x10423834u, 0x00000001u, 0x10480cc0u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cd644u, 0x104237dcu);
    writeGuestU32(0x105cd654u, 0x00000000u);
    writeGuestU32(0x105cd658u, 0x00000008u);
    writeGuestU32(0x105cd648u, 0x104237f4u);
    writeGuestU32(0x105cd64cu, 0x0423dcd4u);
    writeGuestU32(0x105cd650u, 0x0423dd2cu);
}

[[maybe_unused]] void initHkType_0423e990() {
    registerHkClass(0x105cd854u, 0x1042406cu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104240c4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cd884u, 0x1042406cu);
    writeGuestU32(0x105cd894u, 0x00000000u);
    writeGuestU32(0x105cd898u, 0x0000000cu);
    writeGuestU32(0x105cd890u, 0x0423e98cu);
    writeGuestU32(0x105cd888u, 0x10424088u);
    writeGuestU32(0x105cd88cu, 0x0423e988u);
    registerHkClass(0x105cd89cu, 0x104240a8u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0423f510() {
    const u32 rd0 = readGuestU32(0x1047f810u);
    writeGuestU32(0x10480f9cu, rd0);
    registerHkClass(0x105cda34u, 0x104246ecu, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10480f7cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd1 = readGuestU32(0x1047f818u);
    writeGuestU32(0x105cda6cu, 0x0423f244u);
    writeGuestU32(0x10480fccu, rd1);
    writeGuestU32(0x105cda70u, 0x0423f294u);
    writeGuestU32(0x105cda74u, 0x00000000u);
    writeGuestU32(0x105cda64u, 0x104246ecu);
    writeGuestU32(0x105cda78u, 0x00000008u);
    writeGuestU32(0x105cda68u, 0x10424710u);
    registerHkClass(0x105cda7cu, 0x10424734u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10480facu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cdaacu, 0x10424734u);
    const u32 rd2 = readGuestU32(0x1047f814u);
    writeGuestU32(0x105cdab4u, 0x0423f2a4u);
    writeGuestU32(0x10480ffcu, rd2);
    writeGuestU32(0x105cdabcu, 0x00000000u);
    writeGuestU32(0x105cdac0u, 0x00000008u);
    writeGuestU32(0x105cdab8u, 0x0423f2f4u);
    writeGuestU32(0x105cdab0u, 0x10424754u);
    registerHkClass(0x105cdac4u, 0x10424778u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10480fdcu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cdb08u, 0x00000008u);
    writeGuestU32(0x105cdb00u, 0x0423f354u);
    writeGuestU32(0x105cdb04u, 0x00000000u);
    writeGuestU32(0x105cdaf8u, 0x1042479cu);
    writeGuestU32(0x105cdafcu, 0x0423f304u);
    writeGuestU32(0x105cdaf4u, 0x10424778u);
    registerHkClass(0x105cdb0cu, 0x104247c4u, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042483cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cdb3cu, 0x104247c4u);
    writeGuestU32(0x105cdb40u, 0x104247dcu);
    writeGuestU32(0x105cdb44u, 0x0423f364u);
    writeGuestU32(0x105cdb48u, 0x0423f398u);
    writeGuestU32(0x105cdb4cu, 0x00000000u);
    writeGuestU32(0x105cdb50u, 0x00000050u);
    registerHkClass(0x105cdb54u, 0x104247f8u, 0x105b93a8u, 0x000000a0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104248e4u, 0x00000009u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res3 = finishHkTypeInfo(0x10426704u);
    writeGuestU32(0x105cdb8cu, 0x0423f3a8u);
    writeGuestU32(0x105cdb88u, 0x1042480cu);
    writeGuestU32(0x105cdb98u, 0x000000a0u);
    writeGuestU32(0x105cdb84u, 0x104247f8u);
    writeGuestU32(0x105cdb94u, res3);
    writeGuestU32(0x105cdb90u, 0x0423f4fcu);
}

[[maybe_unused]] void initHkType_0423fddc() {
    registerHkClass(0x105cdb9cu, 0x104249bcu, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10424db0u);
    writeGuestU32(0x105cdbd8u, 0x0423f87cu);
    writeGuestU32(0x105cdbd4u, 0x0423f820u);
    writeGuestU32(0x105cdbd0u, 0x104249ecu);
    writeGuestU32(0x105cdbdcu, res0);
    writeGuestU32(0x105cdbccu, 0x104249bcu);
    writeGuestU32(0x105cdbe0u, 0x00000008u);
    registerHkClass(0x105cdbe4u, 0x10424a20u, 0x105cdb9cu, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10424dc0u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10424dd8u);
    writeGuestU32(0x105cdc1cu, 0x0423f890u);
    writeGuestU32(0x105cdc24u, res1);
    writeGuestU32(0x105cdc18u, 0x10424a58u);
    writeGuestU32(0x105cdc14u, 0x10424a20u);
    writeGuestU32(0x105cdc20u, 0x0423f91cu);
    writeGuestU32(0x105cdc28u, 0x00000014u);
    registerHkClass(0x105cdc2cu, 0x10424a94u, 0x105cdb9cu, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10424de8u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res2 = finishHkTypeInfo(0x10424e00u);
    writeGuestU32(0x105cdc70u, 0x00000014u);
    writeGuestU32(0x105cdc6cu, res2);
    writeGuestU32(0x105cdc5cu, 0x10424a94u);
    writeGuestU32(0x105cdc60u, 0x10424ac8u);
    writeGuestU32(0x105cdc64u, 0x0423f930u);
    writeGuestU32(0x105cdc68u, 0x0423f9bcu);
    registerHkClass(0x105cdc74u, 0x10424b00u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10424e10u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res3 = finishHkTypeInfo(0x10424e28u);
    writeGuestU32(0x105cdcacu, 0x0423f9d0u);
    writeGuestU32(0x105cdca8u, 0x10424b38u);
    writeGuestU32(0x105cdcb4u, res3);
    writeGuestU32(0x105cdcb0u, 0x0423fa5cu);
    writeGuestU32(0x105cdca4u, 0x10424b00u);
    writeGuestU32(0x105cdcb8u, 0x00000014u);
    registerHkClass(0x105cdcbcu, 0x10424b74u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10424e38u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res4 = finishHkTypeInfo(0x10424e50u);
    writeGuestU32(0x105cdd00u, 0x00000014u);
    writeGuestU32(0x105cdcf4u, 0x0423fa70u);
    writeGuestU32(0x105cdcf0u, 0x10424bb0u);
    writeGuestU32(0x105cdcecu, 0x10424b74u);
    writeGuestU32(0x105cdcf8u, 0x0423fafcu);
    writeGuestU32(0x105cdcfcu, res4);
    registerHkClass(0x105cdd04u, 0x10424bf0u, 0x105bacb4u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10424e60u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res5 = finishHkTypeInfo(0x10424e90u);
    writeGuestU32(0x105cdd44u, res5);
    writeGuestU32(0x105cdd34u, 0x10424bf0u);
    writeGuestU32(0x105cdd38u, 0x10424c1cu);
    writeGuestU32(0x105cdd3cu, 0x0423fb10u);
    writeGuestU32(0x105cdd48u, 0x00000020u);
    writeGuestU32(0x105cdd40u, 0x0423fbccu);
    registerHkClass(0x105cdd4cu, 0x10424c48u, 0x105bacb4u, 0x00000088u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x104250d0u, 0x0000000bu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res6 = finishHkTypeInfo(0x10426af0u);
    writeGuestU32(0x105cdd7cu, 0x10424c48u);
    writeGuestU32(0x105cdd80u, 0x10424c64u);
    writeGuestU32(0x105cdd90u, 0x00000088u);
    writeGuestU32(0x105cdd88u, 0x0423fdc8u);
    writeGuestU32(0x105cdd8cu, res6);
    writeGuestU32(0x105cdd84u, 0x0423fbe0u);
}

[[maybe_unused]] void initHkType_04240c60() {
    const u32 rd0 = readGuestU32(0x1048100cu);
    writeGuestU32(0x10481018u, rd0);
    registerHkClass(0x105cde6cu, 0x10425624u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x1042569cu, 0x00000001u, 0x10481010u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cde9cu, 0x10425624u);
    writeGuestU32(0x105cdeacu, 0x00000000u);
    writeGuestU32(0x105cdeb0u, 0x00000008u);
    writeGuestU32(0x105cdea0u, 0x10425640u);
    writeGuestU32(0x105cdea4u, 0x04240bf4u);
    writeGuestU32(0x105cdea8u, 0x04240c4cu);
}

[[maybe_unused]] void initHkType_04244ee0() {
    registerHkClass(0x105ce104u, 0x1042721cu, 0x105bacb4u, 0x00000098u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10427350u, 0x0000000eu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x10428a54u);
    writeGuestU32(0x105ce134u, 0x1042721cu);
    writeGuestU32(0x105ce144u, res0);
    writeGuestU32(0x105ce138u, 0x10427234u);
    writeGuestU32(0x105ce148u, 0x00000098u);
    writeGuestU32(0x105ce140u, 0x04244e2cu);
    writeGuestU32(0x105ce13cu, 0x04244df8u);
    registerHkClass(0x105ce14cu, 0x10427250u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104272d0u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x10428a84u);
    writeGuestU32(0x105ce184u, 0x04244e40u);
    writeGuestU32(0x105ce180u, 0x10427274u);
    writeGuestU32(0x105ce190u, 0x00000014u);
    writeGuestU32(0x105ce17cu, 0x10427250u);
    writeGuestU32(0x105ce18cu, res1);
    writeGuestU32(0x105ce188u, 0x04244eccu);
}

[[maybe_unused]] void initHkType_042459d4() {
    registerHkClass(0x105ce2e4u, 0x10427decu, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10427f2cu, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ce314u, 0x10427decu);
    writeGuestU32(0x105ce324u, 0x00000000u);
    writeGuestU32(0x105ce318u, 0x10427e18u);
    writeGuestU32(0x105ce328u, 0x00000010u);
    writeGuestU32(0x105ce31cu, 0x00000000u);
    writeGuestU32(0x105ce320u, 0x04245890u);
    registerHkClass(0x105ce32cu, 0x10427e48u, 0x105b96a8u, 0x0000003cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10427ee4u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10428da0u);
    writeGuestU32(0x105ce364u, 0x04245894u);
    writeGuestU32(0x105ce360u, 0x10427e60u);
    writeGuestU32(0x105ce370u, 0x0000003cu);
    writeGuestU32(0x105ce35cu, 0x10427e48u);
    writeGuestU32(0x105ce36cu, res0);
    writeGuestU32(0x105ce368u, 0x042459c0u);
}

[[maybe_unused]] void initHkType_04245ec4() {
    const u32 rd0 = readGuestU32(0x10481104u);
    const u32 rd1 = readGuestU32(0x10481108u);
    writeGuestU32(0x104811d4u, rd0);
    writeGuestU32(0x1048121cu, rd1);
    writeGuestU32(0x104811ecu, rd1);
    writeGuestU32(0x10481204u, rd1);
    registerHkClass(0x105ce3bcu, 0x10427fe8u, 0x00000000u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x10428170u, 0x00000002u, 0x1048110cu, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ce3fcu, 0x00000000u);
    writeGuestU32(0x105ce3f8u, 0x04245cecu);
    writeGuestU32(0x105ce3f0u, 0x1042801cu);
    writeGuestU32(0x105ce3ecu, 0x10427fe8u);
    writeGuestU32(0x105ce3f4u, 0x00000000u);
    writeGuestU32(0x105ce400u, 0x0000001cu);
    registerHkClass(0x105ce404u, 0x10428054u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10428198u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ce434u, 0x10428054u);
    writeGuestU32(0x105ce440u, 0x04245cf0u);
    writeGuestU32(0x105ce43cu, 0x00000000u);
    writeGuestU32(0x105ce444u, 0x00000000u);
    writeGuestU32(0x105ce438u, 0x1042808cu);
    writeGuestU32(0x105ce448u, 0x00000004u);
    registerHkClass(0x105ce44cu, 0x104280c8u, 0x105b96a8u, 0x00000084u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042840cu, 0x0000000du, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res2 = finishHkTypeInfo(0x10428f70u);
    writeGuestU32(0x105ce48cu, res2);
    writeGuestU32(0x105ce484u, 0x04245cf4u);
    writeGuestU32(0x105ce480u, 0x104280e8u);
    writeGuestU32(0x105ce490u, 0x00000084u);
    writeGuestU32(0x105ce488u, 0x04245eb0u);
    writeGuestU32(0x105ce47cu, 0x104280c8u);
}

[[maybe_unused]] void initHkType_04263c64() {
    writeGuestU8(0x105ce7a5u, static_cast<u8>(0x05u));
    writeGuestU8(0x105ce7a4u, static_cast<u8>(0x05u));
    writeGuestU8(0x105ce7a2u, static_cast<u8>(0x01u));
    writeGuestU8(0x105ce7a6u, static_cast<u8>(0x05u));
    writeGuestU8(0x105ce7a0u, static_cast<u8>(0x01u));
    writeGuestU8(0x105ce7a1u, static_cast<u8>(0x01u));
    writeGuestU8(0x105ce7a3u, static_cast<u8>(0x01u));
    writeGuestU8(0x105ce7a8u, static_cast<u8>(0x02u));
    writeGuestU8(0x105ce7a7u, static_cast<u8>(0x05u));
    registerHkClass(0x105ce698u, 0x104299c4u, 0x00000000u, 0x00000038u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10429f08u, 0x0000000eu, 0x1042a058u, 0x00000000u,
                    0x00000000u, 0x00000009u);
    writeGuestU32(0x105ce6d0u, 0x04263c5cu);
    writeGuestU32(0x105ce6ccu, 0x104299e8u);
    writeGuestU32(0x105ce6dcu, 0x00000038u);
    writeGuestU32(0x105ce6c8u, 0x104299c4u);
    writeGuestU32(0x105ce6d8u, 0x00000000u);
    writeGuestU32(0x105ce6d4u, 0x04263c60u);
}

[[maybe_unused]] void initHkType_042724d4() {
    const u32 rd0 = readGuestU32(0x10481a1cu);
    writeGuestU8(0x105ceee1u, static_cast<u8>(0xfeu));
    writeGuestU32(0x10481a28u, rd0);
    writeGuestU8(0x105ceee0u, static_cast<u8>(0x00u));
    registerHkClass(0x105ceeb0u, 0x1042c434u, 0x105bacb4u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x1042c464u, 0x00000001u, 0x10481a20u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
}

[[maybe_unused]] void initHkType_04272568() {
    const u32 rd0 = readGuestU32(0x10481a38u);
    writeGuestU8(0x105cef15u, static_cast<u8>(0xfeu));
    writeGuestU32(0x10481a44u, rd0);
    writeGuestU8(0x105cef14u, static_cast<u8>(0x00u));
    registerHkClass(0x105ceee4u, 0x1042c4b8u, 0x105bacb4u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x1042c4e4u, 0x00000001u, 0x10481a3cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04272648() {
    const u32 rd0 = readGuestU32(0x10481a54u);
    const u32 rd1 = readGuestU32(0x10481a58u);
    writeGuestU32(0x10481aacu, rd0);
    writeGuestU32(0x10481ac4u, rd1);
    registerHkClass(0x105cef18u, 0x1042c530u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x1042c5c8u, 0x00000002u, 0x10481a5cu, 0x00000005u, 0x1042c5f0u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105cef48u, 0x1042c530u);
    writeGuestU32(0x105cef4cu, 0x1042c54cu);
    writeGuestU32(0x105cef58u, 0x00000000u);
    writeGuestU32(0x105cef50u, 0x042725f8u);
    writeGuestU32(0x105cef5cu, 0x00000010u);
    writeGuestU32(0x105cef54u, 0x04272644u);
}

[[maybe_unused]] void initHkType_04272e20() {
    writeGuestU8(0x105cf140u, static_cast<u8>(0x00u));
    writeGuestU8(0x105cf141u, static_cast<u8>(0xfeu));
    registerHkClass(0x105cf110u, 0x1042cd90u, 0x105bacb4u, 0x00000010u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x1042cda8u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04272ee8() {
    const u32 rd0 = readGuestU32(0x10481bc8u);
    const u32 rd1 = readGuestU32(0x10481bccu);
    writeGuestU8(0x105cf18cu, static_cast<u8>(0x00u));
    writeGuestU32(0x10481db8u, rd0);
    writeGuestU32(0x10481da0u, rd1);
    writeGuestU8(0x105cf18du, static_cast<u8>(0xfeu));
    registerHkClass(0x105cf144u, 0x1042cdc0u, 0x105bacb4u, 0x000000a0u, 0x00000000u, 0x00000000u,
                    0x1042cedcu, 0x00000003u, 0x10481bd0u, 0x00000017u, 0x1042d14cu, 0x00000000u,
                    0x00000000u, 0x0000001eu);
    const u32 res2 = finishHkTypeInfo(0x103f7130u);
    writeGuestU32(0x105cf174u, 0x1042cdc0u);
    writeGuestU32(0x105cf17cu, 0x04272ea0u);
    writeGuestU32(0x105cf188u, 0x000000a0u);
    writeGuestU32(0x105cf178u, 0x1042cdd0u);
    writeGuestU32(0x105cf180u, 0x04272ed4u);
    writeGuestU32(0x105cf184u, res2);
}

[[maybe_unused]] void initHkType_04272fe8() {
    writeGuestU8(0x105cf1d8u, static_cast<u8>(0x00u));
    writeGuestU8(0x105cf1d9u, static_cast<u8>(0xfeu));
    registerHkClass(0x105cf190u, 0x1042d1c4u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x1042d244u, 0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cf1c8u, 0x00000000u);
    writeGuestU32(0x105cf1c0u, 0x1042d1c4u);
    writeGuestU32(0x105cf1c4u, 0x1042d1d8u);
    writeGuestU32(0x105cf1d4u, 0x00000001u);
    writeGuestU32(0x105cf1ccu, 0x04272fe4u);
    writeGuestU32(0x105cf1d0u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04273288() {
    writeGuestU8(0x105cf26cu, static_cast<u8>(0x00u));
    writeGuestU8(0x105cf26du, static_cast<u8>(0xfeu));
    registerHkClass(0x105cf224u, 0x1042d3dcu, 0x105ceeb0u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042d41cu, 0x00000002u, 0x1042d44cu, 0x00000000u,
                    0x00000000u, 0x00000003u);
    const u32 res0 = finishHkTypeInfo(0x10434d64u);
    writeGuestU32(0x105cf25cu, 0x042731bcu);
    writeGuestU32(0x105cf258u, 0x1042d3fcu);
    writeGuestU32(0x105cf268u, 0x00000050u);
    writeGuestU32(0x105cf254u, 0x1042d3dcu);
    writeGuestU32(0x105cf264u, res0);
    writeGuestU32(0x105cf260u, 0x04273274u);
}

[[maybe_unused]] void initHkType_04273438() {
    writeGuestU8(0x105cf2b8u, static_cast<u8>(0x00u));
    writeGuestU8(0x105cf2b9u, static_cast<u8>(0xfeu));
    registerHkClass(0x105cf270u, 0x1042d484u, 0x105ceee4u, 0x00000120u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042d4f8u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    const u32 res0 = finishHkTypeInfo(0x10434de4u);
    writeGuestU32(0x105cf2a8u, 0x0427336cu);
    writeGuestU32(0x105cf2a4u, 0x1042d4a0u);
    writeGuestU32(0x105cf2b4u, 0x00000120u);
    writeGuestU32(0x105cf2a0u, 0x1042d484u);
    writeGuestU32(0x105cf2b0u, res0);
    writeGuestU32(0x105cf2acu, 0x04273424u);
}

[[maybe_unused]] void initHkType_042737dc() {
    writeGuestU8(0x105cf394u, static_cast<u8>(0x00u));
    writeGuestU8(0x105cf395u, static_cast<u8>(0xfeu));
    registerHkClass(0x105cf34cu, 0x1042d910u, 0x105ba880u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042d99cu, 0x00000004u, 0x1042d95cu, 0x00000000u,
                    0x00000000u, 0x00000004u);
    const u32 res0 = finishHkTypeInfo(0x103faca4u);
    writeGuestU32(0x105cf384u, 0x04273794u);
    writeGuestU32(0x105cf380u, 0x1042d930u);
    writeGuestU32(0x105cf390u, 0x00000018u);
    writeGuestU32(0x105cf37cu, 0x1042d910u);
    writeGuestU32(0x105cf38cu, res0);
    writeGuestU32(0x105cf388u, 0x042737c8u);
}

[[maybe_unused]] void initHkType_04273904() {
    writeGuestU8(0x105cf3e0u, static_cast<u8>(0x00u));
    writeGuestU8(0x105cf3e1u, static_cast<u8>(0xfeu));
    registerHkClass(0x105cf398u, 0x1042d9fcu, 0x105d001cu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042da3cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x103faddcu);
    writeGuestU32(0x105cf3d0u, 0x042738bcu);
    writeGuestU32(0x105cf3ccu, 0x1042da1cu);
    writeGuestU32(0x105cf3dcu, 0x00000010u);
    writeGuestU32(0x105cf3c8u, 0x1042d9fcu);
    writeGuestU32(0x105cf3d8u, res0);
    writeGuestU32(0x105cf3d4u, 0x042738f0u);
}

[[maybe_unused]] void initHkType_04273a28() {
    writeGuestU8(0x105cf474u, static_cast<u8>(0x00u));
    writeGuestU8(0x105cf475u, static_cast<u8>(0xfeu));
    registerHkClass(0x105cf3e4u, 0x1042da84u, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042dc84u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cf424u, 0x00000000u);
    writeGuestU32(0x105cf428u, 0x00000040u);
    writeGuestU32(0x105cf420u, 0x042739dcu);
    writeGuestU32(0x105cf41cu, 0x00000000u);
    writeGuestU32(0x105cf414u, 0x1042da84u);
    const u32 rd0 = readGuestU32(0x10481bc8u);
    writeGuestU32(0x10481e7cu, rd0);
    writeGuestU32(0x10481edcu, rd0);
    writeGuestU32(0x105cf418u, 0x1042dab8u);
    registerHkClass(0x105cf42cu, 0x1042daecu, 0x105d0974u, 0x000000f0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10481dfcu, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10434e84u);
    writeGuestU32(0x105cf45cu, 0x1042daecu);
    writeGuestU32(0x105cf460u, 0x1042db08u);
    writeGuestU32(0x105cf470u, 0x000000f0u);
    writeGuestU32(0x105cf468u, 0x04273a14u);
    writeGuestU32(0x105cf46cu, res1);
    writeGuestU32(0x105cf464u, 0x042739e0u);
}

[[maybe_unused]] void initHkType_04273bf4() {
    writeGuestU8(0x105cf598u, static_cast<u8>(0x00u));
    writeGuestU8(0x105cf599u, static_cast<u8>(0xfeu));
    registerHkClass(0x105cf478u, 0x1042dd2cu, 0x00000000u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042de48u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 rd0 = readGuestU32(0x1047fb1cu);
    writeGuestU32(0x105cf4a8u, 0x1042dd2cu);
    writeGuestU32(0x10481fccu, rd0);
    writeGuestU32(0x105cf4b8u, 0x00000000u);
    writeGuestU32(0x105cf4b0u, 0x00000000u);
    writeGuestU32(0x105cf4bcu, 0x00000002u);
    writeGuestU32(0x105cf4b4u, 0x04273ba0u);
    writeGuestU32(0x105cf4acu, 0x1042dd4cu);
    registerHkClass(0x105cf4c0u, 0x1042dd70u, 0x00000000u, 0x00000090u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10481f1cu, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105cf500u, 0x00000000u);
    writeGuestU32(0x105cf4f8u, 0x00000000u);
    writeGuestU32(0x105cf4fcu, 0x04273ba4u);
    writeGuestU32(0x105cf4f0u, 0x1042dd70u);
    writeGuestU32(0x105cf504u, 0x00000090u);
    writeGuestU32(0x105cf4f4u, 0x1042dd84u);
    registerHkClass(0x105cf508u, 0x1042dd98u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042e058u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cf548u, 0x00000000u);
    writeGuestU32(0x105cf544u, 0x04273ba8u);
    writeGuestU32(0x105cf540u, 0x00000000u);
    writeGuestU32(0x105cf54cu, 0x0000000cu);
    writeGuestU32(0x105cf53cu, 0x1042ddb4u);
    writeGuestU32(0x105cf538u, 0x1042dd98u);
    registerHkClass(0x105cf550u, 0x1042ddd4u, 0x105bacb4u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x1042dea8u, 0x00000001u, 0x1042dfc8u, 0x00000006u, 0x1042de70u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x1042de60u);
    writeGuestU32(0x105cf580u, 0x1042ddd4u);
    writeGuestU32(0x105cf58cu, 0x04273be0u);
    writeGuestU32(0x105cf584u, 0x1042dde4u);
    writeGuestU32(0x105cf594u, 0x00000030u);
    writeGuestU32(0x105cf588u, 0x04273bacu);
    writeGuestU32(0x105cf590u, res1);
}

[[maybe_unused]] void initHkType_04274050() {
    writeGuestU8(0x105cf6bcu, static_cast<u8>(0x00u));
    writeGuestU8(0x105cf6bdu, static_cast<u8>(0xfeu));
    registerHkClass(0x105cf62cu, 0x1042e204u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042e298u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cf66cu, 0x00000000u);
    writeGuestU32(0x105cf670u, 0x00000020u);
    writeGuestU32(0x105cf668u, 0x04274004u);
    writeGuestU32(0x105cf664u, 0x00000000u);
    writeGuestU32(0x105cf65cu, 0x1042e204u);
    const u32 rd0 = readGuestU32(0x10481bc8u);
    writeGuestU32(0x105cf660u, 0x1042e230u);
    writeGuestU32(0x104820a8u, rd0);
    writeGuestU32(0x104820c0u, rd0);
    registerHkClass(0x105cf674u, 0x1042e260u, 0x105d0974u, 0x00000080u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10482028u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10435088u);
    writeGuestU32(0x105cf6a4u, 0x1042e260u);
    writeGuestU32(0x105cf6a8u, 0x1042e27cu);
    writeGuestU32(0x105cf6b8u, 0x00000080u);
    writeGuestU32(0x105cf6b0u, 0x0427403cu);
    writeGuestU32(0x105cf6b4u, res1);
    writeGuestU32(0x105cf6acu, 0x04274008u);
}

[[maybe_unused]] void initHkType_04274274() {
    writeGuestU8(0x105cf7e0u, static_cast<u8>(0x00u));
    writeGuestU8(0x105cf7e1u, static_cast<u8>(0xfeu));
    registerHkClass(0x105cf6c0u, 0x1042e360u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042e4d8u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cf700u, 0x00000000u);
    writeGuestU32(0x105cf6f0u, 0x1042e360u);
    writeGuestU32(0x105cf6f4u, 0x1042e37cu);
    writeGuestU32(0x105cf6fcu, 0x042741c8u);
    writeGuestU32(0x105cf6f8u, 0x00000000u);
    writeGuestU32(0x105cf704u, 0x00000020u);
    registerHkClass(0x105cf708u, 0x1042e39cu, 0x00000000u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042e738u, 0x00000006u, 0x1042e518u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cf740u, 0x00000000u);
    writeGuestU32(0x105cf748u, 0x00000000u);
    const u32 rd0 = readGuestU32(0x104820d0u);
    writeGuestU32(0x105cf738u, 0x1042e39cu);
    writeGuestU32(0x105cf744u, 0x042741ccu);
    writeGuestU32(0x105cf73cu, 0x1042e3b8u);
    writeGuestU32(0x1048210cu, rd0);
    writeGuestU32(0x105cf74cu, 0x00000018u);
    registerHkClass(0x105cf750u, 0x1042e3d8u, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104820d4u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cf788u, 0x00000000u);
    writeGuestU32(0x105cf784u, 0x1042e3f0u);
    writeGuestU32(0x105cf780u, 0x1042e3d8u);
    writeGuestU32(0x105cf790u, 0x00000000u);
    writeGuestU32(0x105cf78cu, 0x042741d0u);
    writeGuestU32(0x105cf794u, 0x00000040u);
    registerHkClass(0x105cf798u, 0x1042e408u, 0x105bacb4u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x1042e4b0u, 0x00000002u, 0x1042e6d8u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x1042e508u);
    writeGuestU32(0x105cf7dcu, 0x00000040u);
    writeGuestU32(0x105cf7ccu, 0x1042e418u);
    writeGuestU32(0x105cf7d8u, res1);
    writeGuestU32(0x105cf7d4u, 0x04274260u);
    writeGuestU32(0x105cf7d0u, 0x042741d4u);
    writeGuestU32(0x105cf7c8u, 0x1042e408u);
}

[[maybe_unused]] void initHkType_042745d4() {
    registerHkClass(0x105cf7e4u, 0x1042e7c8u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042e86cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd0 = readGuestU32(0x10482134u);
    writeGuestU32(0x105cf814u, 0x1042e7c8u);
    writeGuestU32(0x105cf820u, 0x042745ccu);
    writeGuestU32(0x10482188u, rd0);
    writeGuestU32(0x105cf824u, 0x00000000u);
    writeGuestU32(0x105cf81cu, 0x042745c8u);
    writeGuestU32(0x105cf818u, 0x1042e7ecu);
    writeGuestU32(0x105cf828u, 0x00000004u);
    registerHkClass(0x105cf82cu, 0x1042e814u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10482138u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cf864u, 0x00000000u);
    writeGuestU32(0x105cf870u, 0x00000020u);
    writeGuestU32(0x105cf860u, 0x1042e82cu);
    writeGuestU32(0x105cf85cu, 0x1042e814u);
    writeGuestU32(0x105cf868u, 0x042745d0u);
    writeGuestU32(0x105cf86cu, 0x00000000u);
}

[[maybe_unused]] void initHkType_04274cac() {
    const u32 rd0 = readGuestU32(0x1048219cu);
    const u32 rd1 = readGuestU32(0x10482198u);
    writeGuestU32(0x104822e0u, rd0);
    writeGuestU8(0x105cfafdu, static_cast<u8>(0xfeu));
    writeGuestU8(0x105cfafcu, static_cast<u8>(0x00u));
    writeGuestU32(0x104822f8u, rd1);
    registerHkClass(0x105cf994u, 0x1042ec40u, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x1042ee50u, 0x00000001u, 0x104821a0u, 0x00000010u, 0x1042f400u, 0x00000000u,
                    0x00000000u, 0x00000004u);
    writeGuestU32(0x105cf9d4u, 0x00000000u);
    writeGuestU32(0x105cf9c4u, 0x1042ec40u);
    writeGuestU32(0x105cf9c8u, 0x1042ec60u);
    writeGuestU32(0x105cf9ccu, 0x04274ac8u);
    writeGuestU32(0x105cf9d8u, 0x00000050u);
    writeGuestU32(0x105cf9d0u, 0x04274afcu);
    registerHkClass(0x105cf9dcu, 0x1042ec80u, 0x105cf994u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042edd8u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cfa14u, 0x04274b00u);
    writeGuestU32(0x105cfa1cu, 0x00000000u);
    writeGuestU32(0x105cfa20u, 0x00000070u);
    writeGuestU32(0x105cfa18u, 0x04274b34u);
    writeGuestU32(0x105cfa10u, 0x1042eca4u);
    writeGuestU32(0x105cfa0cu, 0x1042ec80u);
    registerHkClass(0x105cfa24u, 0x1042ecccu, 0x105cf994u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042ee08u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cfa54u, 0x1042ecccu);
    writeGuestU32(0x105cfa5cu, 0x04274b38u);
    writeGuestU32(0x105cfa64u, 0x00000000u);
    writeGuestU32(0x105cfa60u, 0x04274b6cu);
    writeGuestU32(0x105cfa68u, 0x00000060u);
    writeGuestU32(0x105cfa58u, 0x1042ecf0u);
    registerHkClass(0x105cfa6cu, 0x1042ed18u, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042f340u, 0x00000008u, 0x1042ee20u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cfaa4u, 0x04274b70u);
    writeGuestU32(0x105cfaa8u, 0x04274ba4u);
    writeGuestU32(0x105cfa9cu, 0x1042ed18u);
    writeGuestU32(0x105cfaa0u, 0x1042ed40u);
    writeGuestU32(0x105cfab0u, 0x00000050u);
    writeGuestU32(0x105cfaacu, 0x00000000u);
    registerHkClass(0x105cfab4u, 0x1042ed68u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x1042eda0u, 0x00000002u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000001u, 0x00000000u);
    writeGuestU32(0x105cfaf4u, 0x00000000u);
    writeGuestU32(0x105cfaf0u, 0x04274ca8u);
    writeGuestU32(0x105cfae4u, 0x1042ed68u);
    writeGuestU32(0x105cfae8u, 0x1042ed7cu);
    writeGuestU32(0x105cfaf8u, 0x00000001u);
    writeGuestU32(0x105cfaecu, 0x00000000u);
}

[[maybe_unused]] void initHkType_042751c0() {
    const u32 rd0 = readGuestU32(0x10482320u);
    writeGuestU32(0x104823ecu, rd0);
    registerHkClass(0x105cfb90u, 0x1042f708u, 0x00000000u, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x1042f7d8u, 0x00000001u, 0x10482324u, 0x00000009u, 0x1042f85cu, 0x00000000u,
                    0x00000000u, 0x00000008u);
    writeGuestU32(0x105cfbc0u, 0x1042f708u);
    writeGuestU32(0x105cfbc4u, 0x1042f720u);
    writeGuestU32(0x105cfbd0u, 0x00000000u);
    writeGuestU32(0x105cfbc8u, 0x042751a4u);
    writeGuestU32(0x105cfbd4u, 0x00000024u);
    writeGuestU32(0x105cfbccu, 0x042751bcu);
}

[[maybe_unused]] void initHkType_0427539c() {
    writeGuestU8(0x105cfcb0u, static_cast<u8>(0x00u));
    writeGuestU8(0x105cfcb1u, static_cast<u8>(0xfeu));
    registerHkClass(0x105cfbd8u, 0x1042f8a4u, 0x00000000u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042fb5cu, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cfc10u, 0x04275298u);
    writeGuestU32(0x105cfc14u, 0x042752b0u);
    writeGuestU32(0x105cfc0cu, 0x1042f8d4u);
    writeGuestU32(0x105cfc1cu, 0x00000014u);
    writeGuestU32(0x105cfc08u, 0x1042f8a4u);
    writeGuestU32(0x105cfc18u, 0x00000000u);
    registerHkClass(0x105cfc20u, 0x1042f904u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042fa34u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cfc60u, 0x00000000u);
    writeGuestU32(0x105cfc5cu, 0x04275350u);
    const u32 rd0 = readGuestU32(0x104823fcu);
    writeGuestU32(0x105cfc50u, 0x1042f904u);
    writeGuestU32(0x105cfc64u, 0x00000004u);
    writeGuestU32(0x10482438u, rd0);
    writeGuestU32(0x105cfc58u, 0x00000000u);
    writeGuestU32(0x105cfc54u, 0x1042f930u);
    registerHkClass(0x105cfc68u, 0x1042f960u, 0x105bacb4u, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x1042fa0cu, 0x00000002u, 0x10482400u, 0x00000003u, 0x1042fa4cu, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x103fafa4u);
    writeGuestU32(0x105cfc98u, 0x1042f960u);
    writeGuestU32(0x105cfc9cu, 0x1042f984u);
    writeGuestU32(0x105cfcacu, 0x00000024u);
    writeGuestU32(0x105cfca4u, 0x04275388u);
    writeGuestU32(0x105cfca8u, res1);
    writeGuestU32(0x105cfca0u, 0x04275354u);
}

[[maybe_unused]] void initHkType_042758e0() {
    writeGuestU8(0x105cfeacu, static_cast<u8>(0x00u));
    writeGuestU8(0x105cfeadu, static_cast<u8>(0xfeu));
    registerHkClass(0x105cfd44u, 0x1042fe44u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042ffc4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105cfd7cu, 0x04275768u);
    writeGuestU32(0x105cfd80u, 0x042757bcu);
    writeGuestU32(0x105cfd78u, 0x1042fe68u);
    writeGuestU32(0x105cfd88u, 0x00000010u);
    writeGuestU32(0x105cfd74u, 0x1042fe44u);
    writeGuestU32(0x105cfd84u, 0x00000000u);
    registerHkClass(0x105cfd8cu, 0x1042fe90u, 0x00000000u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10430250u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 rd0 = readGuestU32(0x10482448u);
    writeGuestU32(0x105cfdbcu, 0x1042fe90u);
    writeGuestU32(0x10482574u, rd0);
    writeGuestU32(0x105cfdc8u, 0x04275818u);
    writeGuestU32(0x105cfdd0u, 0x00000018u);
    writeGuestU32(0x105cfdccu, 0x00000000u);
    writeGuestU32(0x105cfdc0u, 0x1042feacu);
    writeGuestU32(0x105cfdc4u, 0x042757c4u);
    registerHkClass(0x105cfdd4u, 0x1042feccu, 0x105bacb4u, 0x000000a0u, 0x00000000u, 0x00000000u,
                    0x1042ff9cu, 0x00000002u, 0x1048244cu, 0x0000000fu, 0x104302b0u, 0x00000000u,
                    0x00000000u, 0x00000011u);
    const u32 res1 = finishHkTypeInfo(0x103f7d7cu);
    writeGuestU32(0x105cfe14u, res1);
    writeGuestU32(0x105cfe04u, 0x1042feccu);
    writeGuestU32(0x105cfe18u, 0x000000a0u);
    writeGuestU32(0x105cfe0cu, 0x04275890u);
    writeGuestU32(0x105cfe08u, 0x1042fee0u);
    writeGuestU32(0x105cfe10u, 0x042758c4u);
    registerHkClass(0x105cfe1cu, 0x1042fef4u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042ffdcu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cfe5cu, 0x00000000u);
    writeGuestU32(0x105cfe4cu, 0x1042fef4u);
    writeGuestU32(0x105cfe50u, 0x1042ff0cu);
    writeGuestU32(0x105cfe54u, 0x00000000u);
    writeGuestU32(0x105cfe58u, 0x042758d8u);
    writeGuestU32(0x105cfe60u, 0x0000000cu);
    registerHkClass(0x105cfe64u, 0x1042ff24u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043000cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cfe9cu, 0x00000000u);
    writeGuestU32(0x105cfe94u, 0x1042ff24u);
    writeGuestU32(0x105cfe98u, 0x1042ff3cu);
    writeGuestU32(0x105cfea8u, 0x00000008u);
    writeGuestU32(0x105cfea0u, 0x042758dcu);
    writeGuestU32(0x105cfea4u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04275c60() {
    writeGuestU8(0x105cfef8u, static_cast<u8>(0x00u));
    writeGuestU8(0x105cfef9u, static_cast<u8>(0xfeu));
    registerHkClass(0x105cfeb0u, 0x104302f8u, 0x105bacb4u, 0x00000160u, 0x00000000u, 0x00000000u,
                    0x10430354u, 0x00000002u, 0x10430534u, 0x0000001au, 0x104307a4u, 0x00000000u,
                    0x00000000u, 0x00000007u);
    const u32 res0 = finishHkTypeInfo(0x103f7f44u);
    writeGuestU32(0x105cfee8u, 0x04275c18u);
    writeGuestU32(0x105cfee4u, 0x1043030cu);
    writeGuestU32(0x105cfef4u, 0x00000160u);
    writeGuestU32(0x105cfee0u, 0x104302f8u);
    writeGuestU32(0x105cfef0u, res0);
    writeGuestU32(0x105cfeecu, 0x04275c4cu);
}

[[maybe_unused]] void initHkType_04275d98() {
    const u32 rd0 = readGuestU32(0x104825b4u);
    const u32 rd1 = readGuestU32(0x104825b8u);
    writeGuestU32(0x10482624u, rd0);
    writeGuestU32(0x1048263cu, rd1);
    registerHkClass(0x105cfefcu, 0x10430810u, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x10430890u, 0x00000002u, 0x104825bcu, 0x00000010u, 0x10430ac0u, 0x00000000u,
                    0x00000000u, 0x0000000cu);
    writeGuestU32(0x105cff2cu, 0x10430810u);
    writeGuestU32(0x105cff30u, 0x10430830u);
    writeGuestU32(0x105cff3cu, 0x00000000u);
    writeGuestU32(0x105cff34u, 0x04275d48u);
    writeGuestU32(0x105cff40u, 0x00000050u);
    writeGuestU32(0x105cff38u, 0x04275d94u);
}

[[maybe_unused]] void initHkType_042760bc() {
    registerHkClass(0x105cff8cu, 0x10430ba8u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10430c3cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cffbcu, 0x10430ba8u);
    writeGuestU32(0x105cffccu, 0x00000000u);
    writeGuestU32(0x105cffc0u, 0x10430bccu);
    writeGuestU32(0x105cffd0u, 0x00000008u);
    writeGuestU32(0x105cffc4u, 0x00000000u);
    writeGuestU32(0x105cffc8u, 0x04276070u);
    registerHkClass(0x105cffd4u, 0x10430bf4u, 0x105bacb4u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10430d4cu, 0x0000000au, 0x10430c7cu, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x10430c6cu);
    writeGuestU32(0x105d000cu, 0x04276074u);
    writeGuestU32(0x105d0008u, 0x10430c0cu);
    writeGuestU32(0x105d0018u, 0x00000060u);
    writeGuestU32(0x105d0004u, 0x10430bf4u);
    writeGuestU32(0x105d0014u, res0);
    writeGuestU32(0x105d0010u, 0x042760a8u);
}

[[maybe_unused]] void initHkType_0427629c() {
    const u32 rd0 = readGuestU32(0x1048273cu);
    writeGuestU32(0x10482790u, rd0);
    registerHkClass(0x105d004cu, 0x10430e54u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x10430ef0u, 0x00000001u, 0x10482740u, 0x00000007u, 0x10430eb8u, 0x00000000u,
                    0x00000000u, 0x00000006u);
    writeGuestU32(0x105d007cu, 0x10430e54u);
    writeGuestU32(0x105d0080u, 0x10430e78u);
    writeGuestU32(0x105d008cu, 0x00000000u);
    writeGuestU32(0x105d0084u, 0x04276280u);
    writeGuestU32(0x105d0090u, 0x00000030u);
    writeGuestU32(0x105d0088u, 0x04276298u);
}

[[maybe_unused]] void initHkType_042768c4() {
    writeGuestU8(0x105d028cu, static_cast<u8>(0x00u));
    writeGuestU8(0x105d028du, static_cast<u8>(0xfeu));
    registerHkClass(0x105d01b4u, 0x10431420u, 0x105bacb4u, 0x00000060u, 0x00000000u, 0x00000001u,
                    0x10431594u, 0x00000001u, 0x104316f8u, 0x00000008u, 0x1043155cu, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x103fb5f8u);
    writeGuestU32(0x105d01f4u, res0);
    writeGuestU32(0x105d01e8u, 0x10431434u);
    writeGuestU32(0x105d01f8u, 0x00000060u);
    writeGuestU32(0x105d01f0u, 0x04276710u);
    writeGuestU32(0x105d01e4u, 0x10431420u);
    writeGuestU32(0x105d01ecu, 0x042766dcu);
    registerHkClass(0x105d01fcu, 0x10431448u, 0x105bacb4u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043151cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x1043154cu);
    writeGuestU32(0x105d022cu, 0x10431448u);
    writeGuestU32(0x105d0240u, 0x00000050u);
    writeGuestU32(0x105d0234u, 0x04276724u);
    writeGuestU32(0x105d023cu, res1);
    writeGuestU32(0x105d0238u, 0x042767b0u);
    writeGuestU32(0x105d0230u, 0x10431470u);
    registerHkClass(0x105d0244u, 0x1043149cu, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104317b8u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d0274u, 0x1043149cu);
    writeGuestU32(0x105d0288u, 0x00000030u);
    writeGuestU32(0x105d027cu, 0x042767c4u);
    writeGuestU32(0x105d0280u, 0x042768bcu);
    writeGuestU32(0x105d0284u, 0x00000000u);
    writeGuestU32(0x105d0278u, 0x104314b8u);
}

[[maybe_unused]] void initHkType_04276c6c() {
    const u32 rd0 = readGuestU32(0x10481bc8u);
    const u32 rd1 = readGuestU32(0x1048281cu);
    writeGuestU8(0x105d02d8u, static_cast<u8>(0x00u));
    writeGuestU32(0x104829a8u, rd0);
    writeGuestU8(0x105d02d9u, static_cast<u8>(0xfeu));
    writeGuestU32(0x10482948u, rd1);
    registerHkClass(0x105d0290u, 0x10431830u, 0x105d0974u, 0x00000064u, 0x00000000u, 0x00000000u,
                    0x104318b8u, 0x00000001u, 0x10482820u, 0x00000011u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res2 = finishHkTypeInfo(0x104352d8u);
    writeGuestU32(0x105d02c8u, 0x04276c24u);
    writeGuestU32(0x105d02c4u, 0x1043184cu);
    writeGuestU32(0x105d02d4u, 0x00000064u);
    writeGuestU32(0x105d02c0u, 0x10431830u);
    writeGuestU32(0x105d02d0u, res2);
    writeGuestU32(0x105d02ccu, 0x04276c58u);
}

[[maybe_unused]] void initHkType_04276fcc() {
    const u32 rd0 = readGuestU32(0x104829b8u);
    writeGuestU8(0x105d03b4u, static_cast<u8>(0x00u));
    writeGuestU8(0x105d03b5u, static_cast<u8>(0xfeu));
    writeGuestU32(0x10482a58u, rd0);
    registerHkClass(0x105d0324u, 0x10431ca8u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104829f0u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    writeGuestU32(0x105d035cu, 0x00000000u);
    writeGuestU32(0x105d0360u, 0x04276f18u);
    const u32 rd1 = readGuestU32(0x104829bcu);
    writeGuestU32(0x105d0368u, 0x00000030u);
    writeGuestU32(0x105d0358u, 0x10431cbcu);
    writeGuestU32(0x105d0354u, 0x10431ca8u);
    writeGuestU32(0x105d0364u, 0x00000000u);
    writeGuestU32(0x104829e0u, rd1);
    registerHkClass(0x105d036cu, 0x10431cd4u, 0x105bacb4u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x10431d74u, 0x00000002u, 0x104829c0u, 0x00000002u, 0x10431cf4u, 0x00000000u,
                    0x00000000u, 0x0000000au);
    const u32 res2 = finishHkTypeInfo(0x10431d9cu);
    writeGuestU32(0x105d03a4u, 0x04276f1cu);
    writeGuestU32(0x105d03a0u, 0x10431ce0u);
    writeGuestU32(0x105d03b0u, 0x00000018u);
    writeGuestU32(0x105d039cu, 0x10431cd4u);
    writeGuestU32(0x105d03acu, res2);
    writeGuestU32(0x105d03a8u, 0x04276fb8u);
}

[[maybe_unused]] void initHkType_0427744c() {
    writeGuestU8(0x105d04d8u, static_cast<u8>(0x00u));
    writeGuestU8(0x105d04d9u, static_cast<u8>(0xfeu));
    registerHkClass(0x105d03b8u, 0x10431ec4u, 0x105bacb4u, 0x000000b0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104321f8u, 0x00000009u, 0x10432020u, 0x00000000u,
                    0x00000000u, 0x0000000au);
    const u32 res0 = finishHkTypeInfo(0x10432000u);
    writeGuestU32(0x105d03f0u, 0x04277244u);
    writeGuestU32(0x105d03e8u, 0x10431ec4u);
    writeGuestU32(0x105d03fcu, 0x000000b0u);
    writeGuestU32(0x105d03ecu, 0x10431ee8u);
    writeGuestU32(0x105d03f4u, 0x04277278u);
    writeGuestU32(0x105d03f8u, res0);
    registerHkClass(0x105d0400u, 0x10431f0cu, 0x105bacb4u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104322d0u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10432010u);
    writeGuestU32(0x105d0444u, 0x00000030u);
    writeGuestU32(0x105d043cu, 0x042772c0u);
    writeGuestU32(0x105d0430u, 0x10431f0cu);
    writeGuestU32(0x105d0434u, 0x10431f30u);
    writeGuestU32(0x105d0438u, 0x0427728cu);
    writeGuestU32(0x105d0440u, res1);
    registerHkClass(0x105d0448u, 0x10431f58u, 0x00000000u, 0x0000006cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10432318u, 0x00000009u, 0x10432048u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105d0478u, 0x10431f58u);
    writeGuestU32(0x105d0488u, 0x00000000u);
    writeGuestU32(0x105d048cu, 0x0000006cu);
    writeGuestU32(0x105d0480u, 0x042772d4u);
    writeGuestU32(0x105d0484u, 0x04277308u);
    writeGuestU32(0x105d047cu, 0x10431f80u);
    registerHkClass(0x105d0490u, 0x10431facu, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x10432070u, 0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d04c8u, 0x00000000u);
    writeGuestU32(0x105d04d4u, 0x00000001u);
    writeGuestU32(0x105d04c4u, 0x10431fc0u);
    writeGuestU32(0x105d04c0u, 0x10431facu);
    writeGuestU32(0x105d04ccu, 0x04277448u);
    writeGuestU32(0x105d04d0u, 0x00000000u);
}

[[maybe_unused]] void initHkType_042779dc() {
    const u32 rd0 = readGuestU32(0x10482b30u);
    writeGuestU32(0x10482b84u, rd0);
    registerHkClass(0x105d059cu, 0x104326c8u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x1043274cu, 0x00000001u, 0x10482b34u, 0x00000004u, 0x10432760u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d05ccu, 0x104326c8u);
    writeGuestU32(0x105d05d0u, 0x104326e8u);
    writeGuestU32(0x105d05dcu, 0x00000000u);
    writeGuestU32(0x105d05d4u, 0x042779c0u);
    writeGuestU32(0x105d05e0u, 0x00000020u);
    writeGuestU32(0x105d05d8u, 0x042779d8u);
}

[[maybe_unused]] void initHkType_04277b88() {
    registerHkClass(0x105d062cu, 0x10432878u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x104329b8u, 0x00000002u, 0x104329e0u, 0x00000002u, 0x10432938u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d065cu, 0x10432878u);
    writeGuestU32(0x105d066cu, 0x00000000u);
    writeGuestU32(0x105d0670u, 0x00000008u);
    writeGuestU32(0x105d0668u, 0x04277b7cu);
    writeGuestU32(0x105d0660u, 0x10432898u);
    writeGuestU32(0x105d0664u, 0x04277b78u);
    registerHkClass(0x105d0674u, 0x104328bcu, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10432a10u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d06acu, 0x00000000u);
    writeGuestU32(0x105d06b0u, 0x04277b80u);
    writeGuestU32(0x105d06b8u, 0x00000008u);
    writeGuestU32(0x105d06a4u, 0x104328bcu);
    writeGuestU32(0x105d06b4u, 0x00000000u);
    writeGuestU32(0x105d06a8u, 0x104328e0u);
    registerHkClass(0x105d06bcu, 0x10432908u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x10432a90u, 0x00000003u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d06f4u, 0x00000000u);
    writeGuestU32(0x105d0700u, 0x00000001u);
    writeGuestU32(0x105d06f0u, 0x10432920u);
    writeGuestU32(0x105d06ecu, 0x10432908u);
    writeGuestU32(0x105d06f8u, 0x04277b84u);
    writeGuestU32(0x105d06fcu, 0x00000000u);
}

[[maybe_unused]] void initHkType_04277f80() {
    registerHkClass(0x105d0704u, 0x10432cf4u, 0x105d0794u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10432e74u);
    writeGuestU32(0x105d0734u, 0x10432cf4u);
    writeGuestU32(0x105d0738u, 0x10432d14u);
    writeGuestU32(0x105d0748u, 0x00000050u);
    writeGuestU32(0x105d0740u, 0x04277e18u);
    writeGuestU32(0x105d0744u, res0);
    writeGuestU32(0x105d073cu, 0x04277d60u);
    registerHkClass(0x105d074cu, 0x10432d34u, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10432fd8u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd1 = readGuestU32(0x10482b94u);
    writeGuestU32(0x105d078cu, 0x00000000u);
    writeGuestU32(0x105d0788u, 0x04277e30u);
    writeGuestU32(0x105d0784u, 0x04277e2cu);
    writeGuestU32(0x105d077cu, 0x10432d34u);
    writeGuestU32(0x105d0790u, 0x00000040u);
    writeGuestU32(0x105d0780u, 0x10432d58u);
    writeGuestU32(0x10482ba0u, rd1);
    registerHkClass(0x105d0794u, 0x10432d7cu, 0x105bacb4u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x10432eb4u, 0x00000001u, 0x10482b98u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res2 = finishHkTypeInfo(0x10432e94u);
    writeGuestU32(0x105d07ccu, 0x04277e34u);
    writeGuestU32(0x105d07d0u, 0x04277ea0u);
    writeGuestU32(0x105d07c8u, 0x10432d94u);
    writeGuestU32(0x105d07d8u, 0x00000050u);
    writeGuestU32(0x105d07c4u, 0x10432d7cu);
    writeGuestU32(0x105d07d4u, res2);
    registerHkClass(0x105d07dcu, 0x10432dacu, 0x105d0794u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res3 = finishHkTypeInfo(0x10432ea4u);
    writeGuestU32(0x105d081cu, res3);
    writeGuestU32(0x105d0810u, 0x10432dc8u);
    writeGuestU32(0x105d080cu, 0x10432dacu);
    writeGuestU32(0x105d0814u, 0x04277eb4u);
    writeGuestU32(0x105d0820u, 0x00000050u);
    writeGuestU32(0x105d0818u, 0x04277f6cu);
}

[[maybe_unused]] void initHkType_04278764() {
    writeGuestU8(0x105d09a4u, static_cast<u8>(0x00u));
    writeGuestU8(0x105d09a5u, static_cast<u8>(0xfeu));
    registerHkClass(0x105d092cu, 0x104335b0u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10433630u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd0 = readGuestU32(0x10481df8u);
    writeGuestU32(0x10482c94u, rd0);
    writeGuestU32(0x105d096cu, 0x00000000u);
    writeGuestU32(0x105d095cu, 0x104335b0u);
    writeGuestU32(0x105d0970u, 0x00000020u);
    writeGuestU32(0x105d0968u, 0x04278760u);
    writeGuestU32(0x105d0960u, 0x104335e0u);
    writeGuestU32(0x105d0964u, 0x00000000u);
    registerHkClass(0x105d0974u, 0x10433614u, 0x105cf110u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10482c74u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_042789d4() {
    writeGuestU8(0x105d0a38u, static_cast<u8>(0x00u));
    writeGuestU8(0x105d0a39u, static_cast<u8>(0xfeu));
    registerHkClass(0x105d09f0u, 0x1043382cu, 0x105bacb4u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104338a8u, 0x00000004u, 0x10433868u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    const u32 res0 = finishHkTypeInfo(0x103f9ac8u);
    writeGuestU32(0x105d0a28u, 0x0427898cu);
    writeGuestU32(0x105d0a24u, 0x10433844u);
    writeGuestU32(0x105d0a34u, 0x00000020u);
    writeGuestU32(0x105d0a20u, 0x1043382cu);
    writeGuestU32(0x105d0a30u, res0);
    writeGuestU32(0x105d0a2cu, 0x042789c0u);
}

[[maybe_unused]] void initHkType_04278c08() {
    registerHkClass(0x105d0a3cu, 0x10433908u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10433ad8u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10433af0u);
    writeGuestU32(0x105d0a74u, 0x04278ab8u);
    writeGuestU32(0x105d0a7cu, res0);
    writeGuestU32(0x105d0a70u, 0x10433920u);
    writeGuestU32(0x105d0a6cu, 0x10433908u);
    writeGuestU32(0x105d0a78u, 0x04278b44u);
    writeGuestU32(0x105d0a80u, 0x00000014u);
    registerHkClass(0x105d0a84u, 0x10433938u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10433b00u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10433b18u);
    writeGuestU32(0x105d0abcu, 0x04278b58u);
    writeGuestU32(0x105d0ac0u, 0x04278be4u);
    writeGuestU32(0x105d0ab8u, 0x10433950u);
    writeGuestU32(0x105d0ac8u, 0x00000014u);
    writeGuestU32(0x105d0ac4u, res1);
    writeGuestU32(0x105d0ab4u, 0x10433938u);
    registerHkClass(0x105d0accu, 0x10433968u, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10433b68u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd2 = readGuestU32(0x10482d08u);
    const u32 rd3 = readGuestU32(0x10482d04u);
    writeGuestU32(0x10482decu, rd2);
    writeGuestU32(0x10482dd4u, rd3);
    writeGuestU32(0x105d0b0cu, 0x00000000u);
    writeGuestU32(0x105d0afcu, 0x10433968u);
    writeGuestU32(0x105d0b08u, 0x04278bf8u);
    writeGuestU32(0x105d0b00u, 0x10433980u);
    writeGuestU32(0x105d0b04u, 0x00000000u);
    writeGuestU32(0x105d0b10u, 0x00000050u);
    registerHkClass(0x105d0b14u, 0x10433998u, 0x00000000u, 0x000000e0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10482d0cu, 0x0000000bu, 0x10433da8u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 rd4 = readGuestU32(0x10482d04u);
    writeGuestU32(0x105d0b44u, 0x10433998u);
    writeGuestU32(0x105d0b50u, 0x04278bfcu);
    writeGuestU32(0x105d0b48u, 0x104339b8u);
    writeGuestU32(0x10482f24u, rd4);
    writeGuestU32(0x105d0b58u, 0x000000e0u);
    writeGuestU32(0x105d0b54u, 0x00000000u);
    writeGuestU32(0x105d0b4cu, 0x00000000u);
    registerHkClass(0x105d0b5cu, 0x104339dcu, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10482e14u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d0b94u, 0x00000000u);
    writeGuestU32(0x105d0b90u, 0x104339fcu);
    writeGuestU32(0x105d0ba0u, 0x00000050u);
    writeGuestU32(0x105d0b9cu, 0x00000000u);
    writeGuestU32(0x105d0b98u, 0x04278c00u);
    writeGuestU32(0x105d0b8cu, 0x104339dcu);
    registerHkClass(0x105d0ba4u, 0x10433a20u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x10433bb0u, 0x00000003u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0be4u, 0x00000000u);
    writeGuestU32(0x105d0be0u, 0x04278c04u);
    writeGuestU32(0x105d0bd4u, 0x10433a20u);
    writeGuestU32(0x105d0bd8u, 0x10433a34u);
    writeGuestU32(0x105d0be8u, 0x00000001u);
    writeGuestU32(0x105d0bdcu, 0x00000000u);
}

[[maybe_unused]] void initHkType_042791e4() {
    writeGuestU8(0x105d0cc4u, static_cast<u8>(0x00u));
    writeGuestU8(0x105d0cc5u, static_cast<u8>(0xfeu));
    registerHkClass(0x105d0becu, 0x10433df8u, 0x105bacb4u, 0x00000090u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043400cu, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000006u);
    const u32 res0 = finishHkTypeInfo(0x10433ef0u);
    writeGuestU32(0x105d0c1cu, 0x10433df8u);
    writeGuestU32(0x105d0c30u, 0x00000090u);
    writeGuestU32(0x105d0c20u, 0x10433e20u);
    writeGuestU32(0x105d0c24u, 0x04279150u);
    writeGuestU32(0x105d0c2cu, res0);
    writeGuestU32(0x105d0c28u, 0x04279184u);
    registerHkClass(0x105d0c34u, 0x10433e4cu, 0x105bacb4u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104340ccu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10433f00u);
    writeGuestU32(0x105d0c74u, res1);
    writeGuestU32(0x105d0c64u, 0x10433e4cu);
    writeGuestU32(0x105d0c70u, 0x042791ccu);
    writeGuestU32(0x105d0c68u, 0x10433e74u);
    writeGuestU32(0x105d0c6cu, 0x04279198u);
    writeGuestU32(0x105d0c78u, 0x00000030u);
    registerHkClass(0x105d0c7cu, 0x10433ea0u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0cb4u, 0x00000000u);
    writeGuestU32(0x105d0cb0u, 0x10433ebcu);
    writeGuestU32(0x105d0cc0u, 0x00000001u);
    writeGuestU32(0x105d0cacu, 0x10433ea0u);
    writeGuestU32(0x105d0cbcu, 0x00000000u);
    writeGuestU32(0x105d0cb8u, 0x042791e0u);
}

[[maybe_unused]] void initHkType_04279558() {
    writeGuestU8(0x105d0de8u, static_cast<u8>(0x00u));
    writeGuestU8(0x105d0de9u, static_cast<u8>(0xfeu));
    registerHkClass(0x105d0cc8u, 0x10434114u, 0x105bacb4u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104346f8u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1043428cu);
    writeGuestU32(0x105d0cf8u, 0x10434114u);
    writeGuestU32(0x105d0d00u, 0x042793e8u);
    writeGuestU32(0x105d0d0cu, 0x0000001cu);
    writeGuestU32(0x105d0d04u, 0x04279444u);
    writeGuestU32(0x105d0cfcu, 0x10434130u);
    writeGuestU32(0x105d0d08u, res0);
    registerHkClass(0x105d0d10u, 0x1043414cu, 0x105bacb4u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10434770u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x1043429cu);
    writeGuestU32(0x105d0d54u, 0x0000001cu);
    writeGuestU32(0x105d0d48u, 0x04279458u);
    writeGuestU32(0x105d0d40u, 0x1043414cu);
    writeGuestU32(0x105d0d4cu, 0x042794b4u);
    writeGuestU32(0x105d0d50u, res1);
    const u32 rd2 = readGuestU32(0x10482f34u);
    writeGuestU32(0x105d0d44u, 0x1043416cu);
    writeGuestU32(0x10482f58u, rd2);
    registerHkClass(0x105d0d58u, 0x1043418cu, 0x105bacb4u, 0x00000038u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10482f38u, 0x00000006u, 0x10434348u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res3 = finishHkTypeInfo(0x103fa2a0u);
    writeGuestU32(0x105d0d88u, 0x1043418cu);
    writeGuestU32(0x105d0d9cu, 0x00000038u);
    writeGuestU32(0x105d0d90u, 0x042794c8u);
    writeGuestU32(0x105d0d8cu, 0x104341b8u);
    writeGuestU32(0x105d0d98u, res3);
    writeGuestU32(0x105d0d94u, 0x042794fcu);
    registerHkClass(0x105d0da0u, 0x104341e8u, 0x105bacb4u, 0x00000230u, 0x00000000u, 0x00000000u,
                    0x1043430cu, 0x00000003u, 0x104347e8u, 0x0000001cu, 0x10434a88u, 0x00000000u,
                    0x00000000u, 0x00000023u);
    const u32 res4 = finishHkTypeInfo(0x103fa084u);
    writeGuestU32(0x105d0dd8u, 0x04279510u);
    writeGuestU32(0x105d0dd4u, 0x104341f4u);
    writeGuestU32(0x105d0de4u, 0x00000230u);
    writeGuestU32(0x105d0dd0u, 0x104341e8u);
    writeGuestU32(0x105d0de0u, res4);
    writeGuestU32(0x105d0ddcu, 0x04279544u);
}

[[maybe_unused]] void initHkType_0428a8e8() {
    registerHkClass(0x105d0fe0u, 0x1043581cu, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10435b74u, 0x0000000cu, 0x10435c94u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1010u, 0x1043581cu);
    writeGuestU32(0x105d1018u, 0x0428a8dcu);
    writeGuestU32(0x105d1014u, 0x10435844u);
    writeGuestU32(0x105d1024u, 0x00000030u);
    writeGuestU32(0x105d1020u, 0x00000000u);
    writeGuestU32(0x105d101cu, 0x0428a8e0u);
    registerHkClass(0x105d1028u, 0x10435870u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1060u, 0x00000000u);
    writeGuestU32(0x105d1058u, 0x10435870u);
    writeGuestU32(0x105d105cu, 0x1043588cu);
    writeGuestU32(0x105d106cu, 0x00000001u);
    writeGuestU32(0x105d1064u, 0x0428a8e4u);
    writeGuestU32(0x105d1068u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428b914() {
    const u32 rd0 = readGuestU32(0x104831c4u);
    const u32 rd1 = readGuestU32(0x104831c8u);
    writeGuestU32(0x1048321cu, rd0);
    writeGuestU32(0x10483264u, rd1);
    writeGuestU32(0x10483234u, rd0);
    registerHkClass(0x105d1688u, 0x10436f00u, 0x00000000u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x10436fe0u, 0x00000003u, 0x104831ccu, 0x00000009u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d16b8u, 0x10436f00u);
    writeGuestU32(0x105d16c4u, 0x0428b910u);
    writeGuestU32(0x105d16ccu, 0x00000018u);
    writeGuestU32(0x105d16c0u, 0x00000000u);
    writeGuestU32(0x105d16bcu, 0x10436f10u);
    writeGuestU32(0x105d16c8u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428cc2c() {
    registerHkClass(0x105d1940u, 0x104381dcu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10438268u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1970u, 0x104381dcu);
    writeGuestU32(0x105d197cu, 0x0428cc24u);
    writeGuestU32(0x105d1984u, 0x0000000cu);
    writeGuestU32(0x105d1974u, 0x104381f8u);
    writeGuestU32(0x105d1980u, 0x00000000u);
    writeGuestU32(0x105d1978u, 0x00000000u);
    registerHkClass(0x105d1988u, 0x10438218u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10438250u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d19c0u, 0x00000000u);
    writeGuestU32(0x105d19bcu, 0x1043822cu);
    writeGuestU32(0x105d19ccu, 0x00000008u);
    writeGuestU32(0x105d19b8u, 0x10438218u);
    writeGuestU32(0x105d19c8u, 0x00000000u);
    writeGuestU32(0x105d19c4u, 0x0428cc28u);
}

[[maybe_unused]] void initHkType_0428da88() {
    registerHkClass(0x105d1a70u, 0x10438674u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10438804u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1aa0u, 0x10438674u);
    writeGuestU32(0x105d1aa8u, 0x0428d74cu);
    writeGuestU32(0x105d1ab4u, 0x00000008u);
    writeGuestU32(0x105d1ab0u, 0x00000000u);
    writeGuestU32(0x105d1aa4u, 0x10438698u);
    writeGuestU32(0x105d1aacu, 0x0428d780u);
    registerHkClass(0x105d1ab8u, 0x104386c0u, 0x105bacb4u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10438834u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10438864u);
    writeGuestU32(0x105d1af8u, res0);
    writeGuestU32(0x105d1af4u, 0x0428d81cu);
    writeGuestU32(0x105d1afcu, 0x00000018u);
    writeGuestU32(0x105d1af0u, 0x0428d790u);
    writeGuestU32(0x105d1aecu, 0x104386dcu);
    writeGuestU32(0x105d1ae8u, 0x104386c0u);
    const u32 rd1 = readGuestU32(0x10483644u);
    writeGuestU32(0x10483698u, rd1);
    registerHkClass(0x105d1b00u, 0x104386f8u, 0x00000000u, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x104388ecu, 0x00000001u, 0x10483648u, 0x00000009u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1b30u, 0x104386f8u);
    writeGuestU32(0x105d1b34u, 0x10438714u);
    writeGuestU32(0x105d1b40u, 0x00000000u);
    writeGuestU32(0x105d1b38u, 0x0428d830u);
    writeGuestU32(0x105d1b3cu, 0x0428d880u);
    writeGuestU32(0x105d1b44u, 0x00000024u);
    registerHkClass(0x105d1b48u, 0x10438730u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043888cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1b84u, 0x0428d8c4u);
    writeGuestU32(0x105d1b7cu, 0x10438754u);
    writeGuestU32(0x105d1b78u, 0x10438730u);
    writeGuestU32(0x105d1b88u, 0x00000000u);
    writeGuestU32(0x105d1b80u, 0x0428d890u);
    writeGuestU32(0x105d1b8cu, 0x00000010u);
    registerHkClass(0x105d1b90u, 0x1043877cu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104388bcu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1bc0u, 0x1043877cu);
    writeGuestU32(0x105d1bd4u, 0x0000000cu);
    writeGuestU32(0x105d1bc8u, 0x0428d8d8u);
    writeGuestU32(0x105d1bccu, 0x0428d90cu);
    writeGuestU32(0x105d1bd0u, 0x00000000u);
    writeGuestU32(0x105d1bc4u, 0x10438798u);
}

[[maybe_unused]] void initHkType_0428e488() {
    registerHkClass(0x105d1c6cu, 0x10438de0u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10438e34u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1c9cu, 0x10438de0u);
    writeGuestU32(0x105d1ca8u, 0x0428e480u);
    writeGuestU32(0x105d1ca4u, 0x00000000u);
    writeGuestU32(0x105d1cb0u, 0x00000008u);
    writeGuestU32(0x105d1ca0u, 0x10438df0u);
    writeGuestU32(0x105d1cacu, 0x00000000u);
    registerHkClass(0x105d1cb4u, 0x10438e04u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10438e4cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1ce4u, 0x10438e04u);
    writeGuestU32(0x105d1ce8u, 0x10438e18u);
    writeGuestU32(0x105d1cf8u, 0x00000004u);
    writeGuestU32(0x105d1cecu, 0x00000000u);
    writeGuestU32(0x105d1cf4u, 0x00000000u);
    writeGuestU32(0x105d1cf0u, 0x0428e484u);
}

[[maybe_unused]] void initHkType_0428e5cc() {
    registerHkClass(0x105d1cfcu, 0x10438e64u, 0x105d1d44u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105d1d2cu, 0x10438e64u);
    writeGuestU32(0x105d1d40u, 0x00000020u);
    writeGuestU32(0x105d1d34u, 0x0428e5c4u);
    writeGuestU32(0x105d1d38u, 0x0428e5c8u);
    writeGuestU32(0x105d1d3cu, 0x00000000u);
    writeGuestU32(0x105d1d30u, 0x10438e74u);
}

[[maybe_unused]] void initHkType_0428e82c() {
    registerHkClass(0x105d1d8cu, 0x10438eecu, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10438ffcu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1dc8u, 0x0428e750u);
    writeGuestU32(0x105d1dc0u, 0x10438f08u);
    writeGuestU32(0x105d1dc4u, 0x0428e74cu);
    writeGuestU32(0x105d1dccu, 0x00000000u);
    writeGuestU32(0x105d1dd0u, 0x00000008u);
    writeGuestU32(0x105d1dbcu, 0x10438eecu);
    registerHkClass(0x105d1dd4u, 0x10438f28u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x10438f9cu, 0x00000001u, 0x10438f74u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d1e04u, 0x10438f28u);
    writeGuestU32(0x105d1e18u, 0x0000000cu);
    writeGuestU32(0x105d1e08u, 0x10438f40u);
    writeGuestU32(0x105d1e0cu, 0x0428e7f0u);
    writeGuestU32(0x105d1e14u, 0x00000000u);
    writeGuestU32(0x105d1e10u, 0x0428e824u);
}

[[maybe_unused]] void initHkType_0428ed58() {
    registerHkClass(0x105d1e1cu, 0x10439044u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104392b0u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1e5cu, 0x00000000u);
    writeGuestU32(0x105d1e58u, 0x0428e97cu);
    writeGuestU32(0x105d1e60u, 0x00000008u);
    writeGuestU32(0x105d1e50u, 0x10439054u);
    writeGuestU32(0x105d1e4cu, 0x10439044u);
    writeGuestU32(0x105d1e54u, 0x0428e978u);
    registerHkClass(0x105d1e64u, 0x10439064u, 0x105d1f3cu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1e94u, 0x10439064u);
    writeGuestU32(0x105d1ea4u, 0x00000000u);
    writeGuestU32(0x105d1ea8u, 0x00000010u);
    writeGuestU32(0x105d1e9cu, 0x0428e980u);
    writeGuestU32(0x105d1e98u, 0x10439078u);
    writeGuestU32(0x105d1ea0u, 0x0428e9d4u);
    registerHkClass(0x105d1eacu, 0x1043908cu, 0x105d1f84u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1ee4u, 0x0428ea4cu);
    writeGuestU32(0x105d1ee8u, 0x0428eaa0u);
    writeGuestU32(0x105d1eecu, 0x00000000u);
    writeGuestU32(0x105d1edcu, 0x1043908cu);
    writeGuestU32(0x105d1ef0u, 0x00000010u);
    writeGuestU32(0x105d1ee0u, 0x10439098u);
    registerHkClass(0x105d1ef4u, 0x104390a8u, 0x105d1fccu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1f2cu, 0x0428eb18u);
    writeGuestU32(0x105d1f30u, 0x0428eb6cu);
    writeGuestU32(0x105d1f38u, 0x00000010u);
    writeGuestU32(0x105d1f34u, 0x00000000u);
    writeGuestU32(0x105d1f28u, 0x104390b4u);
    writeGuestU32(0x105d1f24u, 0x104390a8u);
    registerHkClass(0x105d1f3cu, 0x104390c4u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043934cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1f78u, 0x0428ebe8u);
    writeGuestU32(0x105d1f74u, 0x0428ebe4u);
    writeGuestU32(0x105d1f80u, 0x00000010u);
    writeGuestU32(0x105d1f6cu, 0x104390c4u);
    writeGuestU32(0x105d1f70u, 0x1043910cu);
    writeGuestU32(0x105d1f7cu, 0x00000000u);
    registerHkClass(0x105d1f84u, 0x10439160u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104392ecu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1fc4u, 0x00000000u);
    writeGuestU32(0x105d1fb8u, 0x104391a4u);
    writeGuestU32(0x105d1fb4u, 0x10439160u);
    writeGuestU32(0x105d1fc0u, 0x0428ec64u);
    writeGuestU32(0x105d1fc8u, 0x00000010u);
    writeGuestU32(0x105d1fbcu, 0x0428ec60u);
    registerHkClass(0x105d1fccu, 0x104391f4u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043931cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d200cu, 0x00000000u);
    writeGuestU32(0x105d2004u, 0x0428ecdcu);
    writeGuestU32(0x105d2000u, 0x10439244u);
    writeGuestU32(0x105d1ffcu, 0x104391f4u);
    writeGuestU32(0x105d2010u, 0x00000010u);
    writeGuestU32(0x105d2008u, 0x0428ece0u);
}

[[maybe_unused]] void initHkType_0428f134() {
    registerHkClass(0x105d2014u, 0x1043937cu, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10439414u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105d2044u, 0x1043937cu);
    writeGuestU32(0x105d2048u, 0x10439390u);
    writeGuestU32(0x105d2058u, 0x00000010u);
    writeGuestU32(0x105d2050u, 0x0428f12cu);
    writeGuestU32(0x105d204cu, 0x0428f128u);
    writeGuestU32(0x105d2054u, 0x00000000u);
    registerHkClass(0x105d205cu, 0x104393a4u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104393e8u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d2094u, 0x00000000u);
    writeGuestU32(0x105d20a0u, 0x00000008u);
    writeGuestU32(0x105d2090u, 0x104393bcu);
    writeGuestU32(0x105d208cu, 0x104393a4u);
    writeGuestU32(0x105d2098u, 0x0428f130u);
    writeGuestU32(0x105d209cu, 0x00000000u);
}

[[maybe_unused]] void initHkType_042902f0() {
    registerHkClass(0x105d224cu, 0x10439918u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10439960u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d227cu, 0x10439918u);
    writeGuestU32(0x105d2284u, 0x04290270u);
    writeGuestU32(0x105d2290u, 0x00000010u);
    writeGuestU32(0x105d228cu, 0x00000000u);
    writeGuestU32(0x105d2280u, 0x10439920u);
    writeGuestU32(0x105d2288u, 0x042902a4u);
    registerHkClass(0x105d2294u, 0x10439928u, 0x105bacb4u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10439978u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10439990u);
    writeGuestU32(0x105d22ccu, 0x042902a8u);
    writeGuestU32(0x105d22c8u, 0x10439938u);
    writeGuestU32(0x105d22d8u, 0x00000018u);
    writeGuestU32(0x105d22c4u, 0x10439928u);
    writeGuestU32(0x105d22d4u, res0);
    writeGuestU32(0x105d22d0u, 0x042902dcu);
}

[[maybe_unused]] void initHkType_042915e4() {
    registerHkClass(0x105d2544u, 0x1043a2b8u, 0x105bacb4u, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043a5dcu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x1043a44cu);
    writeGuestU32(0x105d2574u, 0x1043a2b8u);
    writeGuestU32(0x105d2584u, res0);
    writeGuestU32(0x105d2580u, 0x042914f8u);
    writeGuestU32(0x105d257cu, 0x0429142cu);
    writeGuestU32(0x105d2588u, 0x00000024u);
    writeGuestU32(0x105d2578u, 0x1043a2d4u);
    registerHkClass(0x105d258cu, 0x1043a2f4u, 0x00000000u, 0x00000028u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043a624u, 0x0000000au, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d25c4u, 0x0429150cu);
    writeGuestU32(0x105d25c8u, 0x04291598u);
    writeGuestU32(0x105d25c0u, 0x1043a308u);
    writeGuestU32(0x105d25d0u, 0x00000028u);
    writeGuestU32(0x105d25ccu, 0x00000000u);
    writeGuestU32(0x105d25bcu, 0x1043a2f4u);
    registerHkClass(0x105d25d4u, 0x1043a320u, 0x105d2394u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x1043a424u, 0x00000002u, 0x1043a594u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x1043b20cu);
    writeGuestU32(0x105d2614u, res1);
    writeGuestU32(0x105d260cu, 0x0429159cu);
    writeGuestU32(0x105d2608u, 0x1043a330u);
    writeGuestU32(0x105d2618u, 0x00000018u);
    writeGuestU32(0x105d2610u, 0x042915d0u);
    writeGuestU32(0x105d2604u, 0x1043a320u);
}

[[maybe_unused]] void initHkType_04291ab0() {
    const u32 rd0 = readGuestU32(0x10483738u);
    const u32 rd1 = readGuestU32(0x1048373cu);
    writeGuestU32(0x10483760u, rd0);
    writeGuestU32(0x10483790u, rd1);
    registerHkClass(0x105d261cu, 0x1043a760u, 0x105bacb4u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10483740u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res2 = finishHkTypeInfo(0x1043a878u);
    writeGuestU32(0x105d2658u, 0x04291a90u);
    writeGuestU32(0x105d2654u, 0x04291a5cu);
    writeGuestU32(0x105d2650u, 0x1043a76cu);
    writeGuestU32(0x105d2660u, 0x0000000cu);
    writeGuestU32(0x105d264cu, 0x1043a760u);
    writeGuestU32(0x105d265cu, res2);
    registerHkClass(0x105d2664u, 0x1043a778u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x1043a920u, 0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d269cu, 0x00000000u);
    writeGuestU32(0x105d2694u, 0x1043a778u);
    writeGuestU32(0x105d26a8u, 0x00000001u);
    writeGuestU32(0x105d26a4u, 0x00000000u);
    writeGuestU32(0x105d2698u, 0x1043a790u);
    writeGuestU32(0x105d26a0u, 0x04291aa4u);
    registerHkClass(0x105d26acu, 0x1043a7a8u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x1043a934u, 0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d26dcu, 0x1043a7a8u);
    writeGuestU32(0x105d26e4u, 0x00000000u);
    writeGuestU32(0x105d26ecu, 0x00000000u);
    writeGuestU32(0x105d26e0u, 0x1043a7c0u);
    writeGuestU32(0x105d26e8u, 0x04291aa8u);
    writeGuestU32(0x105d26f0u, 0x00000001u);
    registerHkClass(0x105d26f4u, 0x1043a7d8u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x1043a948u, 0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2734u, 0x00000000u);
    writeGuestU32(0x105d2728u, 0x1043a7e8u);
    writeGuestU32(0x105d2724u, 0x1043a7d8u);
    writeGuestU32(0x105d2730u, 0x04291aacu);
    writeGuestU32(0x105d2738u, 0x00000001u);
    writeGuestU32(0x105d272cu, 0x00000000u);
}

[[maybe_unused]] void initHkType_042a916c() {
    registerHkClass(0x105d2becu, 0x1043b394u, 0x00000000u, 0x00000012u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043b5d4u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2c28u, 0x042a9094u);
    writeGuestU32(0x105d2c20u, 0x1043b3acu);
    writeGuestU32(0x105d2c24u, 0x042a9090u);
    writeGuestU32(0x105d2c2cu, 0x00000000u);
    writeGuestU32(0x105d2c30u, 0x00000012u);
    writeGuestU32(0x105d2c1cu, 0x1043b394u);
    registerHkClass(0x105d2c34u, 0x1043b3c8u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043b5bcu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2c64u, 0x1043b3c8u);
    writeGuestU32(0x105d2c70u, 0x042a909cu);
    writeGuestU32(0x105d2c74u, 0x00000000u);
    writeGuestU32(0x105d2c6cu, 0x042a9098u);
    writeGuestU32(0x105d2c78u, 0x00000020u);
    writeGuestU32(0x105d2c68u, 0x1043b3e0u);
    registerHkClass(0x105d2c7cu, 0x1043b3fcu, 0x105d1130u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2cb4u, 0x00000000u);
    writeGuestU32(0x105d2cc0u, 0x00000010u);
    writeGuestU32(0x105d2cacu, 0x1043b3fcu);
    writeGuestU32(0x105d2cb8u, 0x042a90a0u);
    writeGuestU32(0x105d2cbcu, 0x00000000u);
    writeGuestU32(0x105d2cb0u, 0x1043b420u);
    registerHkClass(0x105d2cc4u, 0x1043b448u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043b610u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2d08u, 0x00000020u);
    writeGuestU32(0x105d2cf8u, 0x1043b464u);
    writeGuestU32(0x105d2d04u, 0x00000000u);
    writeGuestU32(0x105d2cf4u, 0x1043b448u);
    writeGuestU32(0x105d2d00u, 0x042a90a8u);
    writeGuestU32(0x105d2cfcu, 0x042a90a4u);
    registerHkClass(0x105d2d0cu, 0x1043b484u, 0x105d2d9cu, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2d50u, 0x00000030u);
    writeGuestU32(0x105d2d40u, 0x1043b4a0u);
    writeGuestU32(0x105d2d48u, 0x042a9100u);
    writeGuestU32(0x105d2d4cu, 0x00000000u);
    writeGuestU32(0x105d2d3cu, 0x1043b484u);
    writeGuestU32(0x105d2d44u, 0x042a90acu);
    registerHkClass(0x105d2d54u, 0x1043b4c0u, 0x105d2de4u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2d84u, 0x1043b4c0u);
    writeGuestU32(0x105d2d94u, 0x00000000u);
    writeGuestU32(0x105d2d88u, 0x1043b4e0u);
    writeGuestU32(0x105d2d90u, 0x042a9158u);
    writeGuestU32(0x105d2d98u, 0x00000030u);
    writeGuestU32(0x105d2d8cu, 0x042a9104u);
    registerHkClass(0x105d2d9cu, 0x1043b500u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043b6b8u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2dccu, 0x1043b500u);
    writeGuestU32(0x105d2dd4u, 0x042a915cu);
    writeGuestU32(0x105d2de0u, 0x00000030u);
    writeGuestU32(0x105d2ddcu, 0x00000000u);
    writeGuestU32(0x105d2dd8u, 0x042a9160u);
    writeGuestU32(0x105d2dd0u, 0x1043b524u);
    registerHkClass(0x105d2de4u, 0x1043b554u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043b670u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2e24u, 0x00000000u);
    writeGuestU32(0x105d2e1cu, 0x042a9164u);
    writeGuestU32(0x105d2e18u, 0x1043b578u);
    writeGuestU32(0x105d2e14u, 0x1043b554u);
    writeGuestU32(0x105d2e28u, 0x00000030u);
    writeGuestU32(0x105d2e20u, 0x042a9168u);
}

[[maybe_unused]] void initHkType_042a95e4() {
    registerHkClass(0x105d2e2cu, 0x1043b700u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2e5cu, 0x1043b700u);
    writeGuestU32(0x105d2e64u, 0x042a95ccu);
    writeGuestU32(0x105d2e60u, 0x1043b724u);
    writeGuestU32(0x105d2e70u, 0x00000001u);
    writeGuestU32(0x105d2e6cu, 0x00000000u);
    writeGuestU32(0x105d2e68u, 0x042a95d0u);
    registerHkClass(0x105d2e74u, 0x1043b748u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2ea8u, 0x1043b768u);
    writeGuestU32(0x105d2eb0u, 0x042a95d8u);
    writeGuestU32(0x105d2eb8u, 0x00000001u);
    writeGuestU32(0x105d2eacu, 0x042a95d4u);
    writeGuestU32(0x105d2ea4u, 0x1043b748u);
    writeGuestU32(0x105d2eb4u, 0x00000000u);
    registerHkClass(0x105d2ebcu, 0x1043b788u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2efcu, 0x00000000u);
    writeGuestU32(0x105d2ef4u, 0x042a95dcu);
    writeGuestU32(0x105d2ef0u, 0x1043b7a8u);
    writeGuestU32(0x105d2eecu, 0x1043b788u);
    writeGuestU32(0x105d2f00u, 0x00000001u);
    writeGuestU32(0x105d2ef8u, 0x042a95e0u);
}

[[maybe_unused]] void initHkType_042a9f3c() {
    registerHkClass(0x105d2f04u, 0x1043b7ccu, 0x105d3024u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2f34u, 0x1043b7ccu);
    writeGuestU32(0x105d2f40u, 0x042a9834u);
    writeGuestU32(0x105d2f44u, 0x00000000u);
    writeGuestU32(0x105d2f38u, 0x1043b7f0u);
    writeGuestU32(0x105d2f3cu, 0x042a979cu);
    writeGuestU32(0x105d2f48u, 0x0000001cu);
    registerHkClass(0x105d2f4cu, 0x1043b818u, 0x105d306cu, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2f84u, 0x042a98acu);
    writeGuestU32(0x105d2f88u, 0x042a9944u);
    writeGuestU32(0x105d2f80u, 0x1043b83cu);
    writeGuestU32(0x105d2f8cu, 0x00000000u);
    writeGuestU32(0x105d2f90u, 0x0000001cu);
    writeGuestU32(0x105d2f7cu, 0x1043b818u);
    registerHkClass(0x105d2f94u, 0x1043b864u, 0x105d30b4u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2fccu, 0x042a99c8u);
    writeGuestU32(0x105d2fd0u, 0x042a9a60u);
    writeGuestU32(0x105d2fd4u, 0x00000000u);
    writeGuestU32(0x105d2fc4u, 0x1043b864u);
    writeGuestU32(0x105d2fd8u, 0x0000001cu);
    writeGuestU32(0x105d2fc8u, 0x1043b88cu);
    registerHkClass(0x105d2fdcu, 0x1043b8b8u, 0x105d30fcu, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d3014u, 0x042a9ad8u);
    writeGuestU32(0x105d3018u, 0x042a9b70u);
    writeGuestU32(0x105d301cu, 0x00000000u);
    writeGuestU32(0x105d300cu, 0x1043b8b8u);
    writeGuestU32(0x105d3010u, 0x1043b8e0u);
    writeGuestU32(0x105d3020u, 0x0000001cu);
    registerHkClass(0x105d3024u, 0x1043b908u, 0x105d3384u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043baf8u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d3068u, 0x0000001cu);
    writeGuestU32(0x105d3060u, 0x042a9c48u);
    writeGuestU32(0x105d3058u, 0x1043b93cu);
    writeGuestU32(0x105d3054u, 0x1043b908u);
    writeGuestU32(0x105d3064u, 0x00000000u);
    writeGuestU32(0x105d305cu, 0x042a9bf4u);
    registerHkClass(0x105d306cu, 0x1043b97cu, 0x105d33ccu, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043bb40u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d309cu, 0x1043b97cu);
    writeGuestU32(0x105d30a8u, 0x042a9d14u);
    writeGuestU32(0x105d30a0u, 0x1043b9b0u);
    writeGuestU32(0x105d30a4u, 0x042a9cc0u);
    writeGuestU32(0x105d30b0u, 0x0000001cu);
    writeGuestU32(0x105d30acu, 0x00000000u);
    registerHkClass(0x105d30b4u, 0x1043b9f0u, 0x105d3414u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043bb88u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d30f8u, 0x0000001cu);
    writeGuestU32(0x105d30e8u, 0x1043ba28u);
    writeGuestU32(0x105d30f0u, 0x042a9decu);
    writeGuestU32(0x105d30f4u, 0x00000000u);
    writeGuestU32(0x105d30ecu, 0x042a9d98u);
    writeGuestU32(0x105d30e4u, 0x1043b9f0u);
    registerHkClass(0x105d30fcu, 0x1043ba68u, 0x105d345cu, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043bbd0u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d313cu, 0x00000000u);
    writeGuestU32(0x105d3134u, 0x042a9e64u);
    writeGuestU32(0x105d3130u, 0x1043ba9cu);
    writeGuestU32(0x105d312cu, 0x1043ba68u);
    writeGuestU32(0x105d3140u, 0x0000001cu);
    writeGuestU32(0x105d3138u, 0x042a9eb8u);
}

[[maybe_unused]] void initHkType_042aaaec() {
    registerHkClass(0x105d3144u, 0x1043bc18u, 0x105d3264u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d3174u, 0x1043bc18u);
    writeGuestU32(0x105d317cu, 0x042aa394u);
    writeGuestU32(0x105d3184u, 0x00000000u);
    writeGuestU32(0x105d3180u, 0x042aa398u);
    writeGuestU32(0x105d3178u, 0x1043bc54u);
    writeGuestU32(0x105d3188u, 0x00000010u);
    registerHkClass(0x105d318cu, 0x1043bc9cu, 0x105d32acu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d31c0u, 0x1043bcdcu);
    writeGuestU32(0x105d31ccu, 0x00000000u);
    writeGuestU32(0x105d31d0u, 0x00000010u);
    writeGuestU32(0x105d31c8u, 0x042aa414u);
    writeGuestU32(0x105d31c4u, 0x042aa410u);
    writeGuestU32(0x105d31bcu, 0x1043bc9cu);
    registerHkClass(0x105d31d4u, 0x1043bd24u, 0x105d32f4u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d3214u, 0x00000000u);
    writeGuestU32(0x105d3208u, 0x1043bd64u);
    writeGuestU32(0x105d3204u, 0x1043bd24u);
    writeGuestU32(0x105d320cu, 0x042aa48cu);
    writeGuestU32(0x105d3210u, 0x042aa490u);
    writeGuestU32(0x105d3218u, 0x00000010u);
    registerHkClass(0x105d321cu, 0x1043bdb0u, 0x105d333cu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d3260u, 0x00000010u);
    writeGuestU32(0x105d3250u, 0x1043bdf4u);
    writeGuestU32(0x105d324cu, 0x1043bdb0u);
    writeGuestU32(0x105d3258u, 0x042aa518u);
    writeGuestU32(0x105d325cu, 0x00000000u);
    writeGuestU32(0x105d3254u, 0x042aa514u);
    registerHkClass(0x105d3264u, 0x1043be40u, 0x105d2e2cu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043c25cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d32a0u, 0x042aa5a0u);
    writeGuestU32(0x105d329cu, 0x042aa59cu);
    writeGuestU32(0x105d3298u, 0x1043be98u);
    writeGuestU32(0x105d32a4u, 0x00000000u);
    writeGuestU32(0x105d32a8u, 0x00000010u);
    writeGuestU32(0x105d3294u, 0x1043be40u);
    registerHkClass(0x105d32acu, 0x1043bef8u, 0x105d2e2cu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043c28cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d32f0u, 0x00000010u);
    writeGuestU32(0x105d32ecu, 0x00000000u);
    writeGuestU32(0x105d32e4u, 0x042aa618u);
    writeGuestU32(0x105d32e8u, 0x042aa61cu);
    writeGuestU32(0x105d32dcu, 0x1043bef8u);
    writeGuestU32(0x105d32e0u, 0x1043bf50u);
    registerHkClass(0x105d32f4u, 0x1043bfb4u, 0x105d2e2cu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043c2bcu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d3338u, 0x00000010u);
    writeGuestU32(0x105d3330u, 0x042aa698u);
    writeGuestU32(0x105d3328u, 0x1043c010u);
    writeGuestU32(0x105d3334u, 0x00000000u);
    writeGuestU32(0x105d332cu, 0x042aa694u);
    writeGuestU32(0x105d3324u, 0x1043bfb4u);
    registerHkClass(0x105d333cu, 0x1043c074u, 0x105d2e2cu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043c2ecu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d3374u, 0x042aa71cu);
    writeGuestU32(0x105d3378u, 0x042aa720u);
    writeGuestU32(0x105d336cu, 0x1043c074u);
    writeGuestU32(0x105d3380u, 0x00000010u);
    writeGuestU32(0x105d3370u, 0x1043c0d0u);
    writeGuestU32(0x105d337cu, 0x00000000u);
    registerHkClass(0x105d3384u, 0x1043c138u, 0x105d3144u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d33c0u, 0x042aa7f8u);
    writeGuestU32(0x105d33b8u, 0x1043c158u);
    writeGuestU32(0x105d33c8u, 0x00000010u);
    writeGuestU32(0x105d33c4u, 0x00000000u);
    writeGuestU32(0x105d33b4u, 0x1043c138u);
    writeGuestU32(0x105d33bcu, 0x042aa7a4u);
    registerHkClass(0x105d33ccu, 0x1043c17cu, 0x105d31d4u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d33fcu, 0x1043c17cu);
    writeGuestU32(0x105d3400u, 0x1043c19cu);
    writeGuestU32(0x105d3404u, 0x042aa870u);
    writeGuestU32(0x105d340cu, 0x00000000u);
    writeGuestU32(0x105d3408u, 0x042aa8c4u);
    writeGuestU32(0x105d3410u, 0x00000010u);
    registerHkClass(0x105d3414u, 0x1043c1c0u, 0x105d318cu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d3448u, 0x1043c1e4u);
    writeGuestU32(0x105d3454u, 0x00000000u);
    writeGuestU32(0x105d344cu, 0x042aa948u);
    writeGuestU32(0x105d3444u, 0x1043c1c0u);
    writeGuestU32(0x105d3458u, 0x00000010u);
    writeGuestU32(0x105d3450u, 0x042aa99cu);
    registerHkClass(0x105d345cu, 0x1043c20cu, 0x105d321cu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d34a0u, 0x00000010u);
    writeGuestU32(0x105d3490u, 0x1043c230u);
    writeGuestU32(0x105d349cu, 0x00000000u);
    writeGuestU32(0x105d3498u, 0x042aaa68u);
    writeGuestU32(0x105d3494u, 0x042aaa14u);
    writeGuestU32(0x105d348cu, 0x1043c20cu);
}

[[maybe_unused]] void initHkType_042ab40c() {
    registerHkClass(0x105d34ecu, 0x1043c46cu, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043c4ecu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d351cu, 0x1043c46cu);
    writeGuestU32(0x105d3528u, 0x042ab204u);
    writeGuestU32(0x105d3530u, 0x00000008u);
    writeGuestU32(0x105d3520u, 0x1043c488u);
    writeGuestU32(0x105d352cu, 0x00000000u);
    writeGuestU32(0x105d3524u, 0x00000000u);
    registerHkClass(0x105d3534u, 0x1043c4a4u, 0x00000000u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043c53cu, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d356cu, 0x042ab208u);
    writeGuestU32(0x105d3568u, 0x1043c4b4u);
    writeGuestU32(0x105d3578u, 0x00000060u);
    writeGuestU32(0x105d3564u, 0x1043c4a4u);
    writeGuestU32(0x105d3574u, 0x00000000u);
    writeGuestU32(0x105d3570u, 0x042ab2b8u);
}

[[maybe_unused]] void initHkType_042ab5a0() {
    registerHkClass(0x105d357cu, 0x1043c5ccu, 0x105d34a4u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x1043c674u, 0x00000001u, 0x1043c644u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d35acu, 0x1043c5ccu);
    writeGuestU32(0x105d35b4u, 0x042ab550u);
    writeGuestU32(0x105d35b0u, 0x1043c5e0u);
    writeGuestU32(0x105d35c0u, 0x00000070u);
    writeGuestU32(0x105d35b8u, 0x042ab554u);
    writeGuestU32(0x105d35bcu, 0x00000000u);
    registerHkClass(0x105d35c4u, 0x1043c5f4u, 0x105bb544u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043c65cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x1043d1e0u);
    writeGuestU32(0x105d35fcu, 0x042ab558u);
    writeGuestU32(0x105d35f8u, 0x1043c604u);
    writeGuestU32(0x105d3608u, 0x00000010u);
    writeGuestU32(0x105d35f4u, 0x1043c5f4u);
    writeGuestU32(0x105d3604u, res0);
    writeGuestU32(0x105d3600u, 0x042ab58cu);
}

[[maybe_unused]] void initHkType_042abc7c() {
    registerHkClass(0x105d360cu, 0x1043c6b0u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043cae4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d363cu, 0x1043c6b0u);
    writeGuestU32(0x105d3648u, 0x042ab708u);
    writeGuestU32(0x105d3644u, 0x00000000u);
    writeGuestU32(0x105d3650u, 0x00000004u);
    writeGuestU32(0x105d3640u, 0x1043c6dcu);
    writeGuestU32(0x105d364cu, 0x00000000u);
    registerHkClass(0x105d3654u, 0x1043c710u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043cafcu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d368cu, 0x00000000u);
    writeGuestU32(0x105d3690u, 0x042ab70cu);
    writeGuestU32(0x105d3688u, 0x1043c738u);
    writeGuestU32(0x105d3684u, 0x1043c710u);
    writeGuestU32(0x105d3694u, 0x00000000u);
    writeGuestU32(0x105d3698u, 0x00000004u);
    registerHkClass(0x105d369cu, 0x1043c768u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043cb14u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d36e0u, 0x00000004u);
    writeGuestU32(0x105d36d8u, 0x042ab710u);
    writeGuestU32(0x105d36d0u, 0x1043c790u);
    writeGuestU32(0x105d36ccu, 0x1043c768u);
    writeGuestU32(0x105d36d4u, 0x00000000u);
    writeGuestU32(0x105d36dcu, 0x00000000u);
    registerHkClass(0x105d36e4u, 0x1043c7bcu, 0x105bb8b8u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x1043cc20u, 0x00000001u, 0x1043cda0u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    writeGuestU32(0x105d3714u, 0x1043c7bcu);
    writeGuestU32(0x105d371cu, 0x042ab714u);
    writeGuestU32(0x105d3718u, 0x1043c7dcu);
    writeGuestU32(0x105d3724u, 0x00000000u);
    writeGuestU32(0x105d3720u, 0x042ab718u);
    writeGuestU32(0x105d3728u, 0x00000060u);
    registerHkClass(0x105d372cu, 0x1043c800u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x1043cc34u, 0x00000001u, 0x1043cb74u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d376cu, 0x00000000u);
    writeGuestU32(0x105d375cu, 0x1043c800u);
    writeGuestU32(0x105d3770u, 0x00000004u);
    writeGuestU32(0x105d3764u, 0x00000000u);
    writeGuestU32(0x105d3760u, 0x1043c820u);
    writeGuestU32(0x105d3768u, 0x042ab790u);
    registerHkClass(0x105d3774u, 0x1043c844u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043cb8cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d37b4u, 0x00000000u);
    writeGuestU32(0x105d37a8u, 0x1043c860u);
    writeGuestU32(0x105d37b0u, 0x042ab794u);
    writeGuestU32(0x105d37b8u, 0x00000004u);
    writeGuestU32(0x105d37acu, 0x00000000u);
    writeGuestU32(0x105d37a4u, 0x1043c844u);
    registerHkClass(0x105d37bcu, 0x1043c880u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043cba4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d37fcu, 0x00000000u);
    writeGuestU32(0x105d37f8u, 0x042ab798u);
    writeGuestU32(0x105d37f0u, 0x1043c89cu);
    writeGuestU32(0x105d3800u, 0x0000000cu);
    writeGuestU32(0x105d37f4u, 0x00000000u);
    writeGuestU32(0x105d37ecu, 0x1043c880u);
    registerHkClass(0x105d3804u, 0x1043c8bcu, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043cbbcu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d3834u, 0x1043c8bcu);
    writeGuestU32(0x105d3844u, 0x00000000u);
    writeGuestU32(0x105d383cu, 0x00000000u);
    writeGuestU32(0x105d3848u, 0x00000008u);
    writeGuestU32(0x105d3840u, 0x042ab79cu);
    writeGuestU32(0x105d3838u, 0x1043c8ecu);
    registerHkClass(0x105d384cu, 0x1043c924u, 0x00000000u, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043cec0u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d3884u, 0x042ab7a0u);
    writeGuestU32(0x105d388cu, 0x00000000u);
    writeGuestU32(0x105d3880u, 0x1043c948u);
    writeGuestU32(0x105d3888u, 0x042ab850u);
    writeGuestU32(0x105d3890u, 0x00000024u);
    writeGuestU32(0x105d387cu, 0x1043c924u);
    registerHkClass(0x105d3894u, 0x1043c970u, 0x105bb900u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x1043cc0cu, 0x00000001u, 0x1043cf08u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d38c8u, 0x1043c988u);
    writeGuestU32(0x105d38ccu, 0x042ab954u);
    writeGuestU32(0x105d38d4u, 0x00000000u);
    writeGuestU32(0x105d38d8u, 0x00000060u);
    writeGuestU32(0x105d38c4u, 0x1043c970u);
    writeGuestU32(0x105d38d0u, 0x042ab988u);
    registerHkClass(0x105d38dcu, 0x1043c9a0u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043cf98u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d390cu, 0x1043c9a0u);
    writeGuestU32(0x105d3910u, 0x1043c9d8u);
    writeGuestU32(0x105d3918u, 0x042abc74u);
    writeGuestU32(0x105d3914u, 0x00000000u);
    writeGuestU32(0x105d391cu, 0x00000000u);
    writeGuestU32(0x105d3920u, 0x00000004u);
    registerHkClass(0x105d3924u, 0x1043ca1cu, 0x105d38dcu, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d3964u, 0x00000000u);
    writeGuestU32(0x105d3958u, 0x1043ca40u);
    writeGuestU32(0x105d395cu, 0x00000000u);
    writeGuestU32(0x105d3960u, 0x042abc78u);
    writeGuestU32(0x105d3968u, 0x00000004u);
    writeGuestU32(0x105d3954u, 0x1043ca1cu);
}

[[maybe_unused]] void initHkType_042db988() {
    registerHkClass(0x105d5040u, 0x1043e2ecu, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043e690u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000004u);
    writeGuestU32(0x105d5070u, 0x1043e2ecu);
    writeGuestU32(0x105d5078u, 0x042db65cu);
    writeGuestU32(0x105d507cu, 0x042db730u);
    writeGuestU32(0x105d5080u, 0x00000000u);
    writeGuestU32(0x105d5074u, 0x1043e308u);
    writeGuestU32(0x105d5084u, 0x00000050u);
    registerHkClass(0x105d5088u, 0x1043e328u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043e750u, 0x00000006u, 0x1043e450u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105d50c0u, 0x00000000u);
    writeGuestU32(0x105d50b8u, 0x1043e328u);
    writeGuestU32(0x105d50ccu, 0x00000010u);
    writeGuestU32(0x105d50c4u, 0x042db870u);
    writeGuestU32(0x105d50bcu, 0x1043e34cu);
    writeGuestU32(0x105d50c8u, 0x00000000u);
    registerHkClass(0x105d50d0u, 0x1043e374u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043e7e0u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000004u);
    const u32 rd0 = readGuestU32(0x10483828u);
    writeGuestU32(0x105d5100u, 0x1043e374u);
    const u32 rd1 = readGuestU32(0x1048412cu);
    writeGuestU32(0x104838c4u, rd0);
    writeGuestU32(0x104838acu, rd1);
    writeGuestU32(0x105d510cu, 0x042db8c8u);
    writeGuestU32(0x105d5110u, 0x00000000u);
    writeGuestU32(0x105d5114u, 0x00000020u);
    writeGuestU32(0x105d5108u, 0x042db874u);
    writeGuestU32(0x105d5104u, 0x1043e398u);
    registerHkClass(0x105d5118u, 0x1043e3c0u, 0x105d5ee4u, 0x000000e0u, 0x00000000u, 0x00000000u,
                    0x1043e4a8u, 0x00000001u, 0x1048382cu, 0x00000016u, 0x1043e840u, 0x00000000u,
                    0x00000000u, 0x0000000bu);
    const u32 res2 = finishHkTypeInfo(0x1043e154u);
    writeGuestU32(0x105d5150u, 0x042db940u);
    writeGuestU32(0x105d514cu, 0x1043e3d8u);
    writeGuestU32(0x105d515cu, 0x000000e0u);
    writeGuestU32(0x105d5148u, 0x1043e3c0u);
    writeGuestU32(0x105d5158u, res2);
    writeGuestU32(0x105d5154u, 0x042db974u);
}

[[maybe_unused]] void initHkType_042dff2c() {
    registerHkClass(0x105d5430u, 0x1043f414u, 0x00000000u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043fa24u, 0x00000007u, 0x1043f614u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    writeGuestU32(0x105d546cu, 0x042dfe7cu);
    const u32 rd0 = readGuestU32(0x10483a3cu);
    writeGuestU32(0x105d5460u, 0x1043f414u);
    writeGuestU32(0x105d5474u, 0x00000014u);
    writeGuestU32(0x10483c28u, rd0);
    writeGuestU32(0x105d5468u, 0x042dfe78u);
    writeGuestU32(0x105d5464u, 0x1043f430u);
    writeGuestU32(0x105d5470u, 0x00000000u);
    registerHkClass(0x105d5478u, 0x1043f450u, 0x105d5430u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10483b78u, 0x0000000bu, 0x1043f5acu, 0x00000000u,
                    0x00000000u, 0x00000003u);
    writeGuestU32(0x105d54a8u, 0x1043f450u);
    writeGuestU32(0x105d54acu, 0x1043f478u);
    writeGuestU32(0x105d54b4u, 0x042dfe98u);
    writeGuestU32(0x105d54bcu, 0x00000070u);
    writeGuestU32(0x105d54b8u, 0x00000000u);
    writeGuestU32(0x105d54b0u, 0x042dfe80u);
    registerHkClass(0x105d54c0u, 0x1043f4a0u, 0x105d5430u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043faccu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 rd1 = readGuestU32(0x1048412cu);
    writeGuestU32(0x10483b08u, rd1);
    writeGuestU32(0x105d5500u, 0x00000000u);
    writeGuestU32(0x105d54fcu, 0x042dfed0u);
    writeGuestU32(0x105d54f0u, 0x1043f4a0u);
    writeGuestU32(0x105d54f4u, 0x1043f4c4u);
    writeGuestU32(0x105d5504u, 0x00000040u);
    writeGuestU32(0x105d54f8u, 0x042dfe9cu);
    registerHkClass(0x105d5508u, 0x1043f4ecu, 0x105d5ee4u, 0x000000f0u, 0x00000000u, 0x00000000u,
                    0x1043fb14u, 0x00000004u, 0x10483a40u, 0x0000000du, 0x1043f630u, 0x00000000u,
                    0x00000000u, 0x00000004u);
    const u32 res2 = finishHkTypeInfo(0x1043f2c4u);
    writeGuestU32(0x105d5540u, 0x042dfed8u);
    writeGuestU32(0x105d553cu, 0x1043f504u);
    writeGuestU32(0x105d554cu, 0x000000f0u);
    writeGuestU32(0x105d5538u, 0x1043f4ecu);
    writeGuestU32(0x105d5548u, res2);
    writeGuestU32(0x105d5544u, 0x042dff0cu);
}

[[maybe_unused]] void initHkType_042e02d8() {
    registerHkClass(0x105d5550u, 0x1043fb64u, 0x105d59d0u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043fe28u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d5580u, 0x1043fb64u);
    writeGuestU32(0x105d5590u, 0x00000000u);
    writeGuestU32(0x105d5584u, 0x1043fb88u);
    writeGuestU32(0x105d5594u, 0x0000000cu);
    writeGuestU32(0x105d5588u, 0x00000000u);
    writeGuestU32(0x105d558cu, 0x042e01f0u);
    registerHkClass(0x105d5598u, 0x1043fbb0u, 0x105bacb4u, 0x00000068u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043fe70u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    const u32 res0 = finishHkTypeInfo(0x1043fcf4u);
    writeGuestU32(0x105d55d8u, res0);
    writeGuestU32(0x105d55ccu, 0x1043fbe0u);
    writeGuestU32(0x105d55d0u, 0x042e01f4u);
    writeGuestU32(0x105d55dcu, 0x00000068u);
    writeGuestU32(0x105d55d4u, 0x042e0228u);
    writeGuestU32(0x105d55c8u, 0x1043fbb0u);
    registerHkClass(0x105d55e0u, 0x1043fc14u, 0x105bacb4u, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043ff30u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res1 = finishHkTypeInfo(0x1043fd04u);
    writeGuestU32(0x105d5610u, 0x1043fc14u);
    writeGuestU32(0x105d5618u, 0x042e023cu);
    writeGuestU32(0x105d5620u, res1);
    writeGuestU32(0x105d561cu, 0x042e0270u);
    writeGuestU32(0x105d5614u, 0x1043fc44u);
    writeGuestU32(0x105d5624u, 0x0000002cu);
    registerHkClass(0x105d5628u, 0x1043fc78u, 0x105d5508u, 0x00000110u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043fcc4u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res2 = finishHkTypeInfo(0x10441e48u);
    writeGuestU32(0x105d5660u, 0x042e0284u);
    writeGuestU32(0x105d565cu, 0x1043fc94u);
    writeGuestU32(0x105d566cu, 0x00000110u);
    writeGuestU32(0x105d5658u, 0x1043fc78u);
    writeGuestU32(0x105d5668u, res2);
    writeGuestU32(0x105d5664u, 0x042e02b8u);
}

[[maybe_unused]] void initHkType_042e7390() {
    registerHkClass(0x105d5940u, 0x10440a10u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10440b68u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d5970u, 0x10440a10u);
    writeGuestU32(0x105d597cu, 0x042e7344u);
    writeGuestU32(0x105d5978u, 0x00000000u);
    writeGuestU32(0x105d5984u, 0x00000010u);
    writeGuestU32(0x105d5980u, 0x00000000u);
    writeGuestU32(0x105d5974u, 0x10440a28u);
    registerHkClass(0x105d5988u, 0x10440a44u, 0x105d5ee4u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x10440ab4u, 0x00000001u, 0x10440be0u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10403efcu);
    writeGuestU32(0x105d59c0u, 0x042e7348u);
    writeGuestU32(0x105d59bcu, 0x10440a54u);
    writeGuestU32(0x105d59ccu, 0x00000070u);
    writeGuestU32(0x105d59b8u, 0x10440a44u);
    writeGuestU32(0x105d59c8u, res0);
    writeGuestU32(0x105d59c4u, 0x042e737cu);
}

[[maybe_unused]] void initHkType_042e7708() {
    const u32 rd0 = readGuestU32(0x10483dbcu);
    const u32 rd1 = readGuestU32(0x10483dc0u);
    writeGuestU32(0x10483ed4u, rd0);
    writeGuestU32(0x10483eecu, rd1);
    registerHkClass(0x105d5a60u, 0x10440ce0u, 0x00000000u, 0x00000038u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10483e6cu, 0x0000000fu, 0x10440da8u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d5a98u, 0x00000000u);
    writeGuestU32(0x105d5a9cu, 0x042e76b0u);
    writeGuestU32(0x105d5a90u, 0x10440ce0u);
    writeGuestU32(0x105d5aa4u, 0x00000038u);
    const u32 rd2 = readGuestU32(0x1048412cu);
    writeGuestU32(0x105d5aa0u, 0x00000000u);
    writeGuestU32(0x10483e2cu, rd2);
    writeGuestU32(0x105d5a94u, 0x10440cf4u);
    registerHkClass(0x105d5aa8u, 0x10440d0cu, 0x105d5ee4u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x10440d80u, 0x00000002u, 0x10483dc4u, 0x00000007u, 0x10440de8u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res3 = finishHkTypeInfo(0x10443d40u);
    writeGuestU32(0x105d5ad8u, 0x10440d0cu);
    writeGuestU32(0x105d5adcu, 0x10440d1cu);
    writeGuestU32(0x105d5aecu, 0x00000060u);
    writeGuestU32(0x105d5ae4u, 0x042e76e8u);
    writeGuestU32(0x105d5ae8u, res3);
    writeGuestU32(0x105d5ae0u, 0x042e76b4u);
}

[[maybe_unused]] void initHkType_04302b64() {
    registerHkClass(0x105d653cu, 0x10444ba8u, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10444c7cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d656cu, 0x10444ba8u);
    writeGuestU32(0x105d6574u, 0x04302a0cu);
    writeGuestU32(0x105d6570u, 0x10444bccu);
    writeGuestU32(0x105d6580u, 0x00000050u);
    writeGuestU32(0x105d6578u, 0x04302a7cu);
    writeGuestU32(0x105d657cu, 0x00000000u);
    registerHkClass(0x105d6584u, 0x10444bf4u, 0x105d6fa4u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10444c44u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104069e8u);
    writeGuestU32(0x105d65bcu, 0x04302a80u);
    writeGuestU32(0x105d65b8u, 0x10444c14u);
    writeGuestU32(0x105d65c8u, 0x00000060u);
    writeGuestU32(0x105d65b4u, 0x10444bf4u);
    writeGuestU32(0x105d65c4u, res0);
    writeGuestU32(0x105d65c0u, 0x04302b50u);
}

[[maybe_unused]] void initHkType_04302de0() {
    registerHkClass(0x105d65ccu, 0x10444cc4u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10444d20u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6608u, 0x04302d6cu);
    writeGuestU32(0x105d6600u, 0x10444cd4u);
    writeGuestU32(0x105d6604u, 0x04302cc8u);
    writeGuestU32(0x105d660cu, 0x00000000u);
    writeGuestU32(0x105d6610u, 0x00000010u);
    writeGuestU32(0x105d65fcu, 0x10444cc4u);
    registerHkClass(0x105d6614u, 0x10444ce4u, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10444d68u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6644u, 0x10444ce4u);
    writeGuestU32(0x105d6650u, 0x04302ddcu);
    writeGuestU32(0x105d6654u, 0x00000000u);
    writeGuestU32(0x105d6648u, 0x10444cfcu);
    writeGuestU32(0x105d6658u, 0x00000010u);
    writeGuestU32(0x105d664cu, 0x04302d70u);
}

[[maybe_unused]] void initHkType_04303854() {
    registerHkClass(0x105d6734u, 0x10445070u, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10445814u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6764u, 0x10445070u);
    writeGuestU32(0x105d6774u, 0x00000000u);
    writeGuestU32(0x105d6770u, 0x043033ecu);
    writeGuestU32(0x105d6768u, 0x10445088u);
    writeGuestU32(0x105d6778u, 0x00000010u);
    writeGuestU32(0x105d676cu, 0x043033d4u);
    registerHkClass(0x105d677cu, 0x104450a0u, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10445844u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d67b4u, 0x043033f0u);
    writeGuestU32(0x105d67c0u, 0x00000010u);
    writeGuestU32(0x105d67bcu, 0x00000000u);
    writeGuestU32(0x105d67b8u, 0x04303408u);
    writeGuestU32(0x105d67b0u, 0x104450b8u);
    writeGuestU32(0x105d67acu, 0x104450a0u);
    registerHkClass(0x105d67c4u, 0x104450d0u, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104465b0u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d6808u, 0x00000010u);
    writeGuestU32(0x105d6800u, 0x04303424u);
    writeGuestU32(0x105d67f8u, 0x104450e8u);
    writeGuestU32(0x105d6804u, 0x00000000u);
    writeGuestU32(0x105d67fcu, 0x0430340cu);
    writeGuestU32(0x105d67f4u, 0x104450d0u);
    registerHkClass(0x105d680cu, 0x10445100u, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104465f8u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6850u, 0x00000010u);
    writeGuestU32(0x105d683cu, 0x10445100u);
    writeGuestU32(0x105d6848u, 0x04303440u);
    writeGuestU32(0x105d6840u, 0x10445120u);
    writeGuestU32(0x105d6844u, 0x04303428u);
    writeGuestU32(0x105d684cu, 0x00000000u);
    registerHkClass(0x105d6854u, 0x10445140u, 0x105d69bcu, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10446670u, 0x00000009u, 0x10445c14u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d6884u, 0x10445140u);
    writeGuestU32(0x105d6894u, 0x00000000u);
    writeGuestU32(0x105d6898u, 0x00000020u);
    writeGuestU32(0x105d6890u, 0x0430345cu);
    writeGuestU32(0x105d6888u, 0x1044515cu);
    writeGuestU32(0x105d688cu, 0x04303444u);
    registerHkClass(0x105d689cu, 0x10445178u, 0x105d69bcu, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10446748u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 rd0 = readGuestU32(0x104841bcu);
    writeGuestU32(0x104841c8u, rd0);
    writeGuestU32(0x105d68d4u, 0x04303460u);
    writeGuestU32(0x105d68ccu, 0x10445178u);
    writeGuestU32(0x105d68d8u, 0x043034acu);
    writeGuestU32(0x105d68e0u, 0x00000020u);
    writeGuestU32(0x105d68d0u, 0x10445194u);
    writeGuestU32(0x105d68dcu, 0x00000000u);
    registerHkClass(0x105d68e4u, 0x104451b0u, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104841c0u, 0x00000006u, 0x10445994u, 0x00000000u,
                    0x00000000u, 0x00000005u);
    writeGuestU32(0x105d6928u, 0x00000010u);
    writeGuestU32(0x105d6918u, 0x104451ccu);
    writeGuestU32(0x105d6920u, 0x043034fcu);
    writeGuestU32(0x105d6914u, 0x104451b0u);
    writeGuestU32(0x105d691cu, 0x043034b0u);
    writeGuestU32(0x105d6924u, 0x00000000u);
    registerHkClass(0x105d692cu, 0x104451ecu, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10446808u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd1 = readGuestU32(0x104841b4u);
    writeGuestU32(0x105d6970u, 0x00000010u);
    writeGuestU32(0x105d6968u, 0x04303518u);
    writeGuestU32(0x105d6964u, 0x04303500u);
    writeGuestU32(0x105d696cu, 0x00000000u);
    writeGuestU32(0x105d6960u, 0x10445208u);
    writeGuestU32(0x104842a0u, rd1);
    writeGuestU32(0x105d695cu, 0x104451ecu);
    registerHkClass(0x105d6974u, 0x10445224u, 0x105d69bcu, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x10445bc4u, 0x00000001u, 0x10484250u, 0x0000000au, 0x10445c40u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d69b0u, 0x04303568u);
    const u32 rd2 = readGuestU32(0x104841b8u);
    writeGuestU32(0x105d69a4u, 0x10445224u);
    writeGuestU32(0x10484348u, rd2);
    writeGuestU32(0x105d69b8u, 0x00000020u);
    writeGuestU32(0x105d69a8u, 0x10445240u);
    writeGuestU32(0x105d69acu, 0x0430351cu);
    writeGuestU32(0x105d69b4u, 0x00000000u);
    registerHkClass(0x105d69bcu, 0x1044525cu, 0x00000000u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x10445bd8u, 0x00000003u, 0x10484340u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d69fcu, 0x00000000u);
    writeGuestU32(0x105d69ecu, 0x1044525cu);
    writeGuestU32(0x105d69f4u, 0x0430356cu);
    writeGuestU32(0x105d6a00u, 0x00000002u);
    writeGuestU32(0x105d69f8u, 0x04303584u);
    writeGuestU32(0x105d69f0u, 0x10445270u);
    registerHkClass(0x105d6a04u, 0x10445284u, 0x105d69bcu, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104469d8u, 0x00000005u, 0x10445c74u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d6a34u, 0x10445284u);
    writeGuestU32(0x105d6a3cu, 0x04303588u);
    writeGuestU32(0x105d6a38u, 0x104452a4u);
    writeGuestU32(0x105d6a40u, 0x043035a0u);
    writeGuestU32(0x105d6a48u, 0x00000060u);
    writeGuestU32(0x105d6a44u, 0x00000000u);
    registerHkClass(0x105d6a4cu, 0x104452c4u, 0x105d69bcu, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10446a50u, 0x00000005u, 0x10445c98u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d6a88u, 0x043035bcu);
    writeGuestU32(0x105d6a84u, 0x043035a4u);
    writeGuestU32(0x105d6a7cu, 0x104452c4u);
    writeGuestU32(0x105d6a8cu, 0x00000000u);
    writeGuestU32(0x105d6a90u, 0x00000060u);
    writeGuestU32(0x105d6a80u, 0x104452e4u);
    registerHkClass(0x105d6a94u, 0x10445304u, 0x105d69bcu, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10446ac8u, 0x0000000du, 0x10445cbcu, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6ad4u, 0x00000000u);
    writeGuestU32(0x105d6ac8u, 0x10445328u);
    writeGuestU32(0x105d6ac4u, 0x10445304u);
    writeGuestU32(0x105d6accu, 0x043035c0u);
    writeGuestU32(0x105d6ad0u, 0x043035d8u);
    writeGuestU32(0x105d6ad8u, 0x00000030u);
    registerHkClass(0x105d6adcu, 0x1044534cu, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104458a4u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6b20u, 0x00000010u);
    writeGuestU32(0x105d6b18u, 0x043035f4u);
    writeGuestU32(0x105d6b0cu, 0x1044534cu);
    writeGuestU32(0x105d6b1cu, 0x00000000u);
    writeGuestU32(0x105d6b14u, 0x043035dcu);
    writeGuestU32(0x105d6b10u, 0x10445364u);
    registerHkClass(0x105d6b24u, 0x1044537cu, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10446c00u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6b58u, 0x1044539cu);
    writeGuestU32(0x105d6b60u, 0x04303610u);
    writeGuestU32(0x105d6b68u, 0x00000010u);
    writeGuestU32(0x105d6b64u, 0x00000000u);
    writeGuestU32(0x105d6b5cu, 0x043035f8u);
    writeGuestU32(0x105d6b54u, 0x1044537cu);
    registerHkClass(0x105d6b6cu, 0x104453bcu, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10446c60u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6bacu, 0x00000000u);
    writeGuestU32(0x105d6ba0u, 0x104453d8u);
    writeGuestU32(0x105d6ba8u, 0x0430362cu);
    writeGuestU32(0x105d6ba4u, 0x04303614u);
    writeGuestU32(0x105d6bb0u, 0x00000010u);
    writeGuestU32(0x105d6b9cu, 0x104453bcu);
    registerHkClass(0x105d6bb4u, 0x104453f4u, 0x105d69bcu, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10446cc0u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d6bf8u, 0x00000020u);
    writeGuestU32(0x105d6be8u, 0x10445410u);
    writeGuestU32(0x105d6bf0u, 0x04303678u);
    writeGuestU32(0x105d6be4u, 0x104453f4u);
    writeGuestU32(0x105d6becu, 0x04303630u);
    writeGuestU32(0x105d6bf4u, 0x00000000u);
    registerHkClass(0x105d6bfcu, 0x1044542cu, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10446d68u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6c3cu, 0x00000000u);
    writeGuestU32(0x105d6c38u, 0x04303694u);
    writeGuestU32(0x105d6c30u, 0x10445448u);
    writeGuestU32(0x105d6c2cu, 0x1044542cu);
    writeGuestU32(0x105d6c34u, 0x0430367cu);
    writeGuestU32(0x105d6c40u, 0x00000010u);
    registerHkClass(0x105d6c44u, 0x10445464u, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104458d4u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6c7cu, 0x04303698u);
    writeGuestU32(0x105d6c80u, 0x043036b0u);
    writeGuestU32(0x105d6c88u, 0x00000010u);
    writeGuestU32(0x105d6c74u, 0x10445464u);
    writeGuestU32(0x105d6c84u, 0x00000000u);
    writeGuestU32(0x105d6c78u, 0x10445484u);
    registerHkClass(0x105d6c8cu, 0x104454a8u, 0x105d69bcu, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10446dc8u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6cd0u, 0x00000040u);
    writeGuestU32(0x105d6cbcu, 0x104454a8u);
    writeGuestU32(0x105d6cc8u, 0x043036ccu);
    writeGuestU32(0x105d6cc4u, 0x043036b4u);
    writeGuestU32(0x105d6cccu, 0x00000000u);
    writeGuestU32(0x105d6cc0u, 0x104454c0u);
    registerHkClass(0x105d6cd4u, 0x104454dcu, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10446e28u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6d04u, 0x104454dcu);
    writeGuestU32(0x105d6d14u, 0x00000000u);
    writeGuestU32(0x105d6d08u, 0x104454fcu);
    writeGuestU32(0x105d6d0cu, 0x043036d0u);
    writeGuestU32(0x105d6d18u, 0x00000010u);
    writeGuestU32(0x105d6d10u, 0x043036e8u);
    registerHkClass(0x105d6d1cu, 0x1044551cu, 0x105d69bcu, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10446eb8u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d6d58u, 0x04303734u);
    writeGuestU32(0x105d6d54u, 0x043036ecu);
    writeGuestU32(0x105d6d50u, 0x1044553cu);
    writeGuestU32(0x105d6d60u, 0x00000050u);
    writeGuestU32(0x105d6d5cu, 0x00000000u);
    writeGuestU32(0x105d6d4cu, 0x1044551cu);
    registerHkClass(0x105d6d64u, 0x1044555cu, 0x105d69bcu, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10445904u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6da4u, 0x00000000u);
    writeGuestU32(0x105d6d9cu, 0x04303738u);
    writeGuestU32(0x105d6d98u, 0x10445580u);
    writeGuestU32(0x105d6da0u, 0x04303750u);
    writeGuestU32(0x105d6d94u, 0x1044555cu);
    writeGuestU32(0x105d6da8u, 0x00000070u);
    registerHkClass(0x105d6dacu, 0x104455a4u, 0x105d69bcu, 0x00000090u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10445934u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6df0u, 0x00000090u);
    writeGuestU32(0x105d6de8u, 0x0430376cu);
    writeGuestU32(0x105d6ddcu, 0x104455a4u);
    writeGuestU32(0x105d6de4u, 0x04303754u);
    writeGuestU32(0x105d6decu, 0x00000000u);
    writeGuestU32(0x105d6de0u, 0x104455c8u);
    registerHkClass(0x105d6df4u, 0x104455f0u, 0x105d69bcu, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10445964u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6e30u, 0x04303788u);
    writeGuestU32(0x105d6e2cu, 0x04303770u);
    writeGuestU32(0x105d6e34u, 0x00000000u);
    writeGuestU32(0x105d6e24u, 0x104455f0u);
    writeGuestU32(0x105d6e38u, 0x00000030u);
    writeGuestU32(0x105d6e28u, 0x10445618u);
    registerHkClass(0x105d6e3cu, 0x10445640u, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10446f30u, 0x00000005u, 0x104459b4u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    writeGuestU32(0x105d6e70u, 0x1044565cu);
    writeGuestU32(0x105d6e74u, 0x0430378cu);
    writeGuestU32(0x105d6e6cu, 0x10445640u);
    writeGuestU32(0x105d6e78u, 0x043037a4u);
    writeGuestU32(0x105d6e80u, 0x00000010u);
    writeGuestU32(0x105d6e7cu, 0x00000000u);
    registerHkClass(0x105d6e84u, 0x10445678u, 0x105d69bcu, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10446fa8u, 0x00000004u, 0x104459d4u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105d6ec4u, 0x00000000u);
    writeGuestU32(0x105d6eb8u, 0x10445698u);
    writeGuestU32(0x105d6eb4u, 0x10445678u);
    writeGuestU32(0x105d6ebcu, 0x043037a8u);
    writeGuestU32(0x105d6ec8u, 0x00000020u);
    writeGuestU32(0x105d6ec0u, 0x043037c0u);
    registerHkClass(0x105d6eccu, 0x104456b8u, 0x105d69bcu, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10447008u, 0x00000008u, 0x104459ecu, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d6f0cu, 0x00000000u);
    writeGuestU32(0x105d6f08u, 0x043037dcu);
    writeGuestU32(0x105d6f00u, 0x104456d4u);
    writeGuestU32(0x105d6f04u, 0x043037c4u);
    writeGuestU32(0x105d6efcu, 0x104456b8u);
    writeGuestU32(0x105d6f10u, 0x00000020u);
    registerHkClass(0x105d6f14u, 0x104456f4u, 0x00000000u, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104470c8u, 0x0000000bu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6f50u, 0x043037e4u);
    writeGuestU32(0x105d6f48u, 0x10445718u);
    writeGuestU32(0x105d6f44u, 0x104456f4u);
    writeGuestU32(0x105d6f4cu, 0x043037e0u);
    writeGuestU32(0x105d6f54u, 0x00000000u);
    writeGuestU32(0x105d6f58u, 0x0000002cu);
    registerHkClass(0x105d6f5cu, 0x10445740u, 0x105d69bcu, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104471d0u, 0x0000000au, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6f9cu, 0x00000000u);
    writeGuestU32(0x105d6f94u, 0x043037e8u);
    writeGuestU32(0x105d6f90u, 0x10445760u);
    writeGuestU32(0x105d6f8cu, 0x10445740u);
    writeGuestU32(0x105d6fa0u, 0x00000030u);
    writeGuestU32(0x105d6f98u, 0x04303850u);
}

[[maybe_unused]] void initHkType_043051d4() {
    registerHkClass(0x105d7124u, 0x10447b70u, 0x00000000u, 0x000000c0u, 0x00000000u, 0x00000000u,
                    0x10447c14u, 0x00000001u, 0x10447c60u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d7154u, 0x10447b70u);
    writeGuestU32(0x105d715cu, 0x0430505cu);
    writeGuestU32(0x105d7164u, 0x00000000u);
    writeGuestU32(0x105d7160u, 0x043050dcu);
    writeGuestU32(0x105d7158u, 0x10447b8cu);
    writeGuestU32(0x105d7168u, 0x000000c0u);
    registerHkClass(0x105d716cu, 0x10447bacu, 0x105d6fa4u, 0x000000d0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10447bfcu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10406e70u);
    writeGuestU32(0x105d71a4u, 0x043050e0u);
    writeGuestU32(0x105d71a0u, 0x10447bc4u);
    writeGuestU32(0x105d71b0u, 0x000000d0u);
    writeGuestU32(0x105d719cu, 0x10447bacu);
    writeGuestU32(0x105d71acu, res0);
    writeGuestU32(0x105d71a8u, 0x043051c0u);
}

[[maybe_unused]] void initHkType_04305824() {
    registerHkClass(0x105d7274u, 0x10447f78u, 0x00000000u, 0x00000110u, 0x00000000u, 0x00000000u,
                    0x1044804cu, 0x00000001u, 0x104480e4u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d72a4u, 0x10447f78u);
    writeGuestU32(0x105d72acu, 0x04305774u);
    writeGuestU32(0x105d72b4u, 0x00000000u);
    writeGuestU32(0x105d72b0u, 0x043057a8u);
    writeGuestU32(0x105d72a8u, 0x10447f9cu);
    writeGuestU32(0x105d72b8u, 0x00000110u);
    registerHkClass(0x105d72bcu, 0x10447fc4u, 0x105d6fa4u, 0x00000120u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10448034u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10406fc4u);
    writeGuestU32(0x105d72f4u, 0x043057acu);
    writeGuestU32(0x105d72f0u, 0x10447fe4u);
    writeGuestU32(0x105d7300u, 0x00000120u);
    writeGuestU32(0x105d72ecu, 0x10447fc4u);
    writeGuestU32(0x105d72fcu, res0);
    writeGuestU32(0x105d72f8u, 0x04305810u);
}

[[maybe_unused]] void initHkType_04306f58() {
    registerHkClass(0x105d76dcu, 0x10448f00u, 0x00000000u, 0x00000170u, 0x00000000u, 0x00000000u,
                    0x10448ff0u, 0x00000001u, 0x104490e0u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d770cu, 0x10448f00u);
    writeGuestU32(0x105d771cu, 0x00000000u);
    writeGuestU32(0x105d7718u, 0x04306ea8u);
    writeGuestU32(0x105d7714u, 0x04306e74u);
    writeGuestU32(0x105d7710u, 0x10448f20u);
    writeGuestU32(0x105d7720u, 0x00000170u);
    registerHkClass(0x105d7724u, 0x10448f44u, 0x105d6fa4u, 0x00000180u, 0x00000000u, 0x00000000u,
                    0x10448fdcu, 0x00000001u, 0x10448fc4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10407504u);
    writeGuestU32(0x105d775cu, 0x04306eacu);
    writeGuestU32(0x105d7758u, 0x10448f60u);
    writeGuestU32(0x105d7768u, 0x00000180u);
    writeGuestU32(0x105d7754u, 0x10448f44u);
    writeGuestU32(0x105d7764u, res0);
    writeGuestU32(0x105d7760u, 0x04306f44u);
}

[[maybe_unused]] void initHkType_04307cb0() {
    registerHkClass(0x105d78d4u, 0x10449810u, 0x00000000u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104498e0u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d7904u, 0x10449810u);
    writeGuestU32(0x105d790cu, 0x04307b80u);
    writeGuestU32(0x105d7908u, 0x10449834u);
    writeGuestU32(0x105d7918u, 0x00000060u);
    writeGuestU32(0x105d7910u, 0x04307bdcu);
    writeGuestU32(0x105d7914u, 0x00000000u);
    registerHkClass(0x105d791cu, 0x1044985cu, 0x105d6fa4u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104498b4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104497e0u);
    writeGuestU32(0x105d7954u, 0x04307be0u);
    writeGuestU32(0x105d7950u, 0x1044987cu);
    writeGuestU32(0x105d7960u, 0x00000070u);
    writeGuestU32(0x105d794cu, 0x1044985cu);
    writeGuestU32(0x105d795cu, res0);
    writeGuestU32(0x105d7958u, 0x04307c9cu);
}

[[maybe_unused]] void initHkType_0430f4dc() {
    registerHkClass(0x105d7b44u, 0x1044a574u, 0x00000000u, 0x00000064u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044a89cu, 0x0000000au, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d7b74u, 0x1044a574u);
    writeGuestU32(0x105d7b84u, 0x00000000u);
    writeGuestU32(0x105d7b78u, 0x1044a5a4u);
    writeGuestU32(0x105d7b88u, 0x00000064u);
    writeGuestU32(0x105d7b7cu, 0x00000000u);
    writeGuestU32(0x105d7b80u, 0x0430f458u);
    registerHkClass(0x105d7b8cu, 0x1044a5d4u, 0x105bacb4u, 0x000000d8u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044a98cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x1044a6e8u);
    writeGuestU32(0x105d7bbcu, 0x1044a5d4u);
    writeGuestU32(0x105d7bccu, res0);
    writeGuestU32(0x105d7bc8u, 0x0430f4b8u);
    writeGuestU32(0x105d7bc4u, 0x0430f45cu);
    writeGuestU32(0x105d7bd0u, 0x000000d8u);
    writeGuestU32(0x105d7bc0u, 0x1044a5f4u);
    registerHkClass(0x105d7bd4u, 0x1044a614u, 0x00000000u, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044a9d4u, 0x00000009u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d7c14u, 0x00000000u);
    writeGuestU32(0x105d7c0cu, 0x0430f4ccu);
    writeGuestU32(0x105d7c04u, 0x1044a614u);
    writeGuestU32(0x105d7c10u, 0x0430f4d0u);
    writeGuestU32(0x105d7c08u, 0x1044a638u);
    writeGuestU32(0x105d7c18u, 0x00000024u);
    registerHkClass(0x105d7c1cu, 0x1044a660u, 0x00000000u, 0x00000048u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044a6f8u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d7c4cu, 0x1044a660u);
    writeGuestU32(0x105d7c50u, 0x1044a67cu);
    writeGuestU32(0x105d7c5cu, 0x00000000u);
    writeGuestU32(0x105d7c54u, 0x0430f4d4u);
    writeGuestU32(0x105d7c60u, 0x00000048u);
    writeGuestU32(0x105d7c58u, 0x0430f4d8u);
}

[[maybe_unused]] void initHkType_0430fa6c() {
    writeGuestU8(0x105d7cdcu, static_cast<u8>(0x01u));
    registerHkClass(0x105d7cacu, 0x1044ab40u, 0x105bacb4u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044aba8u, 0x00000004u, 0x1044ab6cu, 0x1044ab4cu,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0430fd1c() {
    writeGuestU8(0x10484460u, static_cast<u8>(0x00u));
    writeGuestU8(0x105d7dd1u, static_cast<u8>(0x03u));
    writeGuestU8(0x105d7dd0u, static_cast<u8>(0x04u));
    writeGuestU8(0x10484450u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484452u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484465u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484464u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484474u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484475u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484466u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484476u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484462u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484451u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484461u, static_cast<u8>(0x00u));
    registerHkClass(0x105d7da0u, 0x1044ae90u, 0x105d7cacu, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044aed4u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0431026c() {
    registerHkClass(0x105d7ec4u, 0x1044b188u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044b2acu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d7ef8u, 0x1044b1bcu);
    writeGuestU32(0x105d7f08u, 0x00000004u);
    writeGuestU32(0x105d7efcu, 0x00000000u);
    writeGuestU32(0x105d7f00u, 0x04310220u);
    writeGuestU32(0x105d7ef4u, 0x1044b188u);
    writeGuestU32(0x105d7f04u, 0x00000000u);
    registerHkClass(0x105d7f0cu, 0x1044b1f4u, 0x105bacb4u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044b2dcu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1044b30cu);
    writeGuestU32(0x105d7f3cu, 0x1044b1f4u);
    writeGuestU32(0x105d7f44u, 0x04310224u);
    writeGuestU32(0x105d7f4cu, res0);
    writeGuestU32(0x105d7f50u, 0x00000020u);
    writeGuestU32(0x105d7f40u, 0x1044b21cu);
    writeGuestU32(0x105d7f48u, 0x04310258u);
    registerHkClass(0x105d7f54u, 0x1044b248u, 0x105d7e94u, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044b27cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04311910() {
    registerHkClass(0x105d8284u, 0x1044b840u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044b958u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d82b4u, 0x1044b840u);
    writeGuestU32(0x105d82c0u, 0x04311798u);
    writeGuestU32(0x105d82c8u, 0x00000010u);
    writeGuestU32(0x105d82b8u, 0x1044b870u);
    writeGuestU32(0x105d82c4u, 0x00000000u);
    writeGuestU32(0x105d82bcu, 0x00000000u);
    registerHkClass(0x105d82ccu, 0x1044b8a0u, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044b9b8u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d8304u, 0x0431179cu);
    writeGuestU32(0x105d8300u, 0x1044b8c0u);
    writeGuestU32(0x105d8310u, 0x00000040u);
    writeGuestU32(0x105d82fcu, 0x1044b8a0u);
    writeGuestU32(0x105d830cu, 0x00000000u);
    writeGuestU32(0x105d8308u, 0x043117d0u);
}

[[maybe_unused]] void initHkType_04311e14() {
    registerHkClass(0x105d83a4u, 0x1044baecu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044bbf0u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d83d4u, 0x1044baecu);
    writeGuestU32(0x105d83e4u, 0x00000000u);
    writeGuestU32(0x105d83d8u, 0x1044bb20u);
    writeGuestU32(0x105d83e8u, 0x0000000cu);
    writeGuestU32(0x105d83dcu, 0x00000000u);
    writeGuestU32(0x105d83e0u, 0x04311c64u);
    registerHkClass(0x105d83ecu, 0x1044bb58u, 0x105d3e08u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044bb98u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1040c18cu);
    writeGuestU32(0x105d8424u, 0x04311c68u);
    writeGuestU32(0x105d8420u, 0x1044bb70u);
    writeGuestU32(0x105d8430u, 0x00000040u);
    writeGuestU32(0x105d841cu, 0x1044bb58u);
    writeGuestU32(0x105d842cu, res0);
    writeGuestU32(0x105d8428u, 0x04311e00u);
}

[[maybe_unused]] void initHkType_04312228() {
    registerHkClass(0x105d84acu, 0x1044be84u, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044bfc8u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d84dcu, 0x1044be84u);
    writeGuestU32(0x105d84ecu, 0x00000000u);
    writeGuestU32(0x105d84e0u, 0x1044bea8u);
    writeGuestU32(0x105d84f0u, 0x00000050u);
    writeGuestU32(0x105d84e4u, 0x00000000u);
    writeGuestU32(0x105d84e8u, 0x043121dcu);
    registerHkClass(0x105d84f4u, 0x1044bed0u, 0x105d805cu, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044c058u, 0x00000009u, 0x1044bf28u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1044f2e8u);
    writeGuestU32(0x105d8538u, 0x00000050u);
    writeGuestU32(0x105d8528u, 0x1044bee4u);
    writeGuestU32(0x105d8534u, res0);
    writeGuestU32(0x105d8530u, 0x04312214u);
    writeGuestU32(0x105d852cu, 0x043121e0u);
    writeGuestU32(0x105d8524u, 0x1044bed0u);
}

[[maybe_unused]] void initHkType_043128d8() {
    registerHkClass(0x105d8644u, 0x1044c39cu, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044c44cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000001u, 0x00000000u);
    writeGuestU32(0x105d8674u, 0x1044c39cu);
    writeGuestU32(0x105d8684u, 0x00000000u);
    writeGuestU32(0x105d8678u, 0x1044c3c4u);
    writeGuestU32(0x105d8688u, 0x00000004u);
    writeGuestU32(0x105d867cu, 0x00000000u);
    writeGuestU32(0x105d8680u, 0x043126f4u);
    registerHkClass(0x105d868cu, 0x1044c3ecu, 0x105d8584u, 0x00000160u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044c41cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1044f530u);
    writeGuestU32(0x105d86c4u, 0x043126f8u);
    writeGuestU32(0x105d86c0u, 0x1044c404u);
    writeGuestU32(0x105d86d0u, 0x00000160u);
    writeGuestU32(0x105d86bcu, 0x1044c3ecu);
    writeGuestU32(0x105d86ccu, res0);
    writeGuestU32(0x105d86c8u, 0x043128c4u);
}

[[maybe_unused]] void initHkType_04312d70() {
    registerHkClass(0x105d8764u, 0x1044c6a8u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044c778u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d8794u, 0x1044c6a8u);
    writeGuestU32(0x105d87a4u, 0x00000000u);
    writeGuestU32(0x105d8798u, 0x1044c6d0u);
    writeGuestU32(0x105d87a8u, 0x00000030u);
    writeGuestU32(0x105d879cu, 0x00000000u);
    writeGuestU32(0x105d87a0u, 0x04312d24u);
    registerHkClass(0x105d87acu, 0x1044c6fcu, 0x105d805cu, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044c7c0u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1044f680u);
    writeGuestU32(0x105d87e4u, 0x04312d28u);
    writeGuestU32(0x105d87e0u, 0x1044c714u);
    writeGuestU32(0x105d87f0u, 0x00000040u);
    writeGuestU32(0x105d87dcu, 0x1044c6fcu);
    writeGuestU32(0x105d87ecu, res0);
    writeGuestU32(0x105d87e8u, 0x04312d5cu);
}

[[maybe_unused]] void initHkType_04313300() {
    writeGuestU8(0x105d886cu, static_cast<u8>(0x04u));
    registerHkClass(0x105d883cu, 0x1044ca70u, 0x105d7cacu, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044ca98u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0431aa3c() {
    registerHkClass(0x105d8a34u, 0x1044f758u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044f9ccu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d8a64u, 0x1044f758u);
    writeGuestU32(0x105d8a70u, 0x0431a684u);
    writeGuestU32(0x105d8a78u, 0x00000008u);
    writeGuestU32(0x105d8a68u, 0x1044f790u);
    writeGuestU32(0x105d8a74u, 0x00000000u);
    writeGuestU32(0x105d8a6cu, 0x00000000u);
    registerHkClass(0x105d8a7cu, 0x1044f7d0u, 0x105d3894u, 0x00000090u, 0x00000000u, 0x00000000u,
                    0x1044f8ecu, 0x00000001u, 0x1044f984u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d8aacu, 0x1044f7d0u);
    writeGuestU32(0x105d8ac0u, 0x00000090u);
    writeGuestU32(0x105d8ab0u, 0x1044f844u);
    writeGuestU32(0x105d8ab4u, 0x0431a688u);
    writeGuestU32(0x105d8abcu, 0x00000000u);
    writeGuestU32(0x105d8ab8u, 0x0431a6bcu);
}

[[maybe_unused]] void initHkType_0431af88() {
    registerHkClass(0x105d8ac4u, 0x1044fa14u, 0x105d8a7cu, 0x00000090u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d8af4u, 0x1044fa14u);
    writeGuestU32(0x105d8afcu, 0x0431ab88u);
    writeGuestU32(0x105d8af8u, 0x1044fa34u);
    writeGuestU32(0x105d8b00u, 0x0431abfcu);
    writeGuestU32(0x105d8b08u, 0x00000090u);
    writeGuestU32(0x105d8b04u, 0x00000000u);
    registerHkClass(0x105d8b0cu, 0x1044fa54u, 0x105d8a34u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d8b44u, 0x00000000u);
    writeGuestU32(0x105d8b50u, 0x00000008u);
    writeGuestU32(0x105d8b40u, 0x1044fa78u);
    writeGuestU32(0x105d8b3cu, 0x1044fa54u);
    writeGuestU32(0x105d8b48u, 0x0431af84u);
    writeGuestU32(0x105d8b4cu, 0x00000000u);
}

[[maybe_unused]] void initHkType_0431dec8() {
    registerHkClass(0x105d8cdcu, 0x10450134u, 0x00000000u, 0x00000100u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104501d8u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d8d0cu, 0x10450134u);
    writeGuestU32(0x105d8d18u, 0x0431de84u);
    writeGuestU32(0x105d8d14u, 0x00000000u);
    writeGuestU32(0x105d8d20u, 0x00000100u);
    writeGuestU32(0x105d8d10u, 0x1045014cu);
    writeGuestU32(0x105d8d1cu, 0x00000000u);
    registerHkClass(0x105d8d24u, 0x10450168u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104501a8u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d8d54u, 0x10450168u);
    writeGuestU32(0x105d8d68u, 0x00000008u);
    writeGuestU32(0x105d8d58u, 0x1045017cu);
    writeGuestU32(0x105d8d5cu, 0x0431de8cu);
    writeGuestU32(0x105d8d64u, 0x00000000u);
    writeGuestU32(0x105d8d60u, 0x0431dec0u);
}

[[maybe_unused]] void initHkType_04326e44() {
    writeGuestU8(0x10484ba4u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484b96u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484ba6u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484ba5u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484b94u, static_cast<u8>(0x01u));
    writeGuestU8(0x105d8f50u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484b95u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484be2u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484be0u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484bd0u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484be1u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480012u, static_cast<u8>(0x00u));
    writeGuestU32(0x105d8f3cu, 0x00000064u);
    writeGuestU32(0x105d8f34u, 0x00000064u);
    writeGuestU32(0x105d8f30u, 0x00000000u);
    writeGuestU32(0x105d8f38u, 0x00000000u);
    writeGuestU8(0x10480012u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484bd2u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484bd1u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484bf6u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484be6u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484bf4u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484bf5u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484be5u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484be4u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480012u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x105d8f51u, static_cast<u8>(0x04u));
    registerHkClass(0x105d8ea8u, 0x104507e4u, 0x105d932cu, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104509fcu, 0x00000007u, 0x104508b0u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10454e74u);
    writeGuestU32(0x105d8ee0u, 0x04326ba0u);
    writeGuestU32(0x105d8edcu, 0x104507f0u);
    writeGuestU32(0x105d8eecu, 0x00000060u);
    writeGuestU32(0x105d8ed8u, 0x104507e4u);
    writeGuestU32(0x105d8ee8u, res0);
    writeGuestU32(0x105d8ee4u, 0x04326e30u);
}

[[maybe_unused]] void initHkType_043272c0() {
    writeGuestU8(0x10484c22u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c21u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484c1eu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c0eu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c0du, static_cast<u8>(0x01u));
    writeGuestU8(0x10484c1cu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c0cu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c6du, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c32u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c20u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c6cu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c5eu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c5au, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c46u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c5du, static_cast<u8>(0x01u));
    writeGuestU8(0x10480012u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c5cu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c30u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c36u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c59u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c1du, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c31u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c44u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484c35u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484c45u, static_cast<u8>(0x00u));
    writeGuestU32(0x105d9034u, 0x00000000u);
    writeGuestU32(0x105d9038u, 0x00000014u);
    writeGuestU32(0x105d9040u, 0x00000014u);
    writeGuestU8(0x10484c58u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c4au, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c48u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c49u, static_cast<u8>(0x01u));
    writeGuestU32(0x105d903cu, 0x00000000u);
    writeGuestU8(0x10484c34u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c6eu, static_cast<u8>(0x00u));
    writeGuestU32(0x105d9098u, 0x00000032u);
    writeGuestU32(0x105d9094u, 0x00000000u);
    writeGuestU32(0x105d90a0u, 0x00000032u);
    writeGuestU32(0x105d909cu, 0x00000000u);
    registerHkClass(0x105d8f9cu, 0x10450b5cu, 0x105d8f54u, 0x00000090u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10451054u, 0x00000013u, 0x1045121cu, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x10450de4u);
    writeGuestU32(0x105d8fd4u, 0x04327250u);
    writeGuestU32(0x105d8fd0u, 0x10450b74u);
    writeGuestU32(0x105d8fe0u, 0x00000090u);
    writeGuestU32(0x105d8fccu, 0x10450b5cu);
    writeGuestU32(0x105d8fdcu, res0);
    writeGuestU32(0x105d8fd8u, 0x043272acu);
}

[[maybe_unused]] void initHkType_04327700() {
    writeGuestU8(0x10484c86u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c85u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484c84u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c94u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484cc2u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484caeu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484cbcu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484cbdu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484cadu, static_cast<u8>(0x01u));
    writeGuestU8(0x10484cbeu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484cc1u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484cd0u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c95u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c96u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484cd1u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484cd2u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484cc0u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484ca9u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484caau, static_cast<u8>(0x00u));
    writeGuestU8(0x10484ca8u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c9au, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c98u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480012u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484cacu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484c99u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480012u, static_cast<u8>(0x00u));
    registerHkClass(0x105d90a4u, 0x10452228u, 0x105d8f54u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104526e8u, 0x00000010u, 0x10452868u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10452460u);
    writeGuestU32(0x105d90dcu, 0x04327690u);
    writeGuestU32(0x105d90d8u, 0x10452244u);
    writeGuestU32(0x105d90e8u, 0x00000070u);
    writeGuestU32(0x105d90d4u, 0x10452228u);
    writeGuestU32(0x105d90e4u, res0);
    writeGuestU32(0x105d90e0u, 0x043276ecu);
}

[[maybe_unused]] void initHkType_043282a4() {
    registerHkClass(0x105d9254u, 0x10452e20u, 0x105bacb4u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104530e8u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x10452f78u);
    writeGuestU32(0x105d9284u, 0x10452e20u);
    writeGuestU32(0x105d9294u, res0);
    writeGuestU32(0x105d9298u, 0x00000050u);
    writeGuestU32(0x105d928cu, 0x043280c4u);
    writeGuestU32(0x105d9290u, 0x04328120u);
    writeGuestU32(0x105d9288u, 0x10452e40u);
    registerHkClass(0x105d929cu, 0x10452e64u, 0x105bacb4u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10452f88u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x10452fb8u);
    writeGuestU32(0x105d92dcu, res1);
    writeGuestU32(0x105d92d4u, 0x04328134u);
    writeGuestU32(0x105d92d8u, 0x043281c0u);
    writeGuestU32(0x105d92d0u, 0x10452e88u);
    writeGuestU32(0x105d92e0u, 0x00000018u);
    writeGuestU32(0x105d92ccu, 0x10452e64u);
    registerHkClass(0x105d92e4u, 0x10452eb0u, 0x105bacb4u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10452fc8u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res2 = finishHkTypeInfo(0x10452ff8u);
    writeGuestU32(0x105d931cu, 0x043281d4u);
    writeGuestU32(0x105d9318u, 0x10452ec8u);
    writeGuestU32(0x105d9328u, 0x00000020u);
    writeGuestU32(0x105d9314u, 0x10452eb0u);
    writeGuestU32(0x105d9324u, res2);
    writeGuestU32(0x105d9320u, 0x04328290u);
}

[[maybe_unused]] void initHkType_04328fa8() {
    const u32 rd0 = readGuestU32(0x10484cfcu);
    writeGuestU8(0x10484d26u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484d15u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484d25u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484d11u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484d14u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484d16u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484d24u, static_cast<u8>(0x00u));
    writeGuestU32(0x10484d60u, rd0);
    writeGuestU8(0x10484d10u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484d01u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484d00u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484d12u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484d02u, static_cast<u8>(0x00u));
    registerHkClass(0x105d932cu, 0x104531b4u, 0x105bacb4u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x10453270u, 0x00000002u, 0x10484d28u, 0x00000004u, 0x10453298u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10453138u);
    writeGuestU32(0x105d9364u, 0x04328e78u);
    writeGuestU32(0x105d9360u, 0x104531c8u);
    writeGuestU32(0x105d9370u, 0x00000020u);
    writeGuestU32(0x105d935cu, 0x104531b4u);
    writeGuestU32(0x105d936cu, res1);
    writeGuestU32(0x105d9368u, 0x04328f94u);
}

[[maybe_unused]] void initHkType_043292a8() {
    writeGuestU8(0x10484d89u, static_cast<u8>(0x01u));
    writeGuestU32(0x105d93c8u, 0x000003e8u);
    writeGuestU8(0x10484d98u, static_cast<u8>(0x00u));
    writeGuestU32(0x105d93c0u, 0x000003e8u);
    writeGuestU8(0x10484d9du, static_cast<u8>(0x01u));
    writeGuestU8(0x10484d9cu, static_cast<u8>(0x01u));
    writeGuestU8(0x10484daeu, static_cast<u8>(0x00u));
    writeGuestU32(0x105d93c4u, 0x00000000u);
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484dadu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484d9eu, static_cast<u8>(0x00u));
    writeGuestU32(0x105d93bcu, 0x00000000u);
    writeGuestU8(0x10484d8au, static_cast<u8>(0x00u));
    writeGuestU8(0x105d942cu, static_cast<u8>(0x01u));
    writeGuestU8(0x10484d9au, static_cast<u8>(0x00u));
    writeGuestU8(0x10484d88u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484d99u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480012u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480012u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484dacu, static_cast<u8>(0x00u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484dfeu, static_cast<u8>(0x01u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480012u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484dfdu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484decu, static_cast<u8>(0x01u));
    writeGuestU8(0x105d942eu, static_cast<u8>(0x04u));
    writeGuestU8(0x105d942du, static_cast<u8>(0x04u));
    writeGuestU8(0x10484deeu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484dedu, static_cast<u8>(0x01u));
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480012u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484dfcu, static_cast<u8>(0x00u));
    registerHkClass(0x105d9374u, 0x104534c4u, 0x105d932cu, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10453770u, 0x00000008u, 0x10453830u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1045528cu);
    writeGuestU32(0x105d93acu, 0x043290c8u);
    writeGuestU32(0x105d93a8u, 0x104534d4u);
    writeGuestU32(0x105d93b8u, 0x00000060u);
    writeGuestU32(0x105d93a4u, 0x104534c4u);
    writeGuestU32(0x105d93b4u, res0);
    writeGuestU32(0x105d93b0u, 0x04329294u);
}

[[maybe_unused]] void initHkType_04329c50() {
    writeGuestU8(0x10484e24u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484e25u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484e15u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484e16u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484e26u, static_cast<u8>(0x00u));
    writeGuestU8(0x105d9518u, static_cast<u8>(0x04u));
    writeGuestU8(0x10484e14u, static_cast<u8>(0x01u));
    registerHkClass(0x105d94c0u, 0x10453a30u, 0x105d8ea8u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10453a6cu, 0x00000001u, 0x10453aa8u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10455484u);
    writeGuestU32(0x105d94f8u, 0x04329960u);
    writeGuestU32(0x105d94f4u, 0x10453a44u);
    writeGuestU32(0x105d9504u, 0x00000070u);
    writeGuestU32(0x105d94f0u, 0x10453a30u);
    writeGuestU32(0x105d9500u, res0);
    writeGuestU32(0x105d94fcu, 0x04329c3cu);
}

[[maybe_unused]] void initHkType_0432a378() {
    registerHkClass(0x105d95acu, 0x10453d50u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10453e20u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d95dcu, 0x10453d50u);
    writeGuestU32(0x105d95e8u, 0x0432a27cu);
    writeGuestU32(0x105d95f0u, 0x00000008u);
    writeGuestU32(0x105d95e0u, 0x10453d6cu);
    writeGuestU32(0x105d95ecu, 0x00000000u);
    writeGuestU32(0x105d95e4u, 0x00000000u);
    registerHkClass(0x105d95f4u, 0x10453d8cu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10453e88u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d9624u, 0x10453d8cu);
    writeGuestU32(0x105d9638u, 0x0000000cu);
    writeGuestU32(0x105d962cu, 0x00000000u);
    writeGuestU32(0x105d9634u, 0x00000000u);
    writeGuestU32(0x105d9630u, 0x0432a280u);
    writeGuestU32(0x105d9628u, 0x10453dacu);
    registerHkClass(0x105d963cu, 0x10453dd0u, 0x105bacb4u, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10453ed0u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10455538u);
    writeGuestU32(0x105d9674u, 0x0432a284u);
    writeGuestU32(0x105d9670u, 0x10453de8u);
    writeGuestU32(0x105d9680u, 0x0000002cu);
    writeGuestU32(0x105d966cu, 0x10453dd0u);
    writeGuestU32(0x105d967cu, res0);
    writeGuestU32(0x105d9678u, 0x0432a364u);
}

[[maybe_unused]] void initHkType_0432a724() {
    writeGuestU8(0x10484e38u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484e3eu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484e29u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484e28u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484e3au, static_cast<u8>(0x00u));
    writeGuestU8(0x10484e39u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484e3du, static_cast<u8>(0x01u));
    writeGuestU8(0x10484e4du, static_cast<u8>(0x00u));
    writeGuestU8(0x10484e4eu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484e4cu, static_cast<u8>(0x00u));
    writeGuestU8(0x10484e3cu, static_cast<u8>(0x01u));
    writeGuestU32(0x105d96d8u, 0x000003e8u);
    writeGuestU32(0x105d96d0u, 0x000003e8u);
    writeGuestU32(0x105d96d4u, 0x00000000u);
    writeGuestU32(0x105d96ccu, 0x00000000u);
    writeGuestU8(0x10484e2au, static_cast<u8>(0x00u));
    registerHkClass(0x105d9684u, 0x10453f20u, 0x105d932cu, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045404cu, 0x00000006u, 0x10453fa4u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10455568u);
    writeGuestU32(0x105d96bcu, 0x0432a554u);
    writeGuestU32(0x105d96b8u, 0x10453f34u);
    writeGuestU32(0x105d96c8u, 0x00000040u);
    writeGuestU32(0x105d96b4u, 0x10453f20u);
    writeGuestU32(0x105d96c4u, res0);
    writeGuestU32(0x105d96c0u, 0x0432a710u);
}

[[maybe_unused]] void initHkType_0432ad40() {
    const u32 rd0 = readGuestU32(0x10484e50u);
    writeGuestU32(0x10484ed4u, rd0);
    registerHkClass(0x105d9734u, 0x10454204u, 0x105bacb4u, 0x00000160u, 0x00000000u, 0x00000000u,
                    0x10454378u, 0x00000001u, 0x10484e54u, 0x0000000eu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x10411684u);
    writeGuestU32(0x105d9764u, 0x10454204u);
    writeGuestU32(0x105d9770u, 0x0432abf8u);
    writeGuestU32(0x105d9778u, 0x00000160u);
    writeGuestU32(0x105d9768u, 0x10454220u);
    writeGuestU32(0x105d9774u, res1);
    writeGuestU32(0x105d976cu, 0x0432aaa8u);
    registerHkClass(0x105d977cu, 0x1045423cu, 0x105d97c4u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104542f0u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d97b4u, 0x0432ac0cu);
    writeGuestU32(0x105d97bcu, 0x00000000u);
    writeGuestU32(0x105d97c0u, 0x00000020u);
    writeGuestU32(0x105d97b0u, 0x10454258u);
    writeGuestU32(0x105d97b8u, 0x0432ac98u);
    writeGuestU32(0x105d97acu, 0x1045423cu);
    registerHkClass(0x105d97c4u, 0x10454278u, 0x00000000u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10454320u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d9804u, 0x00000000u);
    writeGuestU32(0x105d97f4u, 0x10454278u);
    writeGuestU32(0x105d97f8u, 0x10454294u);
    writeGuestU32(0x105d9808u, 0x00000018u);
    writeGuestU32(0x105d97fcu, 0x0432aca8u);
    writeGuestU32(0x105d9800u, 0x0432ad38u);
}

[[maybe_unused]] void initHkType_0432b43c() {
    registerHkClass(0x105d989cu, 0x104546a0u, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045475cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d98ccu, 0x104546a0u);
    writeGuestU32(0x105d98dcu, 0x00000000u);
    writeGuestU32(0x105d98d0u, 0x104546d8u);
    writeGuestU32(0x105d98e0u, 0x00000050u);
    writeGuestU32(0x105d98d4u, 0x00000000u);
    writeGuestU32(0x105d98d8u, 0x0432b398u);
    registerHkClass(0x105d98e4u, 0x10454710u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045478cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104556b8u);
    writeGuestU32(0x105d991cu, 0x0432b39cu);
    writeGuestU32(0x105d9918u, 0x10454734u);
    writeGuestU32(0x105d9928u, 0x00000014u);
    writeGuestU32(0x105d9914u, 0x10454710u);
    writeGuestU32(0x105d9924u, res0);
    writeGuestU32(0x105d9920u, 0x0432b428u);
}

[[maybe_unused]] void initHkType_0432b780() {
    writeGuestU8(0x10480012u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484fb9u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484fb8u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484fbau, static_cast<u8>(0x00u));
    writeGuestU8(0x10484fc8u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484fcau, static_cast<u8>(0x00u));
    writeGuestU8(0x10484fc9u, static_cast<u8>(0x00u));
    writeGuestU8(0x105d99c5u, static_cast<u8>(0x04u));
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480012u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484ff2u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484ff1u, static_cast<u8>(0x00u));
    writeGuestU8(0x105d99c4u, static_cast<u8>(0x04u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x105d99c6u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484fe0u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484fe1u, static_cast<u8>(0x01u));
    writeGuestU8(0x10484fe2u, static_cast<u8>(0x00u));
    writeGuestU8(0x10484ff0u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480012u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480001u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480002u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480010u, static_cast<u8>(0x01u));
    writeGuestU8(0x10480011u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480012u, static_cast<u8>(0x00u));
    writeGuestU8(0x10480012u, static_cast<u8>(0x00u));
    registerHkClass(0x105d992cu, 0x10454824u, 0x105d7da0u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10454aa4u, 0x00000008u, 0x104548e4u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10455754u);
    writeGuestU32(0x105d995cu, 0x10454824u);
    writeGuestU32(0x105d9968u, 0x0432b76cu);
    writeGuestU32(0x105d9960u, 0x10454834u);
    writeGuestU32(0x105d9970u, 0x00000060u);
    writeGuestU32(0x105d9964u, 0x0432b6a8u);
    writeGuestU32(0x105d996cu, res0);
}

[[maybe_unused]] void initHkType_04332a90() {
    registerHkClass(0x105d9af0u, 0x10455a48u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10455af0u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d9b20u, 0x10455a48u);
    writeGuestU32(0x105d9b28u, 0x04332948u);
    writeGuestU32(0x105d9b34u, 0x00000020u);
    writeGuestU32(0x105d9b24u, 0x10455a5cu);
    writeGuestU32(0x105d9b2cu, 0x0433294cu);
    writeGuestU32(0x105d9b30u, 0x00000000u);
    registerHkClass(0x105d9b38u, 0x10455a70u, 0x105bacb4u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10455bc0u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10458438u);
    writeGuestU32(0x105d9b70u, 0x04332950u);
    writeGuestU32(0x105d9b78u, res0);
    writeGuestU32(0x105d9b6cu, 0x10455a84u);
    writeGuestU32(0x105d9b68u, 0x10455a70u);
    writeGuestU32(0x105d9b74u, 0x043329dcu);
    writeGuestU32(0x105d9b7cu, 0x0000001cu);
    registerHkClass(0x105d9b80u, 0x10455a98u, 0x105bacb4u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10455c08u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10455b20u);
    writeGuestU32(0x105d9bc4u, 0x0000001cu);
    writeGuestU32(0x105d9bb4u, 0x10455aacu);
    writeGuestU32(0x105d9bc0u, res1);
    writeGuestU32(0x105d9bbcu, 0x04332a7cu);
    writeGuestU32(0x105d9bb8u, 0x043329f0u);
    writeGuestU32(0x105d9bb0u, 0x10455a98u);
}

[[maybe_unused]] void initHkType_04332f58() {
    registerHkClass(0x105d9c58u, 0x10455cc0u, 0x00000000u, 0x00000028u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10455f34u, 0x0000000au, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d9c88u, 0x10455cc0u);
    writeGuestU32(0x105d9c98u, 0x00000000u);
    writeGuestU32(0x105d9c8cu, 0x10455ce4u);
    writeGuestU32(0x105d9c9cu, 0x00000028u);
    writeGuestU32(0x105d9c90u, 0x00000000u);
    writeGuestU32(0x105d9c94u, 0x04332e84u);
    registerHkClass(0x105d9ca0u, 0x10455d0cu, 0x105bacb4u, 0x000000d0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10456024u, 0x00000012u, 0x104561d4u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x10458494u);
    writeGuestU32(0x105d9cd8u, 0x04332e88u);
    writeGuestU32(0x105d9cd4u, 0x10455d1cu);
    writeGuestU32(0x105d9ce4u, 0x000000d0u);
    writeGuestU32(0x105d9cd0u, 0x10455d0cu);
    writeGuestU32(0x105d9ce0u, res0);
    writeGuestU32(0x105d9cdcu, 0x04332f44u);
}

[[maybe_unused]] void initHkType_043334e4() {
    registerHkClass(0x105d9dc0u, 0x104564f4u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10456628u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d9df0u, 0x104564f4u);
    writeGuestU32(0x105d9e00u, 0x00000000u);
    writeGuestU32(0x105d9df4u, 0x10456524u);
    writeGuestU32(0x105d9e04u, 0x0000000cu);
    writeGuestU32(0x105d9df8u, 0x00000000u);
    writeGuestU32(0x105d9dfcu, 0x04333440u);
    registerHkClass(0x105d9e08u, 0x10456554u, 0x105d9bf8u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10456584u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10458748u);
    writeGuestU32(0x105d9e40u, 0x04333444u);
    writeGuestU32(0x105d9e3cu, 0x1045656cu);
    writeGuestU32(0x105d9e4cu, 0x00000018u);
    writeGuestU32(0x105d9e38u, 0x10456554u);
    writeGuestU32(0x105d9e48u, res0);
    writeGuestU32(0x105d9e44u, 0x043334d0u);
}

[[maybe_unused]] void initHkType_04333b1c() {
    registerHkClass(0x105d9f28u, 0x1045699cu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10456b14u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d9f58u, 0x1045699cu);
    writeGuestU32(0x105d9f68u, 0x00000000u);
    writeGuestU32(0x105d9f5cu, 0x104569d8u);
    writeGuestU32(0x105d9f6cu, 0x0000000cu);
    writeGuestU32(0x105d9f60u, 0x00000000u);
    writeGuestU32(0x105d9f64u, 0x04333a04u);
    registerHkClass(0x105d9f70u, 0x10456a18u, 0x105da498u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10456a8cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10458a4cu);
    writeGuestU32(0x105d9fa8u, 0x04333a08u);
    writeGuestU32(0x105d9fa4u, 0x10456a34u);
    writeGuestU32(0x105d9fb4u, 0x00000020u);
    writeGuestU32(0x105d9fa0u, 0x10456a18u);
    writeGuestU32(0x105d9fb0u, res0);
    writeGuestU32(0x105d9facu, 0x04333b08u);
}

[[maybe_unused]] void initHkType_043347f4() {
    registerHkClass(0x105da1b0u, 0x1045764cu, 0x00000000u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10457850u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105da1e0u, 0x1045764cu);
    writeGuestU32(0x105da1f0u, 0x00000000u);
    writeGuestU32(0x105da1e4u, 0x10457678u);
    writeGuestU32(0x105da1f4u, 0x00000060u);
    writeGuestU32(0x105da1e8u, 0x00000000u);
    writeGuestU32(0x105da1ecu, 0x0433467cu);
    registerHkClass(0x105da1f8u, 0x104576a8u, 0x105da528u, 0x00000038u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104578b0u, 0x00000006u, 0x1045771cu, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x10458e90u);
    writeGuestU32(0x105da230u, 0x04334680u);
    writeGuestU32(0x105da22cu, 0x104576ccu);
    writeGuestU32(0x105da23cu, 0x00000038u);
    writeGuestU32(0x105da228u, 0x104576a8u);
    writeGuestU32(0x105da238u, res0);
    writeGuestU32(0x105da234u, 0x043347e0u);
}

[[maybe_unused]] void initHkType_0433e2f0() {
    registerHkClass(0x105da5a0u, 0x10459480u, 0x105bacb4u, 0x00000048u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10459594u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x104594f0u);
    writeGuestU32(0x105da5d0u, 0x10459480u);
    writeGuestU32(0x105da5e0u, res0);
    writeGuestU32(0x105da5dcu, 0x0433e210u);
    writeGuestU32(0x105da5d8u, 0x0433e1dcu);
    writeGuestU32(0x105da5e4u, 0x00000048u);
    writeGuestU32(0x105da5d4u, 0x10459498u);
    registerHkClass(0x105da5e8u, 0x104594b0u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10459500u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105da618u, 0x104594b0u);
    writeGuestU32(0x105da61cu, 0x104594c8u);
    writeGuestU32(0x105da628u, 0x00000000u);
    writeGuestU32(0x105da620u, 0x0433e224u);
    writeGuestU32(0x105da62cu, 0x0000000cu);
    writeGuestU32(0x105da624u, 0x0433e278u);
}

[[maybe_unused]] void initHkType_0433f138() {
    registerHkClass(0x105da948u, 0x10459fc8u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045a22cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105da978u, 0x10459fc8u);
    writeGuestU32(0x105da988u, 0x00000000u);
    writeGuestU32(0x105da98cu, 0x00000010u);
    writeGuestU32(0x105da984u, 0x0433f134u);
    writeGuestU32(0x105da97cu, 0x10459fecu);
    writeGuestU32(0x105da980u, 0x0433f130u);
    registerHkClass(0x105da990u, 0x1045a010u, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x1045a0dcu, 0x00000003u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0433f26c() {
    registerHkClass(0x105da9c0u, 0x1045a274u, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x1045a338u, 0x00000002u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd0 = readGuestU32(0x104853f0u);
    const u32 rd1 = readGuestU32(0x104853f4u);
    writeGuestU32(0x10485404u, rd0);
    const u32 rd2 = readGuestU32(0x104853f8u);
    writeGuestU32(0x10485434u, rd1);
    writeGuestU32(0x10485464u, rd2);
    registerHkClass(0x105da9f0u, 0x1045a288u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104853fcu, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105daa20u, 0x1045a288u);
    writeGuestU32(0x105daa2cu, 0x0433f248u);
    writeGuestU32(0x105daa24u, 0x1045a2a0u);
    writeGuestU32(0x105daa28u, 0x00000000u);
    writeGuestU32(0x105daa34u, 0x00000008u);
    writeGuestU32(0x105daa30u, 0x00000000u);
    registerHkClass(0x105daa38u, 0x1045a2bcu, 0x00000000u, 0x00000104u, 0x00000000u, 0x00000000u,
                    0x1045a7b4u, 0x00000004u, 0x1045a398u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105daa68u, 0x1045a2bcu);
    writeGuestU32(0x105daa6cu, 0x1045a2ccu);
    writeGuestU32(0x105daa78u, 0x00000000u);
    writeGuestU32(0x105daa70u, 0x0433f24cu);
    writeGuestU32(0x105daa7cu, 0x00000104u);
    writeGuestU32(0x105daa74u, 0x0433f268u);
}

[[maybe_unused]] void initHkType_04342c2c() {
    registerHkClass(0x105dae88u, 0x1045bda8u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045be2cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105daeb8u, 0x1045bda8u);
    writeGuestU32(0x105daebcu, 0x1045bdc0u);
    writeGuestU32(0x105daec8u, 0x00000000u);
    writeGuestU32(0x105daeccu, 0x00000008u);
    writeGuestU32(0x105daec0u, 0x04342b48u);
    writeGuestU32(0x105daec4u, 0x04342ba0u);
    registerHkClass(0x105daed0u, 0x1045bddcu, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045be14u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x1045be5cu);
    writeGuestU32(0x105daf08u, 0x04342be4u);
    writeGuestU32(0x105daf04u, 0x1045bdecu);
    writeGuestU32(0x105daf14u, 0x00000014u);
    writeGuestU32(0x105daf00u, 0x1045bddcu);
    writeGuestU32(0x105daf10u, res0);
    writeGuestU32(0x105daf0cu, 0x04342c18u);
}

[[maybe_unused]] void initHkType_04343b9c() {
    registerHkClass(0x105db038u, 0x1045c3d4u, 0x105db140u, 0x00000028u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045c5dcu, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x1045c914u);
    writeGuestU32(0x105db070u, 0x04343a70u);
    writeGuestU32(0x105db06cu, 0x1045c3f0u);
    writeGuestU32(0x105db078u, res0);
    writeGuestU32(0x105db07cu, 0x00000028u);
    writeGuestU32(0x105db068u, 0x1045c3d4u);
    writeGuestU32(0x105db074u, 0x04343aa4u);
    registerHkClass(0x105db080u, 0x1045c40cu, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045c4e0u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105db0b0u, 0x1045c40cu);
    writeGuestU32(0x105db0c0u, 0x00000000u);
    writeGuestU32(0x105db0b8u, 0x04343ab8u);
    writeGuestU32(0x105db0bcu, 0x04343b10u);
    writeGuestU32(0x105db0c4u, 0x00000008u);
    writeGuestU32(0x105db0b4u, 0x1045c430u);
    registerHkClass(0x105db0c8u, 0x1045c458u, 0x105db170u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045c594u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    const u32 res1 = finishHkTypeInfo(0x1045c8e4u);
    writeGuestU32(0x105db108u, res1);
    writeGuestU32(0x105db100u, 0x04343b54u);
    writeGuestU32(0x105db0f8u, 0x1045c458u);
    writeGuestU32(0x105db10cu, 0x0000001cu);
    writeGuestU32(0x105db0fcu, 0x1045c470u);
    writeGuestU32(0x105db104u, 0x04343b88u);
    registerHkClass(0x105db110u, 0x1045c488u, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x1045c530u, 0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    registerHkClass(0x105db140u, 0x1045c498u, 0x105db110u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    registerHkClass(0x105db170u, 0x1045c4acu, 0x105db110u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

} // namespace

BOTW_EXPORT(0x03ceba40, &initHkType_03ceba40);
BOTW_EXPORT(0x03cf0098, &initHkType_03cf0098);
BOTW_EXPORT(0x03cf0384, &initHkType_03cf0384);
BOTW_EXPORT(0x03cf2520, &initHkType_03cf2520);
BOTW_EXPORT(0x03e5f4d4, &initHkType_03e5f4d4);
BOTW_EXPORT(0x03e5f60c, &initHkType_03e5f60c);
BOTW_EXPORT(0x03e60830, &initHkType_03e60830);
BOTW_EXPORT(0x03e65a64, &initHkType_03e65a64);
BOTW_EXPORT(0x03e7a5cc, &initHkType_03e7a5cc);
BOTW_EXPORT(0x03ebc7b8, &initHkType_03ebc7b8);
BOTW_EXPORT(0x03ee15d4, &initHkType_03ee15d4);
BOTW_EXPORT(0x03ee36b8, &initHkType_03ee36b8);
BOTW_EXPORT(0x03ee65f4, &initHkType_03ee65f4);
BOTW_EXPORT(0x03f2a5fc, &initHkType_03f2a5fc);
BOTW_EXPORT(0x03f7551c, &initHkType_03f7551c);
BOTW_EXPORT(0x03f775fc, &initHkType_03f775fc);
BOTW_EXPORT(0x03f8de8c, &initHkType_03f8de8c);
BOTW_EXPORT(0x03fb0010, &initHkType_03fb0010);
BOTW_EXPORT(0x03fb0838, &initHkType_03fb0838);
BOTW_EXPORT(0x03fb0c98, &initHkType_03fb0c98);
BOTW_EXPORT(0x04077018, &initHkType_04077018);
BOTW_EXPORT(0x040778c8, &initHkType_040778c8);
BOTW_EXPORT(0x04077acc, &initHkType_04077acc);
BOTW_EXPORT(0x04077c68, &initHkType_04077c68);
BOTW_EXPORT(0x041c3570, &initHkType_041c3570);
BOTW_EXPORT(0x041c6a34, &initHkType_041c6a34);
BOTW_EXPORT(0x041c811c, &initHkType_041c811c);
BOTW_EXPORT(0x041c854c, &initHkType_041c854c);
BOTW_EXPORT(0x041cacb8, &initHkType_041cacb8);
BOTW_EXPORT(0x041cc924, &initHkType_041cc924);
BOTW_EXPORT(0x041cf65c, &initHkType_041cf65c);
BOTW_EXPORT(0x0421ad1c, &initHkType_0421ad1c);
BOTW_EXPORT(0x0421b030, &initHkType_0421b030);
BOTW_EXPORT(0x0421b2dc, &initHkType_0421b2dc);
BOTW_EXPORT(0x0421bb24, &initHkType_0421bb24);
BOTW_EXPORT(0x0421bf4c, &initHkType_0421bf4c);
BOTW_EXPORT(0x0421e7e0, &initHkType_0421e7e0);
BOTW_EXPORT(0x0421eaf4, &initHkType_0421eaf4);
BOTW_EXPORT(0x04223f2c, &initHkType_04223f2c);
BOTW_EXPORT(0x04224aa0, &initHkType_04224aa0);
BOTW_EXPORT(0x04228f14, &initHkType_04228f14);
BOTW_EXPORT(0x04229228, &initHkType_04229228);
BOTW_EXPORT(0x04229a7c, &initHkType_04229a7c);
BOTW_EXPORT(0x04229d90, &initHkType_04229d90);
BOTW_EXPORT(0x0422c324, &initHkType_0422c324);
BOTW_EXPORT(0x0422c624, &initHkType_0422c624);
BOTW_EXPORT(0x0422ca4c, &initHkType_0422ca4c);
BOTW_EXPORT(0x0423d914, &initHkType_0423d914);
BOTW_EXPORT(0x0423dd40, &initHkType_0423dd40);
BOTW_EXPORT(0x0423e990, &initHkType_0423e990);
BOTW_EXPORT(0x0423f510, &initHkType_0423f510);
BOTW_EXPORT(0x0423fddc, &initHkType_0423fddc);
BOTW_EXPORT(0x04240c60, &initHkType_04240c60);
BOTW_EXPORT(0x04244ee0, &initHkType_04244ee0);
BOTW_EXPORT(0x042459d4, &initHkType_042459d4);
BOTW_EXPORT(0x04245ec4, &initHkType_04245ec4);
BOTW_EXPORT(0x042724d4, &initHkType_042724d4);
BOTW_EXPORT(0x04272568, &initHkType_04272568);
BOTW_EXPORT(0x04272648, &initHkType_04272648);
BOTW_EXPORT(0x04272e20, &initHkType_04272e20);
BOTW_EXPORT(0x04272ee8, &initHkType_04272ee8);
BOTW_EXPORT(0x04272fe8, &initHkType_04272fe8);
BOTW_EXPORT(0x04273288, &initHkType_04273288);
BOTW_EXPORT(0x04273438, &initHkType_04273438);
BOTW_EXPORT(0x042737dc, &initHkType_042737dc);
BOTW_EXPORT(0x04273904, &initHkType_04273904);
BOTW_EXPORT(0x04273a28, &initHkType_04273a28);
BOTW_EXPORT(0x04273bf4, &initHkType_04273bf4);
BOTW_EXPORT(0x04274050, &initHkType_04274050);
BOTW_EXPORT(0x04274274, &initHkType_04274274);
BOTW_EXPORT(0x042745d4, &initHkType_042745d4);
BOTW_EXPORT(0x04274cac, &initHkType_04274cac);
BOTW_EXPORT(0x042751c0, &initHkType_042751c0);
BOTW_EXPORT(0x0427539c, &initHkType_0427539c);
BOTW_EXPORT(0x042758e0, &initHkType_042758e0);
BOTW_EXPORT(0x04275c60, &initHkType_04275c60);
BOTW_EXPORT(0x04275d98, &initHkType_04275d98);
BOTW_EXPORT(0x042760bc, &initHkType_042760bc);
BOTW_EXPORT(0x0427629c, &initHkType_0427629c);
BOTW_EXPORT(0x042768c4, &initHkType_042768c4);
BOTW_EXPORT(0x04276c6c, &initHkType_04276c6c);
BOTW_EXPORT(0x04276fcc, &initHkType_04276fcc);
BOTW_EXPORT(0x0427744c, &initHkType_0427744c);
BOTW_EXPORT(0x042779dc, &initHkType_042779dc);
BOTW_EXPORT(0x04277b88, &initHkType_04277b88);
BOTW_EXPORT(0x04277f80, &initHkType_04277f80);
BOTW_EXPORT(0x04278764, &initHkType_04278764);
BOTW_EXPORT(0x042789d4, &initHkType_042789d4);
BOTW_EXPORT(0x04278c08, &initHkType_04278c08);
BOTW_EXPORT(0x042791e4, &initHkType_042791e4);
BOTW_EXPORT(0x04279558, &initHkType_04279558);
BOTW_EXPORT(0x0428b914, &initHkType_0428b914);
BOTW_EXPORT(0x0428cc2c, &initHkType_0428cc2c);
BOTW_EXPORT(0x0428da88, &initHkType_0428da88);
BOTW_EXPORT(0x0428e488, &initHkType_0428e488);
BOTW_EXPORT(0x0428e5cc, &initHkType_0428e5cc);
BOTW_EXPORT(0x0428e82c, &initHkType_0428e82c);
BOTW_EXPORT(0x0428ed58, &initHkType_0428ed58);
BOTW_EXPORT(0x0428f134, &initHkType_0428f134);
BOTW_EXPORT(0x042902f0, &initHkType_042902f0);
BOTW_EXPORT(0x042915e4, &initHkType_042915e4);
BOTW_EXPORT(0x04291ab0, &initHkType_04291ab0);
BOTW_EXPORT(0x042a916c, &initHkType_042a916c);
BOTW_EXPORT(0x042a95e4, &initHkType_042a95e4);
BOTW_EXPORT(0x042a9f3c, &initHkType_042a9f3c);
BOTW_EXPORT(0x042aaaec, &initHkType_042aaaec);
BOTW_EXPORT(0x042ab40c, &initHkType_042ab40c);
BOTW_EXPORT(0x042ab5a0, &initHkType_042ab5a0);
BOTW_EXPORT(0x042abc7c, &initHkType_042abc7c);
BOTW_EXPORT(0x042db988, &initHkType_042db988);
BOTW_EXPORT(0x042dff2c, &initHkType_042dff2c);
BOTW_EXPORT(0x042e02d8, &initHkType_042e02d8);
BOTW_EXPORT(0x042e7390, &initHkType_042e7390);
BOTW_EXPORT(0x042e7708, &initHkType_042e7708);
BOTW_EXPORT(0x04302b64, &initHkType_04302b64);
BOTW_EXPORT(0x04302de0, &initHkType_04302de0);
BOTW_EXPORT(0x04303854, &initHkType_04303854);
BOTW_EXPORT(0x043051d4, &initHkType_043051d4);
BOTW_EXPORT(0x04305824, &initHkType_04305824);
BOTW_EXPORT(0x04306f58, &initHkType_04306f58);
BOTW_EXPORT(0x04307cb0, &initHkType_04307cb0);
BOTW_EXPORT(0x0430f4dc, &initHkType_0430f4dc);
BOTW_EXPORT(0x0430fa6c, &initHkType_0430fa6c);
BOTW_EXPORT(0x0430fd1c, &initHkType_0430fd1c);
BOTW_EXPORT(0x0431026c, &initHkType_0431026c);
BOTW_EXPORT(0x04311910, &initHkType_04311910);
BOTW_EXPORT(0x04311e14, &initHkType_04311e14);
BOTW_EXPORT(0x04312228, &initHkType_04312228);
BOTW_EXPORT(0x043128d8, &initHkType_043128d8);
BOTW_EXPORT(0x04312d70, &initHkType_04312d70);
BOTW_EXPORT(0x04313300, &initHkType_04313300);
BOTW_EXPORT(0x0431aa3c, &initHkType_0431aa3c);
BOTW_EXPORT(0x0431af88, &initHkType_0431af88);
BOTW_EXPORT(0x0431dec8, &initHkType_0431dec8);
BOTW_EXPORT(0x043282a4, &initHkType_043282a4);
BOTW_EXPORT(0x04328fa8, &initHkType_04328fa8);
BOTW_EXPORT(0x0432a378, &initHkType_0432a378);
BOTW_EXPORT(0x0432ad40, &initHkType_0432ad40);
BOTW_EXPORT(0x0432b43c, &initHkType_0432b43c);
BOTW_EXPORT(0x04332a90, &initHkType_04332a90);
BOTW_EXPORT(0x04332f58, &initHkType_04332f58);
BOTW_EXPORT(0x043334e4, &initHkType_043334e4);
BOTW_EXPORT(0x04333b1c, &initHkType_04333b1c);
BOTW_EXPORT(0x043347f4, &initHkType_043347f4);
BOTW_EXPORT(0x0433e2f0, &initHkType_0433e2f0);
BOTW_EXPORT(0x0433f138, &initHkType_0433f138);
BOTW_EXPORT(0x0433f26c, &initHkType_0433f26c);
BOTW_EXPORT(0x04342c2c, &initHkType_04342c2c);
BOTW_EXPORT(0x04343b9c, &initHkType_04343b9c);
