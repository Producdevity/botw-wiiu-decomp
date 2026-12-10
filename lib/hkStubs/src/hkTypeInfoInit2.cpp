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

[[maybe_unused]] void initHkType_03ce2c84() {
    const u32 rd0 = readGuestU32(0x1047f5d0u);
    writeGuestU32(0x1047f684u, rd0);
    registerHkClass(0x105b8964u, 0x103ed610u, 0x105bacb4u, 0x00000058u, 0x00000000u, 0x00000000u,
                    0x103ed678u, 0x00000001u, 0x1047f5d4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x103ed5f0u);
    writeGuestU32(0x105b899cu, 0x03ce2b00u);
    writeGuestU32(0x105b8998u, 0x103ed620u);
    writeGuestU32(0x105b89a8u, 0x00000058u);
    writeGuestU32(0x105b8994u, 0x103ed610u);
    writeGuestU32(0x105b89a4u, res1);
    writeGuestU32(0x105b89a0u, 0x03ce2c70u);
}

[[maybe_unused]] void initHkType_03ce4d4c() {
    registerHkClass(0x105b89acu, 0x103ed9c4u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103edb7cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105b89e4u, 0x00000000u);
    writeGuestU32(0x105b89f0u, 0x00000010u);
    writeGuestU32(0x105b89e8u, 0x03ce490cu);
    writeGuestU32(0x105b89e0u, 0x103ed9e0u);
    writeGuestU32(0x105b89dcu, 0x103ed9c4u);
    writeGuestU32(0x105b89ecu, 0x00000000u);
    registerHkClass(0x105b89f4u, 0x103eda00u, 0x00000000u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103eda9cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b8a34u, 0x00000000u);
    writeGuestU32(0x105b8a28u, 0x103eda20u);
    writeGuestU32(0x105b8a24u, 0x103eda00u);
    writeGuestU32(0x105b8a2cu, 0x03ce4910u);
    writeGuestU32(0x105b8a30u, 0x03ce4968u);
    writeGuestU32(0x105b8a38u, 0x00000014u);
    registerHkClass(0x105b8a3cu, 0x103eda44u, 0x105bacb4u, 0x0000003cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103edbc4u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x103edaccu);
    writeGuestU32(0x105b8a74u, 0x03ce4c20u);
    writeGuestU32(0x105b8a70u, 0x103eda54u);
    writeGuestU32(0x105b8a80u, 0x0000003cu);
    writeGuestU32(0x105b8a6cu, 0x103eda44u);
    writeGuestU32(0x105b8a7cu, res0);
    writeGuestU32(0x105b8a78u, 0x03ce4d38u);
}

[[maybe_unused]] void initHkType_03ce6878() {
    registerHkClass(0x105b8accu, 0x103ee104u, 0x105bacb4u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ee120u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_03ce7ac4() {
    registerHkClass(0x105b8afcu, 0x103ee2d8u, 0x105bacb4u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ee2ecu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_03ce8644() {
    registerHkClass(0x105b8b2cu, 0x103ee354u, 0x00000000u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ee98cu, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b8b68u, 0x03ce820cu);
    writeGuestU32(0x105b8b60u, 0x103ee37cu);
    writeGuestU32(0x105b8b64u, 0x03ce8208u);
    writeGuestU32(0x105b8b6cu, 0x00000000u);
    writeGuestU32(0x105b8b70u, 0x00000014u);
    writeGuestU32(0x105b8b5cu, 0x103ee354u);
    registerHkClass(0x105b8b74u, 0x103ee3a8u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103eea1cu, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105b8bb4u, 0x00000000u);
    writeGuestU32(0x105b8ba8u, 0x103ee3d4u);
    writeGuestU32(0x105b8bb8u, 0x00000020u);
    writeGuestU32(0x105b8ba4u, 0x103ee3a8u);
    writeGuestU32(0x105b8bb0u, 0x03ce8214u);
    writeGuestU32(0x105b8bacu, 0x03ce8210u);
    registerHkClass(0x105b8bbcu, 0x103ee400u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103eeac4u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105b8bfcu, 0x00000000u);
    writeGuestU32(0x105b8becu, 0x103ee400u);
    writeGuestU32(0x105b8c00u, 0x00000010u);
    writeGuestU32(0x105b8bf8u, 0x03ce821cu);
    writeGuestU32(0x105b8bf0u, 0x103ee41cu);
    writeGuestU32(0x105b8bf4u, 0x03ce8218u);
    registerHkClass(0x105b8c04u, 0x103ee43cu, 0x00000000u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103eeb24u, 0x00000003u, 0x103ee58cu, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b8c44u, 0x00000000u);
    writeGuestU32(0x105b8c3cu, 0x03ce8220u);
    writeGuestU32(0x105b8c38u, 0x103ee464u);
    writeGuestU32(0x105b8c34u, 0x103ee43cu);
    writeGuestU32(0x105b8c40u, 0x03ce82acu);
    writeGuestU32(0x105b8c48u, 0x0000001cu);
    registerHkClass(0x105b8c4cu, 0x103ee490u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103eeb6cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105b8c8cu, 0x00000000u);
    writeGuestU32(0x105b8c7cu, 0x103ee490u);
    writeGuestU32(0x105b8c80u, 0x103ee4b8u);
    writeGuestU32(0x105b8c84u, 0x00000000u);
    writeGuestU32(0x105b8c90u, 0x00000008u);
    writeGuestU32(0x105b8c88u, 0x03ce8370u);
    registerHkClass(0x105b8c94u, 0x103ee4e4u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103eebb4u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b8cd4u, 0x00000000u);
    writeGuestU32(0x105b8cc8u, 0x103ee508u);
    writeGuestU32(0x105b8cc4u, 0x103ee4e4u);
    writeGuestU32(0x105b8cccu, 0x03ce8374u);
    writeGuestU32(0x105b8cd0u, 0x03ce8378u);
    writeGuestU32(0x105b8cd8u, 0x00000030u);
    registerHkClass(0x105b8cdcu, 0x103ee530u, 0x105bacb4u, 0x00000140u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103eecd4u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x0000000bu);
    const u32 res0 = finishHkTypeInfo(0x103ee334u);
    writeGuestU32(0x105b8d14u, 0x03ce837cu);
    writeGuestU32(0x105b8d10u, 0x103ee540u);
    writeGuestU32(0x105b8d20u, 0x00000140u);
    writeGuestU32(0x105b8d0cu, 0x103ee530u);
    writeGuestU32(0x105b8d1cu, res0);
    writeGuestU32(0x105b8d18u, 0x03ce8630u);
}

[[maybe_unused]] void initHkType_03cea9c8() {
    registerHkClass(0x105b8d24u, 0x103eeff4u, 0x105bacb4u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ef050u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x103ef080u);
    writeGuestU32(0x105b8d5cu, 0x03cea90cu);
    writeGuestU32(0x105b8d58u, 0x103ef004u);
    writeGuestU32(0x105b8d68u, 0x00000018u);
    writeGuestU32(0x105b8d54u, 0x103eeff4u);
    writeGuestU32(0x105b8d64u, res0);
    writeGuestU32(0x105b8d60u, 0x03cea9b4u);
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
    writeGuestU32(0x105c0014u, 0x00000010u);
    writeGuestU32(0x105c0004u, 0x103ef3ccu);
    writeGuestU32(0x105c0008u, 0x03ceb6f0u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c000cu, 0x03ceb744u);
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
    writeGuestU32(0x105c0004u, 0x103efa20u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0008u, 0x03cf0028u);
    writeGuestU32(0x105c0014u, 0x0000001au);
    writeGuestU32(0x105c000cu, 0x03cf0094u);
}

[[maybe_unused]] void initHkType_03cf0384() {
    registerHkClass(0x105b8f94u, 0x103efb90u, 0x00000000u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x103efbf8u, 0x00000002u, 0x103efc20u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105c0014u, 0x00000005u);
    writeGuestU32(0x105c0004u, 0x103efba0u);
    writeGuestU32(0x105c0008u, 0x00000000u);
    writeGuestU32(0x105c000cu, 0x03cf0380u);
    writeGuestU32(0x105c0010u, 0x00000000u);
}

[[maybe_unused]] void initHkType_03cf0fcc() {
    registerHkClass(0x105b8fdcu, 0x103efe68u, 0x105bacb4u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x103efedcu, 0x00000001u, 0x103efe94u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_03cf2520() {
    registerHkClass(0x105b900cu, 0x103f0068u, 0x00000000u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f02e4u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd0 = readGuestU32(0x1047f78cu);
    writeGuestU32(0x105c000cu, 0x03cf2514u);
    writeGuestU32(0x1047f7c8u, rd0);
    writeGuestU32(0x105c0004u, 0x103f0090u);
    writeGuestU32(0x105c0008u, 0x00000000u);
    writeGuestU32(0x105c0014u, 0x00000007u);
    writeGuestU32(0x105c0010u, 0x00000000u);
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

[[maybe_unused]] void initHkType_03e5daa8() {
    registerHkClass(0x105b93a8u, 0x103f42acu, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x103f4314u, 0x00000003u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_03e5e8b0() {
    registerHkClass(0x105b93d8u, 0x103f45a8u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f4e08u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b9414u, 0x03e5e440u);
    writeGuestU32(0x105b940cu, 0x103f45d8u);
    writeGuestU32(0x105b9410u, 0x03e5e40cu);
    writeGuestU32(0x105b9418u, 0x00000000u);
    writeGuestU32(0x105b941cu, 0x00000030u);
    writeGuestU32(0x105b9408u, 0x103f45a8u);
    registerHkClass(0x105b9420u, 0x103f460cu, 0x00000000u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f4f28u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    writeGuestU32(0x105b9460u, 0x00000000u);
    writeGuestU32(0x105b9454u, 0x103f4638u);
    writeGuestU32(0x105b9450u, 0x103f460cu);
    writeGuestU32(0x105b9458u, 0x03e5e4ecu);
    writeGuestU32(0x105b945cu, 0x03e5e520u);
    writeGuestU32(0x105b9464u, 0x00000018u);
    registerHkClass(0x105b9468u, 0x103f4668u, 0x105bacb4u, 0x00000110u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f4af0u, 0x00000021u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000005u);
    const u32 res0 = finishHkTypeInfo(0x103f4580u);
    writeGuestU32(0x105b94a0u, 0x03e5e564u);
    writeGuestU32(0x105b949cu, 0x103f4680u);
    writeGuestU32(0x105b94acu, 0x00000110u);
    writeGuestU32(0x105b9498u, 0x103f4668u);
    writeGuestU32(0x105b94a8u, res0);
    writeGuestU32(0x105b94a4u, 0x03e5e89cu);
}

[[maybe_unused]] void initHkType_03e5f340() {
    registerHkClass(0x105b94b0u, 0x103f526cu, 0x105b93a8u, 0x000000c0u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x103f5334u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x103f51e8u);
    writeGuestU32(0x105b94e8u, 0x03e5f1acu);
    writeGuestU32(0x105b94e4u, 0x103f5284u);
    writeGuestU32(0x105b94f4u, 0x000000c0u);
    writeGuestU32(0x105b94e0u, 0x103f526cu);
    writeGuestU32(0x105b94f0u, res0);
    writeGuestU32(0x105b94ecu, 0x03e5f32cu);
}

[[maybe_unused]] void initHkType_03e5f4d4() {
    const u32 rd0 = readGuestU32(0x1047f81cu);
    writeGuestU32(0x1047f828u, rd0);
    registerHkClass(0x105b9528u, 0x103f542cu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x103f5480u, 0x00000001u, 0x1047f820u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0014u, 0x0000000cu);
    writeGuestU32(0x105c0004u, 0x103f5440u);
    writeGuestU32(0x105c0008u, 0x03e5f468u);
    writeGuestU32(0x105c000cu, 0x03e5f4c0u);
}

[[maybe_unused]] void initHkType_03e5f60c() {
    const u32 rd0 = readGuestU32(0x1047f868u);
    writeGuestU32(0x1047f874u, rd0);
    registerHkClass(0x105b9570u, 0x103f54e0u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x103f553cu, 0x00000001u, 0x1047f86cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0014u, 0x00000008u);
    writeGuestU32(0x105c0004u, 0x103f54f8u);
    writeGuestU32(0x105c0008u, 0x03e5f5a0u);
    writeGuestU32(0x105c000cu, 0x03e5f5f8u);
}

[[maybe_unused]] void initHkType_03e5f810() {
    registerHkClass(0x105b9618u, 0x103f5618u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f5698u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b9650u, 0x03e5f7a0u);
    writeGuestU32(0x105b964cu, 0x103f563cu);
    writeGuestU32(0x105b965cu, 0x00000010u);
    writeGuestU32(0x105b9648u, 0x103f5618u);
    writeGuestU32(0x105b9658u, 0x00000000u);
    writeGuestU32(0x105b9654u, 0x03e5f7fcu);
}

[[maybe_unused]] void initHkType_03e60568() {
    const u32 rd0 = readGuestU32(0x1047f89cu);
    writeGuestU32(0x1047f8a8u, rd0);
    registerHkClass(0x105b96a8u, 0x103f5818u, 0x105bacb4u, 0x00000028u, 0x00000000u, 0x00000000u,
                    0x103f5890u, 0x00000001u, 0x1047f8a0u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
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
    writeGuestU32(0x105c0014u, 0x00000010u);
    writeGuestU32(0x105c0004u, 0x103f5a0cu);
    writeGuestU32(0x105c0008u, 0x03e60638u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c000cu, 0x03e606a8u);
}

[[maybe_unused]] void initHkType_03e60d10() {
    registerHkClass(0x105b97b0u, 0x103f5be8u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f5c54u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b97ecu, 0x03e60c50u);
    writeGuestU32(0x105b97e8u, 0x03e60bfcu);
    writeGuestU32(0x105b97f4u, 0x0000000cu);
    writeGuestU32(0x105b97e4u, 0x103f5c00u);
    writeGuestU32(0x105b97f0u, 0x00000000u);
    writeGuestU32(0x105b97e0u, 0x103f5be8u);
    registerHkClass(0x105b97f8u, 0x103f5c1cu, 0x105bacb4u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f5cb8u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    const u32 res0 = finishHkTypeInfo(0x103f64a8u);
    writeGuestU32(0x105b9830u, 0x03e60cc8u);
    writeGuestU32(0x105b982cu, 0x103f5c2cu);
    writeGuestU32(0x105b983cu, 0x00000030u);
    writeGuestU32(0x105b9828u, 0x103f5c1cu);
    writeGuestU32(0x105b9838u, res0);
    writeGuestU32(0x105b9834u, 0x03e60cfcu);
}

[[maybe_unused]] void initHkType_03e639dc() {
    registerHkClass(0x105b9840u, 0x103f5e70u, 0x105bacb4u, 0x000000a0u, 0x00000000u, 0x00000000u,
                    0x103f5ed0u, 0x00000001u, 0x103f5eb8u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x103f5e4cu);
    writeGuestU32(0x105b9878u, 0x03e63944u);
    writeGuestU32(0x105b9874u, 0x103f5e84u);
    writeGuestU32(0x105b9884u, 0x000000a0u);
    writeGuestU32(0x105b9870u, 0x103f5e70u);
    writeGuestU32(0x105b9880u, res0);
    writeGuestU32(0x105b987cu, 0x03e639bcu);
}

[[maybe_unused]] void initHkType_03e63d20() {
    registerHkClass(0x105b9888u, 0x103f5f28u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f5ff0u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b98c4u, 0x03e63aa4u);
    writeGuestU32(0x105b98bcu, 0x103f5f44u);
    writeGuestU32(0x105b98c0u, 0x03e63aa0u);
    writeGuestU32(0x105b98c8u, 0x00000000u);
    writeGuestU32(0x105b98ccu, 0x00000008u);
    writeGuestU32(0x105b98b8u, 0x103f5f28u);
    registerHkClass(0x105b98d0u, 0x103f5f64u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f60c4u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105b9908u, 0x03e63b44u);
    writeGuestU32(0x105b990cu, 0x03e63b78u);
    writeGuestU32(0x105b9914u, 0x00000008u);
    writeGuestU32(0x105b9900u, 0x103f5f64u);
    writeGuestU32(0x105b9910u, 0x00000000u);
    writeGuestU32(0x105b9904u, 0x103f5f7cu);
    registerHkClass(0x105b9918u, 0x103f5f94u, 0x105bacb4u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f610cu, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000005u);
    const u32 res0 = finishHkTypeInfo(0x103f6020u);
    writeGuestU32(0x105b9950u, 0x03e63b88u);
    writeGuestU32(0x105b994cu, 0x103f5fa0u);
    writeGuestU32(0x105b995cu, 0x00000060u);
    writeGuestU32(0x105b9948u, 0x103f5f94u);
    writeGuestU32(0x105b9958u, res0);
    writeGuestU32(0x105b9954u, 0x03e63d0cu);
}

[[maybe_unused]] void initHkType_03e65050() {
    registerHkClass(0x105b9964u, 0x103f61ccu, 0x105bacb4u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x103f6248u, 0x00000001u, 0x103f6200u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_03e651d8() {
    const u32 rd0 = readGuestU32(0x1047f930u);
    writeGuestU32(0x1047f9b4u, rd0);
    registerHkClass(0x105b9994u, 0x103f62a0u, 0x105bacb4u, 0x00000038u, 0x00000000u, 0x00000000u,
                    0x103f632cu, 0x00000001u, 0x1047f934u, 0x00000006u, 0x103f6340u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    const u32 res1 = finishHkTypeInfo(0x103f631cu);
    writeGuestU32(0x105b99ccu, 0x03e650c0u);
    writeGuestU32(0x105b99c8u, 0x103f62b4u);
    writeGuestU32(0x105b99d8u, 0x00000038u);
    writeGuestU32(0x105b99c4u, 0x103f62a0u);
    writeGuestU32(0x105b99d4u, res1);
    writeGuestU32(0x105b99d0u, 0x03e651c4u);
}

[[maybe_unused]] void initHkType_03e654b4() {
    registerHkClass(0x105b99dcu, 0x103f641cu, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f6438u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105b9a14u, 0x03e65470u);
    writeGuestU32(0x105b9a10u, 0x103f6424u);
    writeGuestU32(0x105b9a20u, 0x00000008u);
    writeGuestU32(0x105b9a0cu, 0x103f641cu);
    writeGuestU32(0x105b9a1cu, 0x00000000u);
    writeGuestU32(0x105b9a18u, 0x03e654a4u);
}

[[maybe_unused]] void initHkType_03e65a64() {
    registerHkClass(0x105b9a24u, 0x103f64c8u, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f680cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105c000cu, 0x03e65a1cu);
    writeGuestU32(0x105c0014u, 0x00000040u);
    writeGuestU32(0x105c0004u, 0x103f64ecu);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0008u, 0x00000000u);
    registerHkClass(0x105b9a6cu, 0x103f6514u, 0x00000000u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f6854u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105c0008u, 0x00000000u);
    writeGuestU32(0x105c0014u, 0x00000070u);
    writeGuestU32(0x105c000cu, 0x03e65a20u);
    writeGuestU32(0x105c0004u, 0x103f6538u);
    writeGuestU32(0x105c0010u, 0x00000000u);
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
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0014u, 0x00000090u);
    writeGuestU32(0x105c0004u, 0x103f65d4u);
    writeGuestU32(0x105c0008u, 0x03e65a28u);
    writeGuestU32(0x105c000cu, 0x03e65a5cu);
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
    writeGuestU32(0x105c000cu, 0x03e7a574u);
    writeGuestU32(0x105c0014u, 0x00000008u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0008u, 0x00000000u);
    writeGuestU32(0x105c0004u, 0x103f7360u);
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

[[maybe_unused]] void initHkType_03eb7c24() {
    registerHkClass(0x105b9ffcu, 0x103f7e88u, 0x00000000u, 0x000001f0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f7ec8u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105ba034u, 0x03eb7bc4u);
    writeGuestU32(0x105ba030u, 0x103f7ea8u);
    writeGuestU32(0x105ba040u, 0x000001f0u);
    writeGuestU32(0x105ba02cu, 0x103f7e88u);
    writeGuestU32(0x105ba03cu, 0x00000000u);
    writeGuestU32(0x105ba038u, 0x03eb7c1cu);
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
    writeGuestU32(0x105c000cu, 0x03ebc760u);
    writeGuestU32(0x105c0008u, 0x00000000u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0004u, 0x103f8018u);
    writeGuestU32(0x105c0014u, 0x00000014u);
    registerHkClass(0x105ba0d8u, 0x103f802cu, 0x105bacb4u, 0x00000090u, 0x00000000u, 0x00000000u,
                    0x103f84e8u, 0x00000004u, 0x103f83c8u, 0x0000000cu, 0x103f8104u, 0x00000000u,
                    0x00000000u, 0x0000000eu);
    const u32 res1 = finishHkTypeInfo(0x103f7a98u);
    writeGuestU32(0x105c0008u, 0x03ebc764u);
    writeGuestU32(0x105c0014u, 0x00000090u);
    writeGuestU32(0x105c0004u, 0x103f8038u);
    writeGuestU32(0x105c000cu, 0x03ebc798u);
    writeGuestU32(0x105c0010u, res1);
}

[[maybe_unused]] void initHkType_03ebce44() {
    registerHkClass(0x105ba120u, 0x103f85c8u, 0x00000000u, 0x00000200u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103f8658u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105ba158u, 0x03ebce08u);
    writeGuestU32(0x105ba154u, 0x103f85ecu);
    writeGuestU32(0x105ba164u, 0x00000200u);
    writeGuestU32(0x105ba150u, 0x103f85c8u);
    writeGuestU32(0x105ba160u, 0x00000000u);
    writeGuestU32(0x105ba15cu, 0x03ebce3cu);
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
    writeGuestU32(0x105c0004u, 0x103f9404u);
    writeGuestU32(0x105c0014u, 0x00000030u);
    writeGuestU32(0x105c0008u, 0x03ee1568u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c000cu, 0x03ee15bcu);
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
    writeGuestU32(0x105c0004u, 0x103f9c18u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0008u, 0x03ee6438u);
    writeGuestU32(0x105c0014u, 0x0000002cu);
    writeGuestU32(0x105c000cu, 0x03ee64e8u);
}

[[maybe_unused]] void initHkType_03f02460() {
    const u32 rd0 = readGuestU32(0x1047fd20u);
    writeGuestU32(0x1047fd44u, rd0);
    registerHkClass(0x105ba608u, 0x103fa868u, 0x105bacb4u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x103fa898u, 0x00000001u, 0x1047fd24u, 0x00000002u, 0x103fa8acu, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x103f70c4u);
    writeGuestU32(0x105ba640u, 0x03f02418u);
    writeGuestU32(0x105ba63cu, 0x103fa874u);
    writeGuestU32(0x105ba64cu, 0x00000010u);
    writeGuestU32(0x105ba638u, 0x103fa868u);
    writeGuestU32(0x105ba648u, res1);
    writeGuestU32(0x105ba644u, 0x03f0244cu);
}

[[maybe_unused]] void initHkType_03f2a5fc() {
    registerHkClass(0x105ba880u, 0x103fb318u, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_03f434f4() {
    registerHkClass(0x105ba9ccu, 0x103fb778u, 0x00000000u, 0x00000220u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103fb7b4u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105baa04u, 0x03f433f8u);
    writeGuestU32(0x105baa00u, 0x103fb794u);
    writeGuestU32(0x105baa10u, 0x00000220u);
    writeGuestU32(0x105ba9fcu, 0x103fb778u);
    writeGuestU32(0x105baa0cu, 0x00000000u);
    writeGuestU32(0x105baa08u, 0x03f434b0u);
}

[[maybe_unused]] void initHkType_03f7551c() {
    registerHkClass(0x105bacfcu, 0x103fc224u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103fc25cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105c000cu, 0x03f75514u);
    writeGuestU32(0x105c0014u, 0x00000020u);
    writeGuestU32(0x105c0004u, 0x103fc22cu);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0008u, 0x00000000u);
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
    writeGuestU32(0x105c0014u, 0x00000010u);
    writeGuestU32(0x105c0008u, 0x03f773b4u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c000cu, 0x03f773b8u);
    writeGuestU32(0x105c0004u, 0x103fc524u);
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

[[maybe_unused]] void initHkType_03f7edfc() {
    registerHkClass(0x105baf7cu, 0x103fda68u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103fdb8cu, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105bafb4u, 0x00000000u);
    writeGuestU32(0x105bafc0u, 0x00000010u);
    writeGuestU32(0x105bafb0u, 0x103fda7cu);
    writeGuestU32(0x105bafb8u, 0x03f7edb0u);
    writeGuestU32(0x105bafbcu, 0x00000000u);
    writeGuestU32(0x105bafacu, 0x103fda68u);
    registerHkClass(0x105bafc4u, 0x103fda94u, 0x105bacb4u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x103fdb1cu, 0x00000001u, 0x103fdaccu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x103fdafcu);
    writeGuestU32(0x105baffcu, 0x03f7edb4u);
    writeGuestU32(0x105baff8u, 0x103fdaa0u);
    writeGuestU32(0x105bb008u, 0x00000020u);
    writeGuestU32(0x105baff4u, 0x103fda94u);
    writeGuestU32(0x105bb004u, res0);
    writeGuestU32(0x105bb000u, 0x03f7ede8u);
}

[[maybe_unused]] void initHkType_03f8de8c() {
    registerHkClass(0x105bb01cu, 0x103fdf44u, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    registerHkClass(0x105bb04cu, 0x103fdf54u, 0x105bacb4u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103fdfbcu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x103fdffcu);
    writeGuestU32(0x105c0010u, res0);
    writeGuestU32(0x105c0014u, 0x0000000cu);
    writeGuestU32(0x105c0008u, 0x03f8dd44u);
    writeGuestU32(0x105c0004u, 0x103fdf68u);
    writeGuestU32(0x105c000cu, 0x03f8ddbcu);
    registerHkClass(0x105bb094u, 0x103fdf7cu, 0x105bb01cu, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103fe044u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x103ff260u);
    writeGuestU32(0x105c0014u, 0x00000070u);
    writeGuestU32(0x105c0008u, 0x03f8ddd0u);
    writeGuestU32(0x105c000cu, 0x03f8de78u);
    writeGuestU32(0x105c0010u, res1);
    writeGuestU32(0x105c0004u, 0x103fdf90u);
}

[[maybe_unused]] void initHkType_03f94fbc() {
    registerHkClass(0x105bb494u, 0x103fe640u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_03f98778() {
    const u32 res0 = finishHkTypeInfo(0x103fe7ecu);
    writeGuestU32(0x105bb504u, res0);
    writeGuestU32(0x105bb4f4u, 0x103fe7a4u);
    writeGuestU32(0x105bb4f8u, 0x103fe7b4u);
    const u32 rd1 = readGuestU32(0x105bb51cu);
    writeGuestU32(0x105bb510u, 0x00000000u);
    writeGuestU32(0x105bb514u, rd1);
    writeGuestU32(0x105bb50cu, 0x103fe7c4u);
    writeGuestU32(0x105bb51cu, 0x105bb50cu);
    writeGuestU32(0x105bb500u, 0x03f98200u);
    writeGuestU32(0x105bb508u, 0x00000008u);
    writeGuestU32(0x105bb518u, 0x1047ffe0u);
    writeGuestU32(0x105bb4fcu, 0x03f981fcu);
}

[[maybe_unused]] void initHkType_03fa3e7c() {
    registerHkClass(0x105bb544u, 0x103fefb0u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_03fa41ec() {
    registerHkClass(0x105bb574u, 0x103fefc0u, 0x00000000u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_03fa4a98() {
    registerHkClass(0x105bb5a8u, 0x103ff068u, 0x00000000u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_03fb0010() {
    registerHkClass(0x105bb750u, 0x103ff430u, 0x105bb870u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105c000cu, 0x03fafc34u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0004u, 0x103ff454u);
    writeGuestU32(0x105c0008u, 0x03fafc30u);
    writeGuestU32(0x105c0014u, 0x00000030u);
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
    writeGuestU32(0x105c000cu, 0x03fafea8u);
    writeGuestU32(0x105c0004u, 0x103ff600u);
    writeGuestU32(0x105c0008u, 0x03fafea4u);
    writeGuestU32(0x105c0014u, 0x00000030u);
    writeGuestU32(0x105c0010u, 0x00000000u);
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
    writeGuestU32(0x105c000cu, 0x03fb046cu);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0004u, 0x103ff79cu);
    writeGuestU32(0x105c0008u, 0x03fb0468u);
    writeGuestU32(0x105c0014u, 0x0000000cu);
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
    writeGuestU32(0x105c0014u, 0x00000004u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c000cu, 0x03fb0c88u);
    writeGuestU32(0x105c0008u, 0x00000000u);
    writeGuestU32(0x105c0004u, 0x103ffb24u);
    registerHkClass(0x105bbc60u, 0x103ffb44u, 0x105bbbd0u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x103ffc44u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105c000cu, 0x03fb0c8cu);
    writeGuestU32(0x105c0014u, 0x00000005u);
    writeGuestU32(0x105c0004u, 0x103ffb60u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0008u, 0x00000000u);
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

[[maybe_unused]] void initHkType_040687e4() {
    registerHkClass(0x105bcf88u, 0x10407c70u, 0x105d7b14u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10407d48u, 0x00000006u, 0x00000000u, 0x10407ca8u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x10407c44u);
    writeGuestU32(0x105bcfc0u, 0x0406879cu);
    writeGuestU32(0x105bcfbcu, 0x10407c8cu);
    writeGuestU32(0x105bcfccu, 0x00000030u);
    writeGuestU32(0x105bcfb8u, 0x10407c70u);
    writeGuestU32(0x105bcfc8u, res0);
    writeGuestU32(0x105bcfc4u, 0x040687d0u);
}

[[maybe_unused]] void initHkType_0406bc98() {
    registerHkClass(0x105bcfd0u, 0x10408010u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10408460u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 rd0 = readGuestU32(0x10480084u);
    writeGuestU32(0x10480120u, rd0);
    writeGuestU32(0x105bd010u, 0x00000000u);
    writeGuestU32(0x105bd004u, 0x10408048u);
    writeGuestU32(0x105bd000u, 0x10408010u);
    writeGuestU32(0x105bd008u, 0x00000000u);
    const u32 rd1 = readGuestU32(0x10480080u);
    writeGuestU32(0x105bd014u, 0x00000008u);
    writeGuestU32(0x104800f0u, rd1);
    writeGuestU32(0x105bd00cu, 0x0406bb90u);
    registerHkClass(0x105bd018u, 0x10408080u, 0x105bacb4u, 0x00000038u, 0x00000000u, 0x00000000u,
                    0x104083fcu, 0x00000005u, 0x10480088u, 0x0000000cu, 0x10408164u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res2 = finishHkTypeInfo(0x10407fe8u);
    writeGuestU32(0x105bd050u, 0x0406bb94u);
    writeGuestU32(0x105bd04cu, 0x10408098u);
    writeGuestU32(0x105bd05cu, 0x00000038u);
    writeGuestU32(0x105bd048u, 0x10408080u);
    writeGuestU32(0x105bd058u, res2);
    writeGuestU32(0x105bd054u, 0x0406bc84u);
}

[[maybe_unused]] void initHkType_04077018() {
    registerHkClass(0x105bd060u, 0x104088f0u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10408f50u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0004u, 0x1040891cu);
    writeGuestU32(0x105c0014u, 0x00000008u);
    writeGuestU32(0x105c0008u, 0x00000000u);
    writeGuestU32(0x105c000cu, 0x04076f18u);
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
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0008u, 0x00000000u);
    writeGuestU32(0x105c0014u, 0x00000010u);
    writeGuestU32(0x105c0004u, 0x104089a8u);
    writeGuestU32(0x105c000cu, 0x04076f24u);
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
    writeGuestU32(0x105c0010u, res0);
    writeGuestU32(0x105c0014u, 0x00000120u);
    writeGuestU32(0x105c0008u, 0x040776f8u);
    writeGuestU32(0x105c000cu, 0x040777ccu);
    writeGuestU32(0x105c0004u, 0x104092e8u);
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
    writeGuestU32(0x105c0004u, 0x1040946cu);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0008u, 0x04077ab0u);
    writeGuestU32(0x105c0014u, 0x0000000cu);
    writeGuestU32(0x105c000cu, 0x04077ac8u);
}

[[maybe_unused]] void initHkType_04077c68() {
    registerHkClass(0x105bd258u, 0x1040957cu, 0x105bd330u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104097bcu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105c000cu, 0x04077bbcu);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0008u, 0x04077ba4u);
    writeGuestU32(0x105c0014u, 0x00000040u);
    writeGuestU32(0x105c0004u, 0x104095acu);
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
    writeGuestU32(0x105c000cu, 0x04077c64u);
    writeGuestU32(0x105c0010u, 0x00000000u);
    writeGuestU32(0x105c0004u, 0x10409770u);
    writeGuestU32(0x105c0014u, 0x00000020u);
    writeGuestU32(0x105c0008u, 0x04077c4cu);
}

[[maybe_unused]] void initHkType_04078ac8() {
    const u32 rd0 = readGuestU32(0x1048020cu);
    writeGuestU32(0x10480218u, rd0);
    registerHkClass(0x105bd450u, 0x10409a4cu, 0x105bacb4u, 0x00000120u, 0x00000000u, 0x00000000u,
                    0x10409aacu, 0x00000001u, 0x10480210u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
}

[[maybe_unused]] void initHkType_040a5da4() {
    registerHkClass(0x105bd514u, 0x1040b120u, 0x105bacb4u, 0x00000088u, 0x00000000u, 0x00000000u,
                    0x1040b178u, 0x00000002u, 0x1040b2b0u, 0x00000006u, 0x1040b1a0u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0410db04() {
    registerHkClass(0x105c97a0u, 0x1040d44cu, 0x105bacb4u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_041c326c() {
    registerHkClass(0x105c9c08u, 0x104119b0u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10411a14u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x10411a2cu);
    writeGuestU32(0x105c9c40u, 0x041c31ccu);
    writeGuestU32(0x105c9c3cu, 0x104119c8u);
    writeGuestU32(0x105c9c4cu, 0x00000014u);
    writeGuestU32(0x105c9c38u, 0x104119b0u);
    writeGuestU32(0x105c9c48u, res0);
    writeGuestU32(0x105c9c44u, 0x041c3258u);
}

[[maybe_unused]] void initHkType_041c3570() {
    registerHkClass(0x105c9c50u, 0x10411a64u, 0x105ca2c8u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10411ae4u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10411b14u);
    writeGuestU32(0x105d0010u, res0);
    writeGuestU32(0x105d0014u, 0x0000001cu);
    writeGuestU32(0x105d0008u, 0x041c3400u);
    writeGuestU32(0x105d0004u, 0x10411a7cu);
    writeGuestU32(0x105d000cu, 0x041c3508u);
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

[[maybe_unused]] void initHkType_041c63e8() {
    registerHkClass(0x105c9d28u, 0x10411e10u, 0x105bacb4u, 0x000000c0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10411ee4u, 0x0000000fu, 0x1041204cu, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x10411da8u);
    writeGuestU32(0x105c9d60u, 0x041c61ecu);
    writeGuestU32(0x105c9d5cu, 0x10411e1cu);
    writeGuestU32(0x105c9d6cu, 0x000000c0u);
    writeGuestU32(0x105c9d58u, 0x10411e10u);
    writeGuestU32(0x105c9d68u, res0);
    writeGuestU32(0x105c9d64u, 0x041c63c8u);
}

[[maybe_unused]] void initHkType_041c6a34() {
    const u32 rd0 = readGuestU32(0x104803ecu);
    writeGuestU32(0x10480458u, rd0);
    writeGuestU32(0x10480440u, rd0);
    registerHkClass(0x105c9db8u, 0x104121bcu, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104803f0u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x041c6990u);
    writeGuestU32(0x105d0004u, 0x104121d4u);
    writeGuestU32(0x105d0014u, 0x00000040u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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

[[maybe_unused]] void initHkType_041c71a4() {
    registerHkClass(0x105c9ed8u, 0x10412530u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041259cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x104125b4u);
    writeGuestU32(0x105c9f10u, 0x041c7104u);
    writeGuestU32(0x105c9f0cu, 0x1041254cu);
    writeGuestU32(0x105c9f1cu, 0x00000014u);
    writeGuestU32(0x105c9f08u, 0x10412530u);
    writeGuestU32(0x105c9f18u, res0);
    writeGuestU32(0x105c9f14u, 0x041c7190u);
}

[[maybe_unused]] void initHkType_041c7420() {
    const u32 rd0 = readGuestU32(0x104804b4u);
    writeGuestU32(0x10480470u, rd0);
    registerHkClass(0x105c9f20u, 0x104125f4u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10480468u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105c9f60u, 0x00000000u);
    writeGuestU32(0x105c9f50u, 0x104125f4u);
    writeGuestU32(0x105c9f54u, 0x10412610u);
    writeGuestU32(0x105c9f58u, 0x00000000u);
    writeGuestU32(0x105c9f5cu, 0x041c7338u);
    writeGuestU32(0x105c9f64u, 0x00000004u);
    registerHkClass(0x105c9f68u, 0x10412630u, 0x105bacb4u, 0x0000008cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10412704u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10412694u);
    writeGuestU32(0x105c9fa0u, 0x041c733cu);
    writeGuestU32(0x105c9f9cu, 0x10412644u);
    writeGuestU32(0x105c9facu, 0x0000008cu);
    writeGuestU32(0x105c9f98u, 0x10412630u);
    writeGuestU32(0x105c9fa8u, res1);
    writeGuestU32(0x105c9fa4u, 0x041c740cu);
}

[[maybe_unused]] void initHkType_041c811c() {
    registerHkClass(0x105c9fb0u, 0x104127b4u, 0x00000000u, 0x00000054u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041290cu, 0x0000000bu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105d0008u, 0x041c7e60u);
    writeGuestU32(0x105d0004u, 0x104127d0u);
    writeGuestU32(0x105d0014u, 0x00000054u);
    writeGuestU32(0x105d000cu, 0x041c7f58u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x0000000cu);
    writeGuestU32(0x105d0004u, 0x10412a70u);
    writeGuestU32(0x105d0008u, 0x041c8398u);
    writeGuestU32(0x105d000cu, 0x041c83ccu);
}

[[maybe_unused]] void initHkType_041c8768() {
    const u32 rd0 = readGuestU32(0x10480548u);
    writeGuestU32(0x1048056cu, rd0);
    registerHkClass(0x105ca0d0u, 0x10412c90u, 0x105bacb4u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x10412d40u, 0x00000001u, 0x1048054cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x10412d20u);
    writeGuestU32(0x105ca108u, 0x041c86b8u);
    writeGuestU32(0x105ca104u, 0x10412cacu);
    writeGuestU32(0x105ca114u, 0x00000018u);
    writeGuestU32(0x105ca100u, 0x10412c90u);
    writeGuestU32(0x105ca110u, res1);
    writeGuestU32(0x105ca10cu, 0x041c8754u);
}

[[maybe_unused]] void initHkType_041c89ac() {
    registerHkClass(0x105ca118u, 0x10412da0u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10412e04u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x10412e1cu);
    writeGuestU32(0x105ca150u, 0x041c890cu);
    writeGuestU32(0x105ca14cu, 0x10412db8u);
    writeGuestU32(0x105ca15cu, 0x00000014u);
    writeGuestU32(0x105ca148u, 0x10412da0u);
    writeGuestU32(0x105ca158u, res0);
    writeGuestU32(0x105ca154u, 0x041c8998u);
}

[[maybe_unused]] void initHkType_041c8be0() {
    registerHkClass(0x105ca160u, 0x10412e54u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10412ebcu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x10412ed4u);
    writeGuestU32(0x105ca198u, 0x041c8b40u);
    writeGuestU32(0x105ca194u, 0x10412e70u);
    writeGuestU32(0x105ca1a4u, 0x00000014u);
    writeGuestU32(0x105ca190u, 0x10412e54u);
    writeGuestU32(0x105ca1a0u, res0);
    writeGuestU32(0x105ca19cu, 0x041c8bccu);
}

[[maybe_unused]] void initHkType_041c8e24() {
    const u32 rd0 = readGuestU32(0x1048060cu);
    writeGuestU32(0x1048059cu, rd0);
    registerHkClass(0x105ca1a8u, 0x10412f14u, 0x105bacb4u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1048057cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x10412f7cu);
    writeGuestU32(0x105ca1e0u, 0x041c8d74u);
    writeGuestU32(0x105ca1dcu, 0x10412f28u);
    writeGuestU32(0x105ca1ecu, 0x00000018u);
    writeGuestU32(0x105ca1d8u, 0x10412f14u);
    writeGuestU32(0x105ca1e8u, res1);
    writeGuestU32(0x105ca1e4u, 0x041c8e10u);
}

[[maybe_unused]] void initHkType_041c9078() {
    const u32 rd0 = readGuestU32(0x1048060cu);
    writeGuestU32(0x104805ccu, rd0);
    registerHkClass(0x105ca1f0u, 0x10412fa0u, 0x105bacb4u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104805acu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res1 = finishHkTypeInfo(0x10413000u);
    writeGuestU32(0x105ca228u, 0x041c8fc8u);
    writeGuestU32(0x105ca224u, 0x10412fb4u);
    writeGuestU32(0x105ca234u, 0x00000018u);
    writeGuestU32(0x105ca220u, 0x10412fa0u);
    writeGuestU32(0x105ca230u, res1);
    writeGuestU32(0x105ca22cu, 0x041c9064u);
}

[[maybe_unused]] void initHkType_041c9500() {
    const u32 rd0 = readGuestU32(0x1048060cu);
    writeGuestU32(0x104805fcu, rd0);
    registerHkClass(0x105ca280u, 0x104130dcu, 0x105bacb4u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104805dcu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res1 = finishHkTypeInfo(0x10413144u);
    writeGuestU32(0x105ca2b8u, 0x041c9450u);
    writeGuestU32(0x105ca2b4u, 0x104130f0u);
    writeGuestU32(0x105ca2c4u, 0x00000018u);
    writeGuestU32(0x105ca2b0u, 0x104130dcu);
    writeGuestU32(0x105ca2c0u, res1);
    writeGuestU32(0x105ca2bcu, 0x041c94ecu);
}

[[maybe_unused]] void initHkType_041c9b34() {
    registerHkClass(0x105ca310u, 0x104131b8u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x10413250u, 0x00000001u, 0x10413220u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105ca348u, 0x041c9a54u);
    writeGuestU32(0x105ca344u, 0x104131c8u);
    writeGuestU32(0x105ca354u, 0x00000008u);
    writeGuestU32(0x105ca340u, 0x104131b8u);
    writeGuestU32(0x105ca350u, 0x00000000u);
    writeGuestU32(0x105ca34cu, 0x041c9a88u);
}

[[maybe_unused]] void initHkType_041ca184() {
    const u32 rd0 = readGuestU32(0x10480610u);
    writeGuestU32(0x1048061cu, rd0);
    registerHkClass(0x105ca3a0u, 0x1041344cu, 0x105bacb4u, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x104134dcu, 0x00000001u, 0x10480614u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x104134ccu);
    writeGuestU32(0x105ca3d8u, 0x041ca0a4u);
    writeGuestU32(0x105ca3d4u, 0x1041345cu);
    writeGuestU32(0x105ca3e4u, 0x0000002cu);
    writeGuestU32(0x105ca3d0u, 0x1041344cu);
    writeGuestU32(0x105ca3e0u, res1);
    writeGuestU32(0x105ca3dcu, 0x041ca170u);
}

[[maybe_unused]] void initHkType_041ca3f0() {
    const u32 rd0 = readGuestU32(0x1048068cu);
    writeGuestU32(0x10480698u, rd0);
    registerHkClass(0x105ca3e8u, 0x104135acu, 0x105bacb4u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x10413644u, 0x00000001u, 0x10480690u, 0x0000000bu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    const u32 res1 = finishHkTypeInfo(0x10413634u);
    writeGuestU32(0x105ca420u, 0x041ca370u);
    writeGuestU32(0x105ca41cu, 0x104135b8u);
    writeGuestU32(0x105ca42cu, 0x00000050u);
    writeGuestU32(0x105ca418u, 0x104135acu);
    writeGuestU32(0x105ca428u, res1);
    writeGuestU32(0x105ca424u, 0x041ca3dcu);
}

[[maybe_unused]] void initHkType_041cacb8() {
    const u32 rd0 = readGuestU32(0x10480798u);
    writeGuestU32(0x1048095cu, rd0);
    registerHkClass(0x105ca430u, 0x10413734u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1048093cu, 0x00000003u, 0x1041384cu, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x0000000cu);
    writeGuestU32(0x105d0008u, 0x041caa60u);
    writeGuestU32(0x105d0004u, 0x1041374cu);
    writeGuestU32(0x105d000cu, 0x041caa78u);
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
    writeGuestU32(0x105d0008u, 0x041cab20u);
    writeGuestU32(0x105d0014u, 0x000000c0u);
    writeGuestU32(0x105d0004u, 0x104137a0u);
    writeGuestU32(0x105d000cu, 0x041caca4u);
    writeGuestU32(0x105d0010u, res3);
}

[[maybe_unused]] void initHkType_041cbea8() {
    registerHkClass(0x105ca508u, 0x10413f78u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10413fe8u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ca544u, 0x041cbcd4u);
    writeGuestU32(0x105ca540u, 0x041cbc9cu);
    writeGuestU32(0x105ca54cu, 0x00000008u);
    writeGuestU32(0x105ca53cu, 0x10413f90u);
    writeGuestU32(0x105ca548u, 0x00000000u);
    writeGuestU32(0x105ca538u, 0x10413f78u);
    registerHkClass(0x105ca550u, 0x10413facu, 0x105ca2c8u, 0x00000064u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10414078u, 0x0000000au, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000005u);
    const u32 res0 = finishHkTypeInfo(0x10413f68u);
    writeGuestU32(0x105ca588u, 0x041cbce8u);
    writeGuestU32(0x105ca584u, 0x10413fb4u);
    writeGuestU32(0x105ca594u, 0x00000064u);
    writeGuestU32(0x105ca580u, 0x10413facu);
    writeGuestU32(0x105ca590u, res0);
    writeGuestU32(0x105ca58cu, 0x041cbe94u);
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
    writeGuestU32(0x105d0008u, 0x041cc770u);
    writeGuestU32(0x105d0010u, res0);
    writeGuestU32(0x105d0004u, 0x10414320u);
    writeGuestU32(0x105d0014u, 0x00000014u);
    writeGuestU32(0x105d000cu, 0x041cc7fcu);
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

[[maybe_unused]] void initHkType_041cd31c() {
    registerHkClass(0x105ca748u, 0x104145a0u, 0x105bacb4u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10414618u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x10414648u);
    writeGuestU32(0x105ca780u, 0x041cd24cu);
    writeGuestU32(0x105ca77cu, 0x104145bcu);
    writeGuestU32(0x105ca78cu, 0x00000020u);
    writeGuestU32(0x105ca778u, 0x104145a0u);
    writeGuestU32(0x105ca788u, res0);
    writeGuestU32(0x105ca784u, 0x041cd308u);
}

[[maybe_unused]] void initHkType_041cd8e8() {
    registerHkClass(0x105ca790u, 0x10414674u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104146a4u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ca7c8u, 0x041cd624u);
    writeGuestU32(0x105ca7c4u, 0x10414688u);
    writeGuestU32(0x105ca7d4u, 0x00000010u);
    writeGuestU32(0x105ca7c0u, 0x10414674u);
    writeGuestU32(0x105ca7d0u, 0x00000000u);
    writeGuestU32(0x105ca7ccu, 0x041cd694u);
}

[[maybe_unused]] void initHkType_041cf65c() {
    registerHkClass(0x105ca810u, 0x10414cd4u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10414d90u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d0008u, 0x041cf2ccu);
    writeGuestU32(0x105d0004u, 0x10414cf8u);
    writeGuestU32(0x105d0014u, 0x0000000cu);
    writeGuestU32(0x105d000cu, 0x041cf300u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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

[[maybe_unused]] void initHkType_041fade0() {
    registerHkClass(0x105ca8c0u, 0x10416004u, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10416118u, 0x0000000du, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105ca8f8u, 0x00000000u);
    writeGuestU32(0x105ca904u, 0x00000040u);
    writeGuestU32(0x105ca8f4u, 0x10416018u);
    writeGuestU32(0x105ca8f0u, 0x10416004u);
    writeGuestU32(0x105ca8fcu, 0x041faddcu);
    writeGuestU32(0x105ca900u, 0x00000000u);
}

[[maybe_unused]] void initHkType_041faea0() {
    registerHkClass(0x105ca908u, 0x10416250u, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041631cu, 0x0000000au, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105ca940u, 0x00000000u);
    writeGuestU32(0x105ca94cu, 0x00000040u);
    writeGuestU32(0x105ca93cu, 0x10416268u);
    writeGuestU32(0x105ca938u, 0x10416250u);
    writeGuestU32(0x105ca944u, 0x041fae9cu);
    writeGuestU32(0x105ca948u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0421aa60() {
    registerHkClass(0x105caf44u, 0x1041a7d0u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041a858u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105caf7cu, 0x00000000u);
    writeGuestU32(0x105caf84u, 0x00000000u);
    writeGuestU32(0x105caf78u, 0x1041a7f8u);
    writeGuestU32(0x105caf74u, 0x1041a7d0u);
    writeGuestU32(0x105caf88u, 0x00000004u);
    writeGuestU32(0x105caf80u, 0x0421a92cu);
    registerHkClass(0x105caf8cu, 0x1041a820u, 0x105b8fdcu, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041a900u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x103f3778u);
    writeGuestU32(0x105cafc4u, 0x0421a930u);
    writeGuestU32(0x105cafc0u, 0x1041a83cu);
    writeGuestU32(0x105cafd0u, 0x0000002cu);
    writeGuestU32(0x105cafbcu, 0x1041a820u);
    writeGuestU32(0x105cafccu, res0);
    writeGuestU32(0x105cafc8u, 0x0421aa4cu);
}

[[maybe_unused]] void initHkType_0421ad1c() {
    registerHkClass(0x105cafd4u, 0x1041a978u, 0x00000000u, 0x000001c0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041ab6cu, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x0421abc4u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x000001c0u);
    writeGuestU32(0x105d0004u, 0x1041a998u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1041ad0cu);
    writeGuestU32(0x105d0014u, 0x00000014u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x0421aefcu);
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
    writeGuestU32(0x105d000cu, 0x0421b184u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000300u);
    writeGuestU32(0x105d0004u, 0x1041ae9cu);
    writeGuestU32(0x105d0010u, 0x00000000u);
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

[[maybe_unused]] void initHkType_0421b5f0() {
    registerHkClass(0x105cb214u, 0x1041b3b8u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041b500u, 0x0000000au, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105cb24cu, 0x00000000u);
    writeGuestU32(0x105cb254u, 0x00000000u);
    writeGuestU32(0x105cb248u, 0x1041b3dcu);
    writeGuestU32(0x105cb244u, 0x1041b3b8u);
    writeGuestU32(0x105cb258u, 0x00000020u);
    writeGuestU32(0x105cb250u, 0x0421b4bcu);
    registerHkClass(0x105cb25cu, 0x1041b404u, 0x105b8fdcu, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041b46cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x10422264u);
    writeGuestU32(0x105cb2a0u, 0x00000020u);
    writeGuestU32(0x105cb290u, 0x1041b424u);
    writeGuestU32(0x105cb29cu, res0);
    writeGuestU32(0x105cb298u, 0x0421b5dcu);
    writeGuestU32(0x105cb294u, 0x0421b4c0u);
    writeGuestU32(0x105cb28cu, 0x1041b404u);
}

[[maybe_unused]] void initHkType_0421b88c() {
    registerHkClass(0x105cb2a4u, 0x1041b5f0u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041b694u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cb2dcu, 0x00000000u);
    writeGuestU32(0x105cb2e8u, 0x00000008u);
    writeGuestU32(0x105cb2d8u, 0x1041b618u);
    writeGuestU32(0x105cb2e0u, 0x0421b758u);
    writeGuestU32(0x105cb2e4u, 0x00000000u);
    writeGuestU32(0x105cb2d4u, 0x1041b5f0u);
    registerHkClass(0x105cb2ecu, 0x1041b644u, 0x105b8accu, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x1041b6d4u, 0x00000001u, 0x1041b784u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x103f0b80u);
    writeGuestU32(0x105cb324u, 0x0421b75cu);
    writeGuestU32(0x105cb320u, 0x1041b664u);
    writeGuestU32(0x105cb330u, 0x0000002cu);
    writeGuestU32(0x105cb31cu, 0x1041b644u);
    writeGuestU32(0x105cb32cu, res0);
    writeGuestU32(0x105cb328u, 0x0421b878u);
}

[[maybe_unused]] void initHkType_0421bb24() {
    registerHkClass(0x105cb334u, 0x1041b82cu, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041b940u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1041b850u);
    writeGuestU32(0x105d0014u, 0x00000020u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x0421b9f0u);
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
    writeGuestU32(0x105d0014u, 0x00000180u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1041bb5cu);
    writeGuestU32(0x105d000cu, 0x0421bc90u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d000cu, 0x0421bca0u);
    writeGuestU32(0x105d0004u, 0x1041bc98u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000200u);
    writeGuestU32(0x105d0008u, 0x00000000u);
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
    writeGuestU32(0x105d000cu, 0x0421bca8u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000400u);
    writeGuestU32(0x105d0004u, 0x1041bd4cu);
    registerHkClass(0x105cb724u, 0x1041bd7cu, 0x00000000u, 0x00000044u, 0x00000000u, 0x00000000u,
                    0x1041beecu, 0x00000001u, 0x1041c200u, 0x00000009u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1041bd94u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x0421bcacu);
    writeGuestU32(0x105d0014u, 0x00000044u);
    writeGuestU32(0x105d000cu, 0x0421bda4u);
}

[[maybe_unused]] void initHkType_0421c628() {
    const u32 rd0 = readGuestU32(0x104809f8u);
    writeGuestU32(0x10480a34u, rd0);
    registerHkClass(0x105cb76cu, 0x1041c2d8u, 0x105b8accu, 0x0000006cu, 0x00000000u, 0x00000000u,
                    0x1041c324u, 0x00000001u, 0x104809fcu, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0421d3d8() {
    registerHkClass(0x105cb8bcu, 0x1041c654u, 0x105b8accu, 0x00000068u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041c6bcu, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
}

[[maybe_unused]] void initHkType_0421e7e0() {
    registerHkClass(0x105cba54u, 0x1041cba8u, 0x00000000u, 0x00000140u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041cd84u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x0421e688u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000140u);
    writeGuestU32(0x105d0004u, 0x1041cbd0u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1041ceccu);
    writeGuestU32(0x105d0014u, 0x00000010u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x0421e9c0u);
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

[[maybe_unused]] void initHkType_042237b0() {
    registerHkClass(0x105cbe2cu, 0x1041da90u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041db24u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cbe60u, 0x1041dab8u);
    writeGuestU32(0x105cbe70u, 0x00000004u);
    writeGuestU32(0x105cbe64u, 0x00000000u);
    writeGuestU32(0x105cbe68u, 0x0422367cu);
    writeGuestU32(0x105cbe5cu, 0x1041da90u);
    writeGuestU32(0x105cbe6cu, 0x00000000u);
    registerHkClass(0x105cbe74u, 0x1041dae4u, 0x105b8accu, 0x00000028u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041dba8u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x103f1c08u);
    writeGuestU32(0x105cbeacu, 0x04223680u);
    writeGuestU32(0x105cbea8u, 0x1041db04u);
    writeGuestU32(0x105cbeb8u, 0x00000028u);
    writeGuestU32(0x105cbea4u, 0x1041dae4u);
    writeGuestU32(0x105cbeb4u, res0);
    writeGuestU32(0x105cbeb0u, 0x0422379cu);
}

[[maybe_unused]] void initHkType_04223c68() {
    registerHkClass(0x105cbf04u, 0x1041dcb8u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041de90u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cbf44u, 0x00000000u);
    writeGuestU32(0x105cbf40u, 0x04223b28u);
    writeGuestU32(0x105cbf48u, 0x00000010u);
    writeGuestU32(0x105cbf34u, 0x1041dcb8u);
    writeGuestU32(0x105cbf38u, 0x1041dce4u);
    writeGuestU32(0x105cbf3cu, 0x00000000u);
    const u32 rd0 = readGuestU32(0x10480aa0u);
    writeGuestU32(0x10480af4u, rd0);
    registerHkClass(0x105cbf4cu, 0x1041dd14u, 0x105b8fdcu, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x1041dd64u, 0x00000002u, 0x10480aa4u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    const u32 res1 = finishHkTypeInfo(0x10422648u);
    writeGuestU32(0x105cbf84u, 0x04223b2cu);
    writeGuestU32(0x105cbf80u, 0x1041dd30u);
    writeGuestU32(0x105cbf90u, 0x0000002cu);
    writeGuestU32(0x105cbf7cu, 0x1041dd14u);
    writeGuestU32(0x105cbf8cu, res1);
    writeGuestU32(0x105cbf88u, 0x04223c54u);
}

[[maybe_unused]] void initHkType_04223f2c() {
    registerHkClass(0x105cbf94u, 0x1041df08u, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041e020u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1041df34u);
    writeGuestU32(0x105d0014u, 0x00000050u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x04223dd8u);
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

[[maybe_unused]] void initHkType_04224208() {
    registerHkClass(0x105cc024u, 0x1041e0c8u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041e314u, 0x00000004u, 0x1041e17cu, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc05cu, 0x00000000u);
    writeGuestU32(0x105cc064u, 0x00000000u);
    writeGuestU32(0x105cc060u, 0x04224080u);
    writeGuestU32(0x105cc068u, 0x00000030u);
    const u32 rd0 = readGuestU32(0x10480b1cu);
    writeGuestU32(0x105cc058u, 0x1041e0f4u);
    writeGuestU32(0x105cc054u, 0x1041e0c8u);
    writeGuestU32(0x10480bd0u, rd0);
    registerHkClass(0x105cc06cu, 0x1041e124u, 0x105b8accu, 0x00000048u, 0x00000000u, 0x00000000u,
                    0x1041e1d4u, 0x00000001u, 0x10480b20u, 0x0000000au, 0x1041e19cu, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res1 = finishHkTypeInfo(0x103f30a8u);
    writeGuestU32(0x105cc0a4u, 0x04224084u);
    writeGuestU32(0x105cc0a0u, 0x1041e140u);
    writeGuestU32(0x105cc0b0u, 0x00000048u);
    writeGuestU32(0x105cc09cu, 0x1041e124u);
    writeGuestU32(0x105cc0acu, res1);
    writeGuestU32(0x105cc0a8u, 0x042241f4u);
}

[[maybe_unused]] void initHkType_042244b8() {
    registerHkClass(0x105cc0b4u, 0x1041e374u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041e410u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cc0ecu, 0x00000000u);
    writeGuestU32(0x105cc0f8u, 0x00000004u);
    writeGuestU32(0x105cc0e8u, 0x1041e3a0u);
    writeGuestU32(0x105cc0f0u, 0x04224384u);
    writeGuestU32(0x105cc0f4u, 0x00000000u);
    writeGuestU32(0x105cc0e4u, 0x1041e374u);
    registerHkClass(0x105cc0fcu, 0x1041e3d0u, 0x105b8accu, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x1041e450u, 0x00000001u, 0x1041e4ccu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x103f1db4u);
    writeGuestU32(0x105cc134u, 0x04224388u);
    writeGuestU32(0x105cc130u, 0x1041e3ecu);
    writeGuestU32(0x105cc140u, 0x00000024u);
    writeGuestU32(0x105cc12cu, 0x1041e3d0u);
    writeGuestU32(0x105cc13cu, res0);
    writeGuestU32(0x105cc138u, 0x042244a4u);
}

[[maybe_unused]] void initHkType_04224aa0() {
    registerHkClass(0x105cc144u, 0x1041e514u, 0x00000000u, 0x00000220u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041eda4u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x04224614u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000220u);
    writeGuestU32(0x105d0004u, 0x1041e540u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1041e650u);
    writeGuestU32(0x105d000cu, 0x04224620u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000160u);
    registerHkClass(0x105cc264u, 0x1041e680u, 0x00000000u, 0x000000e0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041eec4u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x000000e0u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1041e6acu);
    writeGuestU32(0x105d000cu, 0x04224624u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d0004u, 0x1041e80cu);
    writeGuestU32(0x105d000cu, 0x04224634u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000080u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x0422463cu);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1041e8a4u);
    writeGuestU32(0x105d0014u, 0x00000180u);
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
    writeGuestU32(0x105d0004u, 0x1041e9a4u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x04224648u);
    writeGuestU32(0x105d0014u, 0x00000200u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    registerHkClass(0x105cc534u, 0x1041e9d4u, 0x00000000u, 0x00000300u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041f044u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1041ea00u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000300u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x0422464cu);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000074u);
    writeGuestU32(0x105d0004u, 0x1041eaa8u);
    writeGuestU32(0x105d0008u, 0x04224654u);
    writeGuestU32(0x105d000cu, 0x042247dcu);
}

[[maybe_unused]] void initHkType_04225380() {
    const u32 rd0 = readGuestU32(0x10480c10u);
    writeGuestU32(0x10480c4cu, rd0);
    registerHkClass(0x105cc60cu, 0x1041f224u, 0x105b8accu, 0x000000acu, 0x00000000u, 0x00000000u,
                    0x1041f274u, 0x00000001u, 0x10480c14u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
}

[[maybe_unused]] void initHkType_04226400() {
    registerHkClass(0x105cc75cu, 0x1041f5e4u, 0x105b8accu, 0x000000a4u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041f668u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
}

[[maybe_unused]] void initHkType_04227c80() {
    registerHkClass(0x105cc93cu, 0x1041fba8u, 0x105b8e74u, 0x00000048u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041fc28u, 0x00000003u, 0x1041fbf0u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104227f8u);
    writeGuestU32(0x105cc974u, 0x04227b08u);
    writeGuestU32(0x105cc970u, 0x1041fbc4u);
    writeGuestU32(0x105cc980u, 0x00000048u);
    writeGuestU32(0x105cc96cu, 0x1041fba8u);
    writeGuestU32(0x105cc97cu, res0);
    writeGuestU32(0x105cc978u, 0x04227c6cu);
}

[[maybe_unused]] void initHkType_042283b4() {
    registerHkClass(0x105cc9ccu, 0x1041fde0u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041fe88u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cca00u, 0x1041fe10u);
    writeGuestU32(0x105cca10u, 0x00000004u);
    writeGuestU32(0x105cca04u, 0x00000000u);
    writeGuestU32(0x105cca08u, 0x04228260u);
    writeGuestU32(0x105cc9fcu, 0x1041fde0u);
    writeGuestU32(0x105cca0cu, 0x00000000u);
    registerHkClass(0x105cca14u, 0x1041fe44u, 0x105b8accu, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1041ff24u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x103f3304u);
    writeGuestU32(0x105cca4cu, 0x04228264u);
    writeGuestU32(0x105cca48u, 0x1041fe64u);
    writeGuestU32(0x105cca58u, 0x00000030u);
    writeGuestU32(0x105cca44u, 0x1041fe44u);
    writeGuestU32(0x105cca54u, res0);
    writeGuestU32(0x105cca50u, 0x042283a0u);
}

[[maybe_unused]] void initHkType_042289d0() {
    registerHkClass(0x105ccaecu, 0x104201c4u, 0x00000000u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10420250u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105ccb2cu, 0x00000000u);
    writeGuestU32(0x105ccb24u, 0x00000000u);
    writeGuestU32(0x105ccb30u, 0x00000002u);
    writeGuestU32(0x105ccb1cu, 0x104201c4u);
    writeGuestU32(0x105ccb28u, 0x04228834u);
    writeGuestU32(0x105ccb20u, 0x104201e4u);
    registerHkClass(0x105ccb34u, 0x10420204u, 0x105b8accu, 0x00000058u, 0x00000000u, 0x00000000u,
                    0x104202a0u, 0x00000001u, 0x10420414u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000004u);
    const u32 res0 = finishHkTypeInfo(0x103f05fcu);
    writeGuestU32(0x105ccb6cu, 0x04228838u);
    writeGuestU32(0x105ccb68u, 0x10420214u);
    writeGuestU32(0x105ccb78u, 0x00000058u);
    writeGuestU32(0x105ccb64u, 0x10420204u);
    writeGuestU32(0x105ccb74u, res0);
    writeGuestU32(0x105ccb70u, 0x042289bcu);
}

[[maybe_unused]] void initHkType_04228f14() {
    registerHkClass(0x105ccbc4u, 0x104206a0u, 0x00000000u, 0x00000100u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042083cu, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x04228dbcu);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000100u);
    writeGuestU32(0x105d0004u, 0x104206c4u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x10420950u);
    writeGuestU32(0x105d0014u, 0x0000000cu);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x042290f4u);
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
    writeGuestU32(0x105d000cu, 0x04229924u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x000000c0u);
    writeGuestU32(0x105d0004u, 0x10420c08u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x10420e3cu);
    writeGuestU32(0x105d0014u, 0x0000000cu);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x04229c5cu);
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

[[maybe_unused]] void initHkType_0422bcc4() {
    registerHkClass(0x105ccf24u, 0x104213c8u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10421514u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105ccf5cu, 0x00000000u);
    writeGuestU32(0x105ccf64u, 0x00000000u);
    writeGuestU32(0x105ccf58u, 0x104213f0u);
    writeGuestU32(0x105ccf54u, 0x104213c8u);
    writeGuestU32(0x105ccf68u, 0x00000010u);
    writeGuestU32(0x105ccf60u, 0x0422bb90u);
    registerHkClass(0x105ccf6cu, 0x1042141cu, 0x105b8fdcu, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042158cu, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x103ef69cu);
    writeGuestU32(0x105ccfa4u, 0x0422bb94u);
    writeGuestU32(0x105ccfa0u, 0x10421438u);
    writeGuestU32(0x105ccfb0u, 0x00000030u);
    writeGuestU32(0x105ccf9cu, 0x1042141cu);
    writeGuestU32(0x105ccfacu, res0);
    writeGuestU32(0x105ccfa8u, 0x0422bcb0u);
}

[[maybe_unused]] void initHkType_0422c324() {
    registerHkClass(0x105ccffcu, 0x1042182cu, 0x00000000u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104218d8u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x10421858u);
    writeGuestU32(0x105d0014u, 0x00000006u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x0422c0d0u);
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
    writeGuestU32(0x105d000cu, 0x0422c47cu);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000160u);
    writeGuestU32(0x105d0004u, 0x10421b78u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d000cu, 0x0422c8f4u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000020u);
    writeGuestU32(0x105d0004u, 0x10421ed4u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d0008u, 0x0423d6d4u);
    writeGuestU32(0x105d0004u, 0x104232f8u);
    writeGuestU32(0x105d000cu, 0x0423d708u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000040u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000008u);
    writeGuestU32(0x105d0004u, 0x104237f4u);
    writeGuestU32(0x105d0008u, 0x0423dcd4u);
    writeGuestU32(0x105d000cu, 0x0423dd2cu);
}

[[maybe_unused]] void initHkType_0423df28() {
    const u32 rd0 = readGuestU32(0x10480aa0u);
    writeGuestU32(0x10480db8u, rd0);
    registerHkClass(0x105cd65cu, 0x104238c8u, 0x105b95e8u, 0x0000004cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10480cf0u, 0x0000000bu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res1 = finishHkTypeInfo(0x10425f60u);
    writeGuestU32(0x105cd694u, 0x0423de0cu);
    writeGuestU32(0x105cd690u, 0x104238e4u);
    writeGuestU32(0x105cd6a0u, 0x0000004cu);
    writeGuestU32(0x105cd68cu, 0x104238c8u);
    writeGuestU32(0x105cd69cu, res1);
    writeGuestU32(0x105cd698u, 0x0423df14u);
}

[[maybe_unused]] void initHkType_0423e298() {
    const u32 rd0 = readGuestU32(0x10480b1cu);
    writeGuestU32(0x10480e90u, rd0);
    registerHkClass(0x105cd6ecu, 0x10423b40u, 0x105b9378u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10480df8u, 0x0000000du, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res1 = finishHkTypeInfo(0x1045caa4u);
    writeGuestU32(0x105cd724u, 0x0423e19cu);
    writeGuestU32(0x105cd720u, 0x10423b60u);
    writeGuestU32(0x105cd730u, 0x00000040u);
    writeGuestU32(0x105cd71cu, 0x10423b40u);
    writeGuestU32(0x105cd72cu, res1);
    writeGuestU32(0x105cd728u, 0x0423e284u);
}

[[maybe_unused]] void initHkType_0423e774() {
    registerHkClass(0x105cd7c4u, 0x10423eb8u, 0x105bacb4u, 0x00000018u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x10423f20u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x103f4244u);
    writeGuestU32(0x105cd7fcu, 0x0423e6f8u);
    writeGuestU32(0x105cd7f8u, 0x10423ed8u);
    writeGuestU32(0x105cd808u, 0x00000018u);
    writeGuestU32(0x105cd7f4u, 0x10423eb8u);
    writeGuestU32(0x105cd804u, res0);
    writeGuestU32(0x105cd800u, 0x0423e760u);
}

[[maybe_unused]] void initHkType_0423e990() {
    registerHkClass(0x105cd854u, 0x1042406cu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104240c4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x0000000cu);
    writeGuestU32(0x105d000cu, 0x0423e98cu);
    writeGuestU32(0x105d0004u, 0x10424088u);
    writeGuestU32(0x105d0008u, 0x0423e988u);
    registerHkClass(0x105cd89cu, 0x104240a8u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0423eb34() {
    const u32 rd0 = readGuestU32(0x10480f30u);
    writeGuestU32(0x10480f3cu, rd0);
    registerHkClass(0x105cd8ccu, 0x104240dcu, 0x105b95b8u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x1042414cu, 0x00000001u, 0x10480f34u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x1042618cu);
    writeGuestU32(0x105cd904u, 0x0423ea98u);
    writeGuestU32(0x105cd900u, 0x104240fcu);
    writeGuestU32(0x105cd910u, 0x00000014u);
    writeGuestU32(0x105cd8fcu, 0x104240dcu);
    writeGuestU32(0x105cd90cu, res1);
    writeGuestU32(0x105cd908u, 0x0423eb20u);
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
    const u32 rd2 = readGuestU32(0x1047f814u);
    writeGuestU32(0x105d0008u, 0x0423f2a4u);
    writeGuestU32(0x10480ffcu, rd2);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000008u);
    writeGuestU32(0x105d000cu, 0x0423f2f4u);
    writeGuestU32(0x105d0004u, 0x10424754u);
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
    writeGuestU32(0x105d0004u, 0x104247dcu);
    writeGuestU32(0x105d0008u, 0x0423f364u);
    writeGuestU32(0x105d000cu, 0x0423f398u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000050u);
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
    writeGuestU32(0x105d0004u, 0x10424c64u);
    writeGuestU32(0x105d0014u, 0x00000088u);
    writeGuestU32(0x105d000cu, 0x0423fdc8u);
    writeGuestU32(0x105d0010u, res6);
    writeGuestU32(0x105d0008u, 0x0423fbe0u);
}

[[maybe_unused]] void initHkType_04240964() {
    registerHkClass(0x105cdddcu, 0x104253e8u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10425444u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cde14u, 0x042408c8u);
    writeGuestU32(0x105cde10u, 0x10425404u);
    writeGuestU32(0x105cde20u, 0x0000000cu);
    writeGuestU32(0x105cde0cu, 0x104253e8u);
    writeGuestU32(0x105cde1cu, 0x00000000u);
    writeGuestU32(0x105cde18u, 0x04240920u);
}

[[maybe_unused]] void initHkType_04240c60() {
    const u32 rd0 = readGuestU32(0x1048100cu);
    writeGuestU32(0x10481018u, rd0);
    registerHkClass(0x105cde6cu, 0x10425624u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x1042569cu, 0x00000001u, 0x10481010u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000008u);
    writeGuestU32(0x105d0004u, 0x10425640u);
    writeGuestU32(0x105d0008u, 0x04240bf4u);
    writeGuestU32(0x105d000cu, 0x04240c4cu);
}

[[maybe_unused]] void initHkType_042410cc() {
    const u32 rd0 = readGuestU32(0x10481040u);
    writeGuestU32(0x10481064u, rd0);
    registerHkClass(0x105cdf44u, 0x10425934u, 0x105b9378u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x10425984u, 0x00000001u, 0x10481044u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10426ea8u);
    writeGuestU32(0x105cdf7cu, 0x04240ff0u);
    writeGuestU32(0x105cdf78u, 0x10425950u);
    writeGuestU32(0x105cdf88u, 0x00000030u);
    writeGuestU32(0x105cdf74u, 0x10425934u);
    writeGuestU32(0x105cdf84u, res1);
    writeGuestU32(0x105cdf80u, 0x042410b8u);
}

[[maybe_unused]] void initHkType_042449d8() {
    registerHkClass(0x105ce02cu, 0x10426ffcu, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10427044u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x10428784u);
    writeGuestU32(0x105ce064u, 0x04244938u);
    writeGuestU32(0x105ce060u, 0x10427020u);
    writeGuestU32(0x105ce070u, 0x00000014u);
    writeGuestU32(0x105ce05cu, 0x10426ffcu);
    writeGuestU32(0x105ce06cu, res0);
    writeGuestU32(0x105ce068u, 0x042449c4u);
}

[[maybe_unused]] void initHkType_04244ee0() {
    registerHkClass(0x105ce104u, 0x1042721cu, 0x105bacb4u, 0x00000098u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10427350u, 0x0000000eu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x10428a54u);
    writeGuestU32(0x105d0010u, res0);
    writeGuestU32(0x105d0004u, 0x10427234u);
    writeGuestU32(0x105d0014u, 0x00000098u);
    writeGuestU32(0x105d000cu, 0x04244e2cu);
    writeGuestU32(0x105d0008u, 0x04244df8u);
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

[[maybe_unused]] void initHkType_042453fc() {
    registerHkClass(0x105ce1dcu, 0x10427530u, 0x105ce074u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x104276c4u, 0x00000001u, 0x1042763cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1042766cu);
    writeGuestU32(0x105ce214u, 0x04245264u);
    writeGuestU32(0x105ce210u, 0x10427558u);
    writeGuestU32(0x105ce220u, 0x00000060u);
    writeGuestU32(0x105ce20cu, 0x10427530u);
    writeGuestU32(0x105ce21cu, res0);
    writeGuestU32(0x105ce218u, 0x042453e8u);
}

[[maybe_unused]] void initHkType_04245728() {
    registerHkClass(0x105ce254u, 0x10427764u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10427d2cu, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105ce28cu, 0x00000000u);
    writeGuestU32(0x105ce298u, 0x00000020u);
    writeGuestU32(0x105ce288u, 0x1042779cu);
    writeGuestU32(0x105ce290u, 0x042456dcu);
    writeGuestU32(0x105ce294u, 0x00000000u);
    writeGuestU32(0x105ce284u, 0x10427764u);
    registerHkClass(0x105ce29cu, 0x104277d8u, 0x105b96a8u, 0x00000094u, 0x00000000u, 0x00000000u,
                    0x104278d0u, 0x00000003u, 0x10427bd4u, 0x0000000bu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x10428c7cu);
    writeGuestU32(0x105ce2d4u, 0x042456e0u);
    writeGuestU32(0x105ce2d0u, 0x104277fcu);
    writeGuestU32(0x105ce2e0u, 0x00000094u);
    writeGuestU32(0x105ce2ccu, 0x104277d8u);
    writeGuestU32(0x105ce2dcu, res0);
    writeGuestU32(0x105ce2d8u, 0x04245714u);
}

[[maybe_unused]] void initHkType_042459d4() {
    registerHkClass(0x105ce2e4u, 0x10427decu, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10427f2cu, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x10427e18u);
    writeGuestU32(0x105d0014u, 0x00000010u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x04245890u);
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
    writeGuestU32(0x105d000cu, 0x04245cf0u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1042808cu);
    writeGuestU32(0x105d0014u, 0x00000004u);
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

[[maybe_unused]] void initHkType_0424fd48() {
    registerHkClass(0x105ce4b8u, 0x104295a4u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10429784u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd0 = readGuestU32(0x10481230u);
    writeGuestU32(0x105ce4f8u, 0x00000000u);
    writeGuestU32(0x105ce4fcu, 0x00000010u);
    writeGuestU32(0x105ce4ecu, 0x104295bcu);
    writeGuestU32(0x1048126cu, rd0);
    writeGuestU32(0x105ce4f4u, 0x0424fc20u);
    writeGuestU32(0x105ce4f0u, 0x00000000u);
    writeGuestU32(0x105ce4e8u, 0x104295a4u);
    registerHkClass(0x105ce500u, 0x104295d4u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10481234u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105ce544u, 0x0000000cu);
    writeGuestU32(0x105ce540u, 0x00000000u);
    writeGuestU32(0x105ce534u, 0x104295ecu);
    writeGuestU32(0x105ce530u, 0x104295d4u);
    writeGuestU32(0x105ce538u, 0x0424fc24u);
    writeGuestU32(0x105ce53cu, 0x0424fc3cu);
    registerHkClass(0x105ce548u, 0x10429604u, 0x105bacb4u, 0x00000038u, 0x00000000u, 0x00000000u,
                    0x104296c8u, 0x00000001u, 0x104297e4u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x104296b8u);
    writeGuestU32(0x105ce580u, 0x0424fc40u);
    writeGuestU32(0x105ce57cu, 0x10429618u);
    writeGuestU32(0x105ce58cu, 0x00000038u);
    writeGuestU32(0x105ce578u, 0x10429604u);
    writeGuestU32(0x105ce588u, res1);
    writeGuestU32(0x105ce584u, 0x0424fd34u);
}

[[maybe_unused]] void initHkType_04263c64() {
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

[[maybe_unused]] void initHkType_04272340() {
    registerHkClass(0x105cee20u, 0x1042c368u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042c398u, 0x00000001u, 0x1042c390u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cee58u, 0x04272338u);
    writeGuestU32(0x105cee54u, 0x1042c37cu);
    writeGuestU32(0x105cee64u, 0x00000004u);
    writeGuestU32(0x105cee50u, 0x1042c368u);
    writeGuestU32(0x105cee60u, 0x00000000u);
    writeGuestU32(0x105cee5cu, 0x0427233cu);
}

[[maybe_unused]] void initHkType_04272410() {
    registerHkClass(0x105cee68u, 0x1042c3bcu, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042c3ecu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105ceea0u, 0x04272408u);
    writeGuestU32(0x105cee9cu, 0x1042c3d4u);
    writeGuestU32(0x105ceeacu, 0x00000008u);
    writeGuestU32(0x105cee98u, 0x1042c3bcu);
    writeGuestU32(0x105ceea8u, 0x00000000u);
    writeGuestU32(0x105ceea4u, 0x0427240cu);
}

[[maybe_unused]] void initHkType_042724d4() {
    const u32 rd0 = readGuestU32(0x10481a1cu);
    writeGuestU32(0x10481a28u, rd0);
    registerHkClass(0x105ceeb0u, 0x1042c434u, 0x105bacb4u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x1042c464u, 0x00000001u, 0x10481a20u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
}

[[maybe_unused]] void initHkType_04272568() {
    const u32 rd0 = readGuestU32(0x10481a38u);
    writeGuestU32(0x10481a44u, rd0);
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
    writeGuestU32(0x105d0004u, 0x1042c54cu);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x042725f8u);
    writeGuestU32(0x105d0014u, 0x00000010u);
    writeGuestU32(0x105d000cu, 0x04272644u);
}

[[maybe_unused]] void initHkType_042727bc() {
    const u32 rd0 = readGuestU32(0x10481ad4u);
    writeGuestU32(0x10481af8u, rd0);
    registerHkClass(0x105cef60u, 0x1042c774u, 0x105bacb4u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x1042c820u, 0x00000001u, 0x10481ad8u, 0x0000000au, 0x1042c934u, 0x00000000u,
                    0x00000000u, 0x0000000du);
    const u32 res1 = finishHkTypeInfo(0x1042c7e8u);
    writeGuestU32(0x105cef98u, 0x04272728u);
    writeGuestU32(0x105cef94u, 0x1042c78cu);
    writeGuestU32(0x105cefa4u, 0x00000070u);
    writeGuestU32(0x105cef90u, 0x1042c774u);
    writeGuestU32(0x105cefa0u, res1);
    writeGuestU32(0x105cef9cu, 0x042727a8u);
}

[[maybe_unused]] void initHkType_042729c0() {
    registerHkClass(0x105cefa8u, 0x1042c978u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042cbd4u, 0x00000003u, 0x1042cb70u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105cefdcu, 0x1042c99cu);
    writeGuestU32(0x105cefecu, 0x0000000cu);
    writeGuestU32(0x105cefe0u, 0x00000000u);
    writeGuestU32(0x105cefe4u, 0x04272914u);
    writeGuestU32(0x105cefd8u, 0x1042c978u);
    writeGuestU32(0x105cefe8u, 0x00000000u);
    registerHkClass(0x105ceff0u, 0x1042c9c4u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042cac0u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x1042cb00u);
    writeGuestU32(0x105cf028u, 0x04272918u);
    writeGuestU32(0x105cf02cu, 0x042729a4u);
    writeGuestU32(0x105cf030u, res0);
    writeGuestU32(0x105cf020u, 0x1042c9c4u);
    writeGuestU32(0x105cf024u, 0x1042c9e0u);
    writeGuestU32(0x105cf034u, 0x00000014u);
    registerHkClass(0x105cf038u, 0x1042ca00u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042cb10u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cf078u, 0x00000000u);
    writeGuestU32(0x105cf07cu, 0x00000020u);
    writeGuestU32(0x105cf068u, 0x1042ca00u);
    writeGuestU32(0x105cf06cu, 0x1042ca24u);
    writeGuestU32(0x105cf074u, 0x042729b8u);
    writeGuestU32(0x105cf070u, 0x00000000u);
    registerHkClass(0x105cf080u, 0x1042ca4cu, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042cb40u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cf0c0u, 0x00000000u);
    writeGuestU32(0x105cf0b4u, 0x1042ca70u);
    writeGuestU32(0x105cf0b8u, 0x00000000u);
    writeGuestU32(0x105cf0bcu, 0x042729bcu);
    writeGuestU32(0x105cf0c4u, 0x00000020u);
    writeGuestU32(0x105cf0b0u, 0x1042ca4cu);
}

[[maybe_unused]] void initHkType_04272e20() {
    registerHkClass(0x105cf110u, 0x1042cd90u, 0x105bacb4u, 0x00000010u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x1042cda8u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04272ee8() {
    const u32 rd0 = readGuestU32(0x10481bc8u);
    const u32 rd1 = readGuestU32(0x10481bccu);
    writeGuestU32(0x10481db8u, rd0);
    writeGuestU32(0x10481da0u, rd1);
    registerHkClass(0x105cf144u, 0x1042cdc0u, 0x105bacb4u, 0x000000a0u, 0x00000000u, 0x00000000u,
                    0x1042cedcu, 0x00000003u, 0x10481bd0u, 0x00000017u, 0x1042d14cu, 0x00000000u,
                    0x00000000u, 0x0000001eu);
    const u32 res2 = finishHkTypeInfo(0x103f7130u);
    writeGuestU32(0x105d0008u, 0x04272ea0u);
    writeGuestU32(0x105d0014u, 0x000000a0u);
    writeGuestU32(0x105d0004u, 0x1042cdd0u);
    writeGuestU32(0x105d000cu, 0x04272ed4u);
    writeGuestU32(0x105d0010u, res2);
}

[[maybe_unused]] void initHkType_04272fe8() {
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

[[maybe_unused]] void initHkType_04273624() {
    registerHkClass(0x105cf2bcu, 0x1042d540u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042d5e4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cf2f8u, 0x04273564u);
    writeGuestU32(0x105cf2f4u, 0x04273510u);
    writeGuestU32(0x105cf300u, 0x0000000cu);
    writeGuestU32(0x105cf2fcu, 0x00000000u);
    writeGuestU32(0x105cf2f0u, 0x1042d568u);
    writeGuestU32(0x105cf2ecu, 0x1042d540u);
    registerHkClass(0x105cf304u, 0x1042d594u, 0x105bacb4u, 0x000000c0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042d72cu, 0x00000011u, 0x1042d8c4u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x1042d5fcu);
    writeGuestU32(0x105cf33cu, 0x042735dcu);
    writeGuestU32(0x105cf338u, 0x1042d5b0u);
    writeGuestU32(0x105cf348u, 0x000000c0u);
    writeGuestU32(0x105cf334u, 0x1042d594u);
    writeGuestU32(0x105cf344u, res0);
    writeGuestU32(0x105cf340u, 0x04273610u);
}

[[maybe_unused]] void initHkType_042737dc() {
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
    writeGuestU32(0x105d0004u, 0x1042db08u);
    writeGuestU32(0x105d0014u, 0x000000f0u);
    writeGuestU32(0x105d000cu, 0x04273a14u);
    writeGuestU32(0x105d0010u, res1);
    writeGuestU32(0x105d0008u, 0x042739e0u);
}

[[maybe_unused]] void initHkType_04273bf4() {
    registerHkClass(0x105cf478u, 0x1042dd2cu, 0x00000000u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042de48u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 rd0 = readGuestU32(0x1047fb1cu);
    writeGuestU32(0x10481fccu, rd0);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000002u);
    writeGuestU32(0x105d000cu, 0x04273ba0u);
    writeGuestU32(0x105d0004u, 0x1042dd4cu);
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
    writeGuestU32(0x105d000cu, 0x04273be0u);
    writeGuestU32(0x105d0004u, 0x1042dde4u);
    writeGuestU32(0x105d0014u, 0x00000030u);
    writeGuestU32(0x105d0008u, 0x04273bacu);
    writeGuestU32(0x105d0010u, res1);
}

[[maybe_unused]] void initHkType_04273eb0() {
    const u32 rd0 = readGuestU32(0x10481fdcu);
    writeGuestU32(0x10482018u, rd0);
    registerHkClass(0x105cf59cu, 0x1042e0a0u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10481fe0u, 0x00000003u, 0x1042e138u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cf5d8u, 0x04273ea8u);
    writeGuestU32(0x105cf5dcu, 0x00000000u);
    writeGuestU32(0x105cf5ccu, 0x1042e0a0u);
    writeGuestU32(0x105cf5e0u, 0x0000000cu);
    writeGuestU32(0x105cf5d0u, 0x1042e0c4u);
    writeGuestU32(0x105cf5d4u, 0x04273e90u);
    registerHkClass(0x105cf5e4u, 0x1042e0e8u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x1042e178u, 0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cf61cu, 0x00000000u);
    writeGuestU32(0x105cf628u, 0x00000001u);
    writeGuestU32(0x105cf618u, 0x1042e104u);
    writeGuestU32(0x105cf614u, 0x1042e0e8u);
    writeGuestU32(0x105cf620u, 0x04273eacu);
    writeGuestU32(0x105cf624u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04274050() {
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
    writeGuestU32(0x105d0004u, 0x1042e27cu);
    writeGuestU32(0x105d0014u, 0x00000080u);
    writeGuestU32(0x105d000cu, 0x0427403cu);
    writeGuestU32(0x105d0010u, res1);
    writeGuestU32(0x105d0008u, 0x04274008u);
}

[[maybe_unused]] void initHkType_04274274() {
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
    writeGuestU32(0x105d000cu, 0x042745ccu);
    writeGuestU32(0x10482188u, rd0);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x042745c8u);
    writeGuestU32(0x105d0004u, 0x1042e7ecu);
    writeGuestU32(0x105d0014u, 0x00000004u);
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

[[maybe_unused]] void initHkType_04274728() {
    registerHkClass(0x105cf874u, 0x1042e96cu, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042ea38u, 0x00000006u, 0x1042e9acu, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105cf8acu, 0x04274720u);
    writeGuestU32(0x105cf8a8u, 0x1042e98cu);
    writeGuestU32(0x105cf8b8u, 0x00000020u);
    writeGuestU32(0x105cf8a4u, 0x1042e96cu);
    writeGuestU32(0x105cf8b4u, 0x00000000u);
    writeGuestU32(0x105cf8b0u, 0x04274724u);
}

[[maybe_unused]] void initHkType_04274830() {
    registerHkClass(0x105cf8bcu, 0x1042eac8u, 0x00000000u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042eb84u, 0x00000003u, 0x1042eb3cu, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105cf8f4u, 0x042747f4u);
    writeGuestU32(0x105cf8f0u, 0x1042eaecu);
    writeGuestU32(0x105cf8ecu, 0x1042eac8u);
    writeGuestU32(0x105cf8fcu, 0x00000000u);
    writeGuestU32(0x105cf900u, 0x00000070u);
    writeGuestU32(0x105cf8f8u, 0x04274828u);
    registerHkClass(0x105cf904u, 0x1042eb14u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cf93cu, 0x00000000u);
    writeGuestU32(0x105cf948u, 0x00000001u);
    writeGuestU32(0x105cf938u, 0x1042eb28u);
    writeGuestU32(0x105cf934u, 0x1042eb14u);
    writeGuestU32(0x105cf940u, 0x0427482cu);
    writeGuestU32(0x105cf944u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04274cac() {
    const u32 rd0 = readGuestU32(0x1048219cu);
    const u32 rd1 = readGuestU32(0x10482198u);
    writeGuestU32(0x104822e0u, rd0);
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
    writeGuestU32(0x105d0008u, 0x04274b38u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x04274b6cu);
    writeGuestU32(0x105d0014u, 0x00000060u);
    writeGuestU32(0x105d0004u, 0x1042ecf0u);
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

[[maybe_unused]] void initHkType_04274fd4() {
    registerHkClass(0x105cfb00u, 0x1042f44cu, 0x00000000u, 0x00000080u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042f560u, 0x0000000du, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000007u);
    writeGuestU32(0x105cfb38u, 0x04274fccu);
    writeGuestU32(0x105cfb34u, 0x1042f464u);
    writeGuestU32(0x105cfb44u, 0x00000080u);
    writeGuestU32(0x105cfb30u, 0x1042f44cu);
    writeGuestU32(0x105cfb40u, 0x00000000u);
    writeGuestU32(0x105cfb3cu, 0x04274fd0u);
}

[[maybe_unused]] void initHkType_042751c0() {
    const u32 rd0 = readGuestU32(0x10482320u);
    writeGuestU32(0x104823ecu, rd0);
    registerHkClass(0x105cfb90u, 0x1042f708u, 0x00000000u, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x1042f7d8u, 0x00000001u, 0x10482324u, 0x00000009u, 0x1042f85cu, 0x00000000u,
                    0x00000000u, 0x00000008u);
    writeGuestU32(0x105d0004u, 0x1042f720u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x042751a4u);
    writeGuestU32(0x105d0014u, 0x00000024u);
    writeGuestU32(0x105d000cu, 0x042751bcu);
}

[[maybe_unused]] void initHkType_0427539c() {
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
    writeGuestU32(0x105d0004u, 0x1042f984u);
    writeGuestU32(0x105d0014u, 0x00000024u);
    writeGuestU32(0x105d000cu, 0x04275388u);
    writeGuestU32(0x105d0010u, res1);
    writeGuestU32(0x105d0008u, 0x04275354u);
}

[[maybe_unused]] void initHkType_04275604() {
    registerHkClass(0x105cfcb4u, 0x1042fbd4u, 0x00000000u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042fc70u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105cfcf8u, 0x00000002u);
    writeGuestU32(0x105cfcecu, 0x042755b4u);
    writeGuestU32(0x105cfce8u, 0x1042fbfcu);
    writeGuestU32(0x105cfce4u, 0x1042fbd4u);
    writeGuestU32(0x105cfcf4u, 0x00000000u);
    writeGuestU32(0x105cfcf0u, 0x042755b8u);
    registerHkClass(0x105cfcfcu, 0x1042fc28u, 0x105bacb4u, 0x00000048u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1042fd84u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x1042fca0u);
    writeGuestU32(0x105cfd34u, 0x042755bcu);
    writeGuestU32(0x105cfd30u, 0x1042fc44u);
    writeGuestU32(0x105cfd40u, 0x00000048u);
    writeGuestU32(0x105cfd2cu, 0x1042fc28u);
    writeGuestU32(0x105cfd3cu, res0);
    writeGuestU32(0x105cfd38u, 0x042755f0u);
}

[[maybe_unused]] void initHkType_042758e0() {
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
    writeGuestU32(0x10482574u, rd0);
    writeGuestU32(0x105d000cu, 0x04275818u);
    writeGuestU32(0x105d0014u, 0x00000018u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1042feacu);
    writeGuestU32(0x105d0008u, 0x042757c4u);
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
    writeGuestU32(0x105d0004u, 0x10430830u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x04275d48u);
    writeGuestU32(0x105d0014u, 0x00000050u);
    writeGuestU32(0x105d000cu, 0x04275d94u);
}

[[maybe_unused]] void initHkType_04275fac() {
    registerHkClass(0x105cff44u, 0x10430b1cu, 0x00000000u, 0x00000110u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10430b60u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105cff7cu, 0x04275e7cu);
    writeGuestU32(0x105cff78u, 0x10430b3cu);
    writeGuestU32(0x105cff88u, 0x00000110u);
    writeGuestU32(0x105cff74u, 0x10430b1cu);
    writeGuestU32(0x105cff84u, 0x00000000u);
    writeGuestU32(0x105cff80u, 0x04275ed4u);
}

[[maybe_unused]] void initHkType_042760bc() {
    registerHkClass(0x105cff8cu, 0x10430ba8u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10430c3cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x10430bccu);
    writeGuestU32(0x105d0014u, 0x00000008u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x04276070u);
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
    writeGuestU32(0x105d0004u, 0x10430e78u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x04276280u);
    writeGuestU32(0x105d0014u, 0x00000030u);
    writeGuestU32(0x105d000cu, 0x04276298u);
}

[[maybe_unused]] void initHkType_042763c4() {
    registerHkClass(0x105d0094u, 0x10430fb4u, 0x00000000u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10431278u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d00d4u, 0x00000000u);
    writeGuestU32(0x105d00d8u, 0x00000018u);
    const u32 rd0 = readGuestU32(0x104827e8u);
    writeGuestU32(0x104827f4u, rd0);
    writeGuestU32(0x105d00c8u, 0x10430fc8u);
    writeGuestU32(0x105d00d0u, 0x04276374u);
    writeGuestU32(0x105d00ccu, 0x00000000u);
    writeGuestU32(0x105d00c4u, 0x10430fb4u);
    registerHkClass(0x105d00dcu, 0x10430fe0u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104827ecu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d011cu, 0x00000000u);
    writeGuestU32(0x105d0118u, 0x04276378u);
    writeGuestU32(0x105d0110u, 0x10430ff4u);
    writeGuestU32(0x105d0114u, 0x00000000u);
    writeGuestU32(0x105d010cu, 0x10430fe0u);
    writeGuestU32(0x105d0120u, 0x00000008u);
    registerHkClass(0x105d0124u, 0x1043100cu, 0x105bacb4u, 0x00000080u, 0x00000000u, 0x00000000u,
                    0x10431080u, 0x00000002u, 0x104311b8u, 0x00000008u, 0x104310b8u, 0x00000000u,
                    0x00000000u, 0x0000000au);
    const u32 res1 = finishHkTypeInfo(0x104310a8u);
    writeGuestU32(0x105d015cu, 0x0427637cu);
    writeGuestU32(0x105d0158u, 0x1043101cu);
    writeGuestU32(0x105d0168u, 0x00000080u);
    writeGuestU32(0x105d0154u, 0x1043100cu);
    writeGuestU32(0x105d0164u, res1);
    writeGuestU32(0x105d0160u, 0x042763b0u);
}

[[maybe_unused]] void initHkType_042768c4() {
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
    writeGuestU32(0x105d0014u, 0x00000050u);
    writeGuestU32(0x105d0008u, 0x04276724u);
    writeGuestU32(0x105d0010u, res1);
    writeGuestU32(0x105d000cu, 0x042767b0u);
    writeGuestU32(0x105d0004u, 0x10431470u);
    registerHkClass(0x105d0244u, 0x1043149cu, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104317b8u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d0014u, 0x00000030u);
    writeGuestU32(0x105d0008u, 0x042767c4u);
    writeGuestU32(0x105d000cu, 0x042768bcu);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x104314b8u);
}

[[maybe_unused]] void initHkType_04276c6c() {
    const u32 rd0 = readGuestU32(0x10481bc8u);
    const u32 rd1 = readGuestU32(0x1048281cu);
    writeGuestU32(0x104829a8u, rd0);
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

[[maybe_unused]] void initHkType_04276dd0() {
    registerHkClass(0x105d02dcu, 0x10431a40u, 0x105bacb4u, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10431bd0u, 0x00000009u, 0x10431accu, 0x00000000u,
                    0x00000000u, 0x00000006u);
    const u32 res0 = finishHkTypeInfo(0x10431aacu);
    writeGuestU32(0x105d0314u, 0x04276d60u);
    writeGuestU32(0x105d0310u, 0x10431a5cu);
    writeGuestU32(0x105d0320u, 0x00000024u);
    writeGuestU32(0x105d030cu, 0x10431a40u);
    writeGuestU32(0x105d031cu, res0);
    writeGuestU32(0x105d0318u, 0x04276dbcu);
}

[[maybe_unused]] void initHkType_04276fcc() {
    const u32 rd0 = readGuestU32(0x104829b8u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x0000006cu);
    writeGuestU32(0x105d0008u, 0x042772d4u);
    writeGuestU32(0x105d000cu, 0x04277308u);
    writeGuestU32(0x105d0004u, 0x10431f80u);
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

[[maybe_unused]] void initHkType_042776fc() {
    registerHkClass(0x105d04dcu, 0x104323f0u, 0x105d0554u, 0x00000090u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10432418u, 0x00000001u, 0x10432430u, 0x00000000u,
                    0x00000000u, 0x00000001u);
}

[[maybe_unused]] void initHkType_042777bc() {
    registerHkClass(0x105d050cu, 0x10432460u, 0x105baa1cu, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104324bcu, 0x00000004u, 0x10432494u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x103f8d34u);
    writeGuestU32(0x105d0544u, 0x04277774u);
    writeGuestU32(0x105d0540u, 0x10432470u);
    writeGuestU32(0x105d0550u, 0x00000060u);
    writeGuestU32(0x105d053cu, 0x10432460u);
    writeGuestU32(0x105d054cu, res0);
    writeGuestU32(0x105d0548u, 0x042777a8u);
}

[[maybe_unused]] void initHkType_042778d4() {
    const u32 rd0 = readGuestU32(0x10482a68u);
    const u32 rd1 = readGuestU32(0x10482a6cu);
    writeGuestU32(0x10482ad8u, rd0);
    writeGuestU32(0x10482af0u, rd1);
    registerHkClass(0x105d0554u, 0x1043251cu, 0x105d0824u, 0x00000080u, 0x00000000u, 0x00000000u,
                    0x10432594u, 0x00000002u, 0x10482a70u, 0x00000008u, 0x104325bcu, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res2 = finishHkTypeInfo(0x103f8e40u);
    writeGuestU32(0x105d058cu, 0x0427788cu);
    writeGuestU32(0x105d0588u, 0x10432540u);
    writeGuestU32(0x105d0598u, 0x00000080u);
    writeGuestU32(0x105d0584u, 0x1043251cu);
    writeGuestU32(0x105d0594u, res2);
    writeGuestU32(0x105d0590u, 0x042778c0u);
}

[[maybe_unused]] void initHkType_042779dc() {
    const u32 rd0 = readGuestU32(0x10482b30u);
    writeGuestU32(0x10482b84u, rd0);
    registerHkClass(0x105d059cu, 0x104326c8u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x1043274cu, 0x00000001u, 0x10482b34u, 0x00000004u, 0x10432760u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d0004u, 0x104326e8u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x042779c0u);
    writeGuestU32(0x105d0014u, 0x00000020u);
    writeGuestU32(0x105d000cu, 0x042779d8u);
}

[[maybe_unused]] void initHkType_04277ab8() {
    registerHkClass(0x105d05e4u, 0x104327dcu, 0x00000000u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10432830u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d061cu, 0x04277ab0u);
    writeGuestU32(0x105d0618u, 0x104327f0u);
    writeGuestU32(0x105d0628u, 0x00000060u);
    writeGuestU32(0x105d0614u, 0x104327dcu);
    writeGuestU32(0x105d0624u, 0x00000000u);
    writeGuestU32(0x105d0620u, 0x04277ab4u);
}

[[maybe_unused]] void initHkType_04277b88() {
    registerHkClass(0x105d062cu, 0x10432878u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x104329b8u, 0x00000002u, 0x104329e0u, 0x00000002u, 0x10432938u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000008u);
    writeGuestU32(0x105d000cu, 0x04277b7cu);
    writeGuestU32(0x105d0004u, 0x10432898u);
    writeGuestU32(0x105d0008u, 0x04277b78u);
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
    writeGuestU32(0x105d0004u, 0x10432d14u);
    writeGuestU32(0x105d0014u, 0x00000050u);
    writeGuestU32(0x105d000cu, 0x04277e18u);
    writeGuestU32(0x105d0010u, res0);
    writeGuestU32(0x105d0008u, 0x04277d60u);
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

[[maybe_unused]] void initHkType_0427837c() {
    const u32 rd0 = readGuestU32(0x10482bc8u);
    writeGuestU32(0x10482c04u, rd0);
    registerHkClass(0x105d0824u, 0x10433050u, 0x105bacb4u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x104330c8u, 0x00000003u, 0x10482bccu, 0x00000007u, 0x10433104u, 0x00000000u,
                    0x00000000u, 0x00000004u);
}

[[maybe_unused]] void initHkType_042784b0() {
    registerHkClass(0x105d0854u, 0x10433380u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043342cu, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d088cu, 0x04278408u);
    writeGuestU32(0x105d0888u, 0x104333a8u);
    writeGuestU32(0x105d0898u, 0x00000030u);
    writeGuestU32(0x105d0884u, 0x10433380u);
    writeGuestU32(0x105d0894u, 0x00000000u);
    writeGuestU32(0x105d0890u, 0x0427840cu);
}

[[maybe_unused]] void initHkType_0427857c() {
    registerHkClass(0x105d089cu, 0x104334a4u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10433508u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d08d4u, 0x04278574u);
    writeGuestU32(0x105d08d0u, 0x104334c4u);
    writeGuestU32(0x105d08e0u, 0x00000030u);
    writeGuestU32(0x105d08ccu, 0x104334a4u);
    writeGuestU32(0x105d08dcu, 0x00000000u);
    writeGuestU32(0x105d08d8u, 0x04278578u);
}

[[maybe_unused]] void initHkType_04278764() {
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

[[maybe_unused]] void initHkType_042788c8() {
    registerHkClass(0x105d09a8u, 0x104336f0u, 0x00000000u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043379cu, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000004u);
    writeGuestU32(0x105d09e0u, 0x04278890u);
    writeGuestU32(0x105d09dcu, 0x10433714u);
    writeGuestU32(0x105d09ecu, 0x00000018u);
    writeGuestU32(0x105d09d8u, 0x104336f0u);
    writeGuestU32(0x105d09e8u, 0x00000000u);
    writeGuestU32(0x105d09e4u, 0x042788c4u);
}

[[maybe_unused]] void initHkType_042789d4() {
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
    writeGuestU32(0x105d000cu, 0x04278bfcu);
    writeGuestU32(0x105d0004u, 0x104339b8u);
    writeGuestU32(0x10482f24u, rd4);
    writeGuestU32(0x105d0014u, 0x000000e0u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x00000000u);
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
    registerHkClass(0x105d0becu, 0x10433df8u, 0x105bacb4u, 0x00000090u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043400cu, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000006u);
    const u32 res0 = finishHkTypeInfo(0x10433ef0u);
    writeGuestU32(0x105d0014u, 0x00000090u);
    writeGuestU32(0x105d0004u, 0x10433e20u);
    writeGuestU32(0x105d0008u, 0x04279150u);
    writeGuestU32(0x105d0010u, res0);
    writeGuestU32(0x105d000cu, 0x04279184u);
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
    registerHkClass(0x105d0cc8u, 0x10434114u, 0x105bacb4u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104346f8u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1043428cu);
    writeGuestU32(0x105d0008u, 0x042793e8u);
    writeGuestU32(0x105d0014u, 0x0000001cu);
    writeGuestU32(0x105d000cu, 0x04279444u);
    writeGuestU32(0x105d0004u, 0x10434130u);
    writeGuestU32(0x105d0010u, res0);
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
    writeGuestU32(0x105d0014u, 0x00000038u);
    writeGuestU32(0x105d0008u, 0x042794c8u);
    writeGuestU32(0x105d0004u, 0x104341b8u);
    writeGuestU32(0x105d0010u, res3);
    writeGuestU32(0x105d000cu, 0x042794fcu);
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

[[maybe_unused]] void initHkType_04289e24() {
    registerHkClass(0x105d0f08u, 0x104354b0u, 0x105d016cu, 0x00000080u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10435548u, 0x00000003u, 0x10435500u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x103fbea8u);
    writeGuestU32(0x105d0f40u, 0x04289ddcu);
    writeGuestU32(0x105d0f3cu, 0x104354d8u);
    writeGuestU32(0x105d0f4cu, 0x00000080u);
    writeGuestU32(0x105d0f38u, 0x104354b0u);
    writeGuestU32(0x105d0f48u, res0);
    writeGuestU32(0x105d0f44u, 0x04289e10u);
}

[[maybe_unused]] void initHkType_04289f3c() {
    registerHkClass(0x105d0f50u, 0x10435590u, 0x105d04dcu, 0x000000a0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104355e0u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x103fbf8cu);
    writeGuestU32(0x105d0f88u, 0x04289ef4u);
    writeGuestU32(0x105d0f84u, 0x104355b8u);
    writeGuestU32(0x105d0f94u, 0x000000a0u);
    writeGuestU32(0x105d0f80u, 0x10435590u);
    writeGuestU32(0x105d0f90u, res0);
    writeGuestU32(0x105d0f8cu, 0x04289f28u);
}

[[maybe_unused]] void initHkType_0428a8e8() {
    registerHkClass(0x105d0fe0u, 0x1043581cu, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10435b74u, 0x0000000cu, 0x10435c94u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x0428a8dcu);
    writeGuestU32(0x105d0004u, 0x10435844u);
    writeGuestU32(0x105d0014u, 0x00000030u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x0428a8e0u);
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

[[maybe_unused]] void initHkType_0428ab5c() {
    registerHkClass(0x105d1130u, 0x104365ecu, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10436618u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1168u, 0x00000000u);
    writeGuestU32(0x105d1174u, 0x00000010u);
    writeGuestU32(0x105d1164u, 0x104365f8u);
    writeGuestU32(0x105d1160u, 0x104365ecu);
    writeGuestU32(0x105d116cu, 0x0428ab58u);
    writeGuestU32(0x105d1170u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428ac18() {
    registerHkClass(0x105d1178u, 0x10436678u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10436698u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d11b0u, 0x00000000u);
    writeGuestU32(0x105d11bcu, 0x00000010u);
    writeGuestU32(0x105d11acu, 0x10436684u);
    writeGuestU32(0x105d11a8u, 0x10436678u);
    writeGuestU32(0x105d11b4u, 0x0428ac14u);
    writeGuestU32(0x105d11b8u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428ad08() {
    const u32 rd0 = readGuestU32(0x10482fc8u);
    writeGuestU32(0x10482fe8u, rd0);
    registerHkClass(0x105d11c0u, 0x104366b0u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x10436b48u, 0x00000001u, 0x10482fe0u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d11f8u, 0x00000000u);
    writeGuestU32(0x105d11fcu, 0x0428acd0u);
    writeGuestU32(0x105d11f4u, 0x104366c8u);
    writeGuestU32(0x105d11f0u, 0x104366b0u);
    writeGuestU32(0x105d1200u, 0x00000000u);
    writeGuestU32(0x105d1204u, 0x00000001u);
    registerHkClass(0x105d1208u, 0x104366e0u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x10436b5cu, 0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d124cu, 0x00000001u);
    writeGuestU32(0x105d1244u, 0x0428acd4u);
    writeGuestU32(0x105d123cu, 0x104366f8u);
    writeGuestU32(0x105d1238u, 0x104366e0u);
    writeGuestU32(0x105d1240u, 0x00000000u);
    writeGuestU32(0x105d1248u, 0x00000000u);
    registerHkClass(0x105d1250u, 0x10436714u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10436a40u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1290u, 0x00000000u);
    writeGuestU32(0x105d1280u, 0x10436714u);
    writeGuestU32(0x105d1284u, 0x10436730u);
    writeGuestU32(0x105d1294u, 0x00000004u);
    writeGuestU32(0x105d128cu, 0x0428acd8u);
    writeGuestU32(0x105d1288u, 0x00000000u);
    registerHkClass(0x105d1298u, 0x1043674cu, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10436a58u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d12d0u, 0x00000000u);
    writeGuestU32(0x105d12dcu, 0x00000004u);
    writeGuestU32(0x105d12d4u, 0x0428acdcu);
    writeGuestU32(0x105d12ccu, 0x10436764u);
    writeGuestU32(0x105d12c8u, 0x1043674cu);
    writeGuestU32(0x105d12d8u, 0x00000000u);
    registerHkClass(0x105d12e0u, 0x1043677cu, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10436a70u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d1324u, 0x00000004u);
    const u32 rd1 = readGuestU32(0x10482fd0u);
    writeGuestU32(0x105d131cu, 0x0428ace0u);
    writeGuestU32(0x105d1320u, 0x00000000u);
    writeGuestU32(0x10483030u, rd1);
    writeGuestU32(0x105d1310u, 0x1043677cu);
    writeGuestU32(0x105d1318u, 0x00000000u);
    writeGuestU32(0x105d1314u, 0x10436798u);
    registerHkClass(0x105d1328u, 0x104367b4u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x10436b70u, 0x00000001u, 0x10482ff8u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd2 = readGuestU32(0x10482fd4u);
    writeGuestU32(0x105d1364u, 0x0428ace4u);
    writeGuestU32(0x105d136cu, 0x0000000cu);
    writeGuestU32(0x105d1360u, 0x00000000u);
    writeGuestU32(0x105d1358u, 0x104367b4u);
    writeGuestU32(0x10483048u, rd2);
    writeGuestU32(0x105d1368u, 0x00000000u);
    writeGuestU32(0x105d135cu, 0x104367c8u);
    registerHkClass(0x105d1370u, 0x104367dcu, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x10436b84u, 0x00000001u, 0x10483040u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd3 = readGuestU32(0x10482fd8u);
    writeGuestU32(0x10483060u, rd3);
    writeGuestU32(0x105d13b0u, 0x00000000u);
    writeGuestU32(0x105d13a0u, 0x104367dcu);
    writeGuestU32(0x105d13b4u, 0x00000001u);
    writeGuestU32(0x105d13acu, 0x0428ace8u);
    writeGuestU32(0x105d13a4u, 0x104367ecu);
    writeGuestU32(0x105d13a8u, 0x00000000u);
    registerHkClass(0x105d13b8u, 0x10436800u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x10436b98u, 0x00000001u, 0x10483058u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d13fcu, 0x00000001u);
    writeGuestU32(0x105d13ecu, 0x1043681cu);
    writeGuestU32(0x105d13f4u, 0x0428acecu);
    writeGuestU32(0x105d13f8u, 0x00000000u);
    writeGuestU32(0x105d13f0u, 0x00000000u);
    writeGuestU32(0x105d13e8u, 0x10436800u);
    registerHkClass(0x105d1400u, 0x10436838u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10436af0u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1444u, 0x00000004u);
    writeGuestU32(0x105d1434u, 0x10436850u);
    writeGuestU32(0x105d143cu, 0x0428acf0u);
    writeGuestU32(0x105d1440u, 0x00000000u);
    writeGuestU32(0x105d1438u, 0x00000000u);
    writeGuestU32(0x105d1430u, 0x10436838u);
    registerHkClass(0x105d1448u, 0x10436868u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10436d38u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1488u, 0x00000000u);
    writeGuestU32(0x105d1478u, 0x10436868u);
    writeGuestU32(0x105d147cu, 0x10436880u);
    writeGuestU32(0x105d1480u, 0x00000000u);
    writeGuestU32(0x105d1484u, 0x0428acf4u);
    writeGuestU32(0x105d148cu, 0x00000010u);
    registerHkClass(0x105d1490u, 0x10436898u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10436d98u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d14d0u, 0x00000000u);
    writeGuestU32(0x105d14d4u, 0x00000010u);
    writeGuestU32(0x105d14c8u, 0x00000000u);
    writeGuestU32(0x105d14ccu, 0x0428acf8u);
    writeGuestU32(0x105d14c4u, 0x104368b0u);
    writeGuestU32(0x105d14c0u, 0x10436898u);
    registerHkClass(0x105d14d8u, 0x104368c8u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd4 = readGuestU32(0x10482fdcu);
    writeGuestU32(0x105d1518u, 0x00000000u);
    writeGuestU32(0x105d151cu, 0x00000001u);
    writeGuestU32(0x105d1510u, 0x00000000u);
    writeGuestU32(0x105d1508u, 0x104368c8u);
    writeGuestU32(0x105d150cu, 0x104368e0u);
    writeGuestU32(0x105d1514u, 0x0428acfcu);
    writeGuestU32(0x10483078u, rd4);
    registerHkClass(0x105d1520u, 0x104368f8u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x10436bacu, 0x00000001u, 0x10483070u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd5 = readGuestU32(0x10482fccu);
    writeGuestU32(0x104830c0u, rd5);
    writeGuestU32(0x105d1560u, 0x00000000u);
    writeGuestU32(0x105d1554u, 0x10436910u);
    writeGuestU32(0x105d1550u, 0x104368f8u);
    writeGuestU32(0x105d155cu, 0x0428ad00u);
    writeGuestU32(0x105d1558u, 0x00000000u);
    writeGuestU32(0x105d1564u, 0x00000001u);
    registerHkClass(0x105d1568u, 0x10436928u, 0x00000000u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10483088u, 0x00000009u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000004u);
    writeGuestU32(0x105d15a0u, 0x00000000u);
    writeGuestU32(0x105d1598u, 0x10436928u);
    writeGuestU32(0x105d159cu, 0x10436938u);
    writeGuestU32(0x105d15acu, 0x00000014u);
    writeGuestU32(0x105d15a4u, 0x0428ad04u);
    writeGuestU32(0x105d15a8u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428b4a0() {
    registerHkClass(0x105d15b0u, 0x10436df8u, 0x00000000u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10436e18u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d15e8u, 0x00000000u);
    writeGuestU32(0x105d15f4u, 0x00000002u);
    writeGuestU32(0x105d15e4u, 0x10436e04u);
    writeGuestU32(0x105d15e0u, 0x10436df8u);
    writeGuestU32(0x105d15ecu, 0x0428b49cu);
    writeGuestU32(0x105d15f0u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428b560() {
    registerHkClass(0x105d15f8u, 0x10436e30u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10436e98u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1638u, 0x00000000u);
    writeGuestU32(0x105d163cu, 0x00000008u);
    writeGuestU32(0x105d162cu, 0x10436e40u);
    writeGuestU32(0x105d1634u, 0x0428b558u);
    const u32 rd0 = readGuestU32(0x10483160u);
    writeGuestU32(0x105d1630u, 0x00000000u);
    writeGuestU32(0x105d1628u, 0x10436e30u);
    writeGuestU32(0x104831b4u, rd0);
    registerHkClass(0x105d1640u, 0x10436e54u, 0x00000000u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x10436ec8u, 0x00000001u, 0x10483164u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1678u, 0x00000000u);
    writeGuestU32(0x105d1684u, 0x00000014u);
    writeGuestU32(0x105d1674u, 0x10436e60u);
    writeGuestU32(0x105d1670u, 0x10436e54u);
    writeGuestU32(0x105d167cu, 0x0428b55cu);
    writeGuestU32(0x105d1680u, 0x00000000u);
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
    writeGuestU32(0x105d000cu, 0x0428b910u);
    writeGuestU32(0x105d0014u, 0x00000018u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x10436f10u);
    writeGuestU32(0x105d0010u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428b9ec() {
    const u32 rd0 = readGuestU32(0x104832a4u);
    writeGuestU32(0x10483370u, rd0);
    registerHkClass(0x105d16d0u, 0x1043743cu, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x10437480u, 0x00000002u, 0x104832a8u, 0x0000000au, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d1708u, 0x00000000u);
    writeGuestU32(0x105d1700u, 0x1043743cu);
    writeGuestU32(0x105d1704u, 0x10437444u);
    writeGuestU32(0x105d1714u, 0x00000030u);
    writeGuestU32(0x105d170cu, 0x0428b9e8u);
    writeGuestU32(0x105d1710u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428c768() {
    registerHkClass(0x105d1718u, 0x104375acu, 0x00000000u, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10437c50u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    registerHkClass(0x105d1748u, 0x104375acu, 0x00000000u, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10437cf8u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd0 = readGuestU32(0x1048356cu);
    writeGuestU32(0x104835c0u, rd0);
    writeGuestU32(0x104835d8u, rd0);
    registerHkClass(0x105d1778u, 0x104375b4u, 0x00000000u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x10437818u, 0x00000003u, 0x10483570u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    registerHkClass(0x105d1838u, 0x104375c4u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104376c0u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    registerHkClass(0x105d17a8u, 0x104375d4u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10437690u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd1 = readGuestU32(0x10483398u);
    const u32 rd2 = readGuestU32(0x1048339cu);
    writeGuestU32(0x104833f4u, rd1);
    writeGuestU32(0x1048343cu, rd2);
    writeGuestU32(0x1048340cu, rd1);
    registerHkClass(0x105d17d8u, 0x104375b4u, 0x00000000u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x10437854u, 0x00000003u, 0x104833a4u, 0x00000009u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd3 = readGuestU32(0x104833a0u);
    writeGuestU32(0x10483544u, rd3);
    registerHkClass(0x105d1808u, 0x104375acu, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x104377c0u, 0x00000002u, 0x1048347cu, 0x0000000au, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428c9f4() {
    registerHkClass(0x105d1868u, 0x10437fc0u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d18a0u, 0x00000000u);
    writeGuestU32(0x105d189cu, 0x10437fc8u);
    writeGuestU32(0x105d18acu, 0x00000001u);
    writeGuestU32(0x105d1898u, 0x10437fc0u);
    writeGuestU32(0x105d18a8u, 0x00000000u);
    writeGuestU32(0x105d18a4u, 0x0428c9f0u);
}

[[maybe_unused]] void initHkType_0428caa4() {
    registerHkClass(0x105d18b0u, 0x10437fd4u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x1043802cu, 0x00000001u, 0x104380f4u, 0x00000005u, 0x10438040u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d18e8u, 0x00000000u);
    writeGuestU32(0x105d18e0u, 0x10437fd4u);
    writeGuestU32(0x105d18e4u, 0x10437fecu);
    writeGuestU32(0x105d18f4u, 0x00000008u);
    writeGuestU32(0x105d18ecu, 0x0428caa0u);
    writeGuestU32(0x105d18f0u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428cb6c() {
    registerHkClass(0x105d18f8u, 0x1043816cu, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043818cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1930u, 0x00000000u);
    writeGuestU32(0x105d193cu, 0x00000020u);
    writeGuestU32(0x105d192cu, 0x1043817cu);
    writeGuestU32(0x105d1928u, 0x1043816cu);
    writeGuestU32(0x105d1934u, 0x0428cb68u);
    writeGuestU32(0x105d1938u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428cc2c() {
    registerHkClass(0x105d1940u, 0x104381dcu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10438268u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x0428cc24u);
    writeGuestU32(0x105d0014u, 0x0000000cu);
    writeGuestU32(0x105d0004u, 0x104381f8u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x00000000u);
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

[[maybe_unused]] void initHkType_0428d200() {
    registerHkClass(0x105d19e0u, 0x10438474u, 0x00000000u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043849cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1a18u, 0x00000000u);
    writeGuestU32(0x105d1a24u, 0x00000018u);
    writeGuestU32(0x105d1a14u, 0x10438488u);
    writeGuestU32(0x105d1a10u, 0x10438474u);
    writeGuestU32(0x105d1a1cu, 0x0428d1fcu);
    writeGuestU32(0x105d1a20u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428d584() {
    registerHkClass(0x105d1a28u, 0x104384c0u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104384f4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1a60u, 0x00000000u);
    writeGuestU32(0x105d1a6cu, 0x00000030u);
    writeGuestU32(0x105d1a5cu, 0x104384d8u);
    writeGuestU32(0x105d1a58u, 0x104384c0u);
    writeGuestU32(0x105d1a64u, 0x0428d580u);
    writeGuestU32(0x105d1a68u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428da88() {
    registerHkClass(0x105d1a70u, 0x10438674u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10438804u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x0428d74cu);
    writeGuestU32(0x105d0014u, 0x00000008u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x10438698u);
    writeGuestU32(0x105d000cu, 0x0428d780u);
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
    writeGuestU32(0x105d0004u, 0x10438714u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x0428d830u);
    writeGuestU32(0x105d000cu, 0x0428d880u);
    writeGuestU32(0x105d0014u, 0x00000024u);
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
    writeGuestU32(0x105d0014u, 0x0000000cu);
    writeGuestU32(0x105d0008u, 0x0428d8d8u);
    writeGuestU32(0x105d000cu, 0x0428d90cu);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x10438798u);
}

[[maybe_unused]] void initHkType_0428e01c() {
    registerHkClass(0x105d1bd8u, 0x10438a14u, 0x00000000u, 0x000000b0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10438ad4u, 0x0000000au, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000003u);
    writeGuestU32(0x105d1c10u, 0x00000000u);
    writeGuestU32(0x105d1c1cu, 0x000000b0u);
    writeGuestU32(0x105d1c0cu, 0x10438a24u);
    writeGuestU32(0x105d1c08u, 0x10438a14u);
    writeGuestU32(0x105d1c14u, 0x0428e018u);
    writeGuestU32(0x105d1c18u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428e0dc() {
    registerHkClass(0x105d1c20u, 0x10438bc4u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x10438c14u, 0x00000002u, 0x10438ce0u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1c58u, 0x00000000u);
    writeGuestU32(0x105d1c64u, 0x0000000cu);
    writeGuestU32(0x105d1c54u, 0x10438bd8u);
    writeGuestU32(0x105d1c50u, 0x10438bc4u);
    writeGuestU32(0x105d1c5cu, 0x0428e0d8u);
    writeGuestU32(0x105d1c60u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428e488() {
    registerHkClass(0x105d1c6cu, 0x10438de0u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10438e34u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x0428e480u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000008u);
    writeGuestU32(0x105d0004u, 0x10438df0u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    registerHkClass(0x105d1cb4u, 0x10438e04u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10438e4cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x10438e18u);
    writeGuestU32(0x105d0014u, 0x00000004u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x0428e484u);
}

[[maybe_unused]] void initHkType_0428e5cc() {
    registerHkClass(0x105d1cfcu, 0x10438e64u, 0x105d1d44u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105d0014u, 0x00000020u);
    writeGuestU32(0x105d0008u, 0x0428e5c4u);
    writeGuestU32(0x105d000cu, 0x0428e5c8u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x10438e74u);
}

[[maybe_unused]] void initHkType_0428e68c() {
    registerHkClass(0x105d1d44u, 0x10438e84u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10438ea4u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d1d7cu, 0x0428e684u);
    writeGuestU32(0x105d1d78u, 0x10438e94u);
    writeGuestU32(0x105d1d88u, 0x00000020u);
    writeGuestU32(0x105d1d74u, 0x10438e84u);
    writeGuestU32(0x105d1d84u, 0x00000000u);
    writeGuestU32(0x105d1d80u, 0x0428e688u);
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
    writeGuestU32(0x105d0014u, 0x0000000cu);
    writeGuestU32(0x105d0004u, 0x10438f40u);
    writeGuestU32(0x105d0008u, 0x0428e7f0u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x0428e824u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000010u);
    writeGuestU32(0x105d0008u, 0x0428e980u);
    writeGuestU32(0x105d0004u, 0x10439078u);
    writeGuestU32(0x105d000cu, 0x0428e9d4u);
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
    writeGuestU32(0x105d0004u, 0x10439390u);
    writeGuestU32(0x105d0014u, 0x00000010u);
    writeGuestU32(0x105d000cu, 0x0428f12cu);
    writeGuestU32(0x105d0008u, 0x0428f128u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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

[[maybe_unused]] void initHkType_0428f400() {
    registerHkClass(0x105d20a4u, 0x1043945cu, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10439478u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d20dcu, 0x00000000u);
    writeGuestU32(0x105d20e8u, 0x00000010u);
    writeGuestU32(0x105d20d8u, 0x10439468u);
    writeGuestU32(0x105d20d4u, 0x1043945cu);
    writeGuestU32(0x105d20e0u, 0x0428f3fcu);
    writeGuestU32(0x105d20e4u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428f880() {
    registerHkClass(0x105d2134u, 0x1043952cu, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104395a0u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d216cu, 0x00000000u);
    writeGuestU32(0x105d2178u, 0x00000050u);
    writeGuestU32(0x105d2168u, 0x10439540u);
    writeGuestU32(0x105d2164u, 0x1043952cu);
    writeGuestU32(0x105d2170u, 0x0428f87cu);
    writeGuestU32(0x105d2174u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428fb80() {
    registerHkClass(0x105d218cu, 0x104396acu, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104396e0u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000001u, 0x00000000u);
    writeGuestU32(0x105d21c4u, 0x00000000u);
    writeGuestU32(0x105d21d0u, 0x00000020u);
    writeGuestU32(0x105d21c0u, 0x104396c0u);
    writeGuestU32(0x105d21bcu, 0x104396acu);
    writeGuestU32(0x105d21c8u, 0x0428fb7cu);
    writeGuestU32(0x105d21ccu, 0x00000000u);
}

[[maybe_unused]] void initHkType_0428fe84() {
    registerHkClass(0x105d21e4u, 0x104397c0u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104397e0u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2224u, 0x00000000u);
    writeGuestU32(0x105d2220u, 0x0428fe80u);
    writeGuestU32(0x105d2214u, 0x104397c0u);
    writeGuestU32(0x105d2218u, 0x104397ccu);
    writeGuestU32(0x105d2228u, 0x00000001u);
    writeGuestU32(0x105d221cu, 0x00000000u);
}

[[maybe_unused]] void initHkType_042902f0() {
    registerHkClass(0x105d224cu, 0x10439918u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10439960u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d0008u, 0x04290270u);
    writeGuestU32(0x105d0014u, 0x00000010u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x10439920u);
    writeGuestU32(0x105d000cu, 0x042902a4u);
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

[[maybe_unused]] void initHkType_04290aa0() {
    registerHkClass(0x105d231cu, 0x104399d4u, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x10439c54u, 0x00000004u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04290e94() {
    registerHkClass(0x105d23dcu, 0x10439de8u, 0x105bacb4u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x10439e80u, 0x00000001u, 0x10439f08u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1043afd8u);
    writeGuestU32(0x105d2414u, 0x04290e4cu);
    writeGuestU32(0x105d2410u, 0x10439e0cu);
    writeGuestU32(0x105d2420u, 0x00000040u);
    writeGuestU32(0x105d240cu, 0x10439de8u);
    writeGuestU32(0x105d241cu, res0);
    writeGuestU32(0x105d2418u, 0x04290e80u);
}

[[maybe_unused]] void initHkType_04291260() {
    registerHkClass(0x105d24b4u, 0x1043a1a0u, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043a1fcu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d24ecu, 0x04291228u);
    writeGuestU32(0x105d24e8u, 0x1043a1c4u);
    writeGuestU32(0x105d24f8u, 0x00000040u);
    writeGuestU32(0x105d24e4u, 0x1043a1a0u);
    writeGuestU32(0x105d24f4u, 0x00000000u);
    writeGuestU32(0x105d24f0u, 0x0429125cu);
}

[[maybe_unused]] void initHkType_042915e4() {
    registerHkClass(0x105d2544u, 0x1043a2b8u, 0x105bacb4u, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043a5dcu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x1043a44cu);
    writeGuestU32(0x105d0010u, res0);
    writeGuestU32(0x105d000cu, 0x042914f8u);
    writeGuestU32(0x105d0008u, 0x0429142cu);
    writeGuestU32(0x105d0014u, 0x00000024u);
    writeGuestU32(0x105d0004u, 0x1043a2d4u);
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
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1043a7c0u);
    writeGuestU32(0x105d000cu, 0x04291aa8u);
    writeGuestU32(0x105d0014u, 0x00000001u);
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

[[maybe_unused]] void initHkType_042a8fd0() {
    registerHkClass(0x105d2ba4u, 0x1043b29cu, 0x00000000u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043b2ecu, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d2bdcu, 0x042a8e80u);
    writeGuestU32(0x105d2bd8u, 0x1043b2a4u);
    writeGuestU32(0x105d2be8u, 0x00000070u);
    writeGuestU32(0x105d2bd4u, 0x1043b29cu);
    writeGuestU32(0x105d2be4u, 0x00000000u);
    writeGuestU32(0x105d2be0u, 0x042a8f0cu);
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
    writeGuestU32(0x105d000cu, 0x042a909cu);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x042a9098u);
    writeGuestU32(0x105d0014u, 0x00000020u);
    writeGuestU32(0x105d0004u, 0x1043b3e0u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1043b4e0u);
    writeGuestU32(0x105d000cu, 0x042a9158u);
    writeGuestU32(0x105d0014u, 0x00000030u);
    writeGuestU32(0x105d0008u, 0x042a9104u);
    registerHkClass(0x105d2d9cu, 0x1043b500u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043b6b8u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x042a915cu);
    writeGuestU32(0x105d0014u, 0x00000030u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x042a9160u);
    writeGuestU32(0x105d0004u, 0x1043b524u);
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
    writeGuestU32(0x105d0008u, 0x042a95ccu);
    writeGuestU32(0x105d0004u, 0x1043b724u);
    writeGuestU32(0x105d0014u, 0x00000001u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x042a95d0u);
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
    writeGuestU32(0x105d000cu, 0x042a9834u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1043b7f0u);
    writeGuestU32(0x105d0008u, 0x042a979cu);
    writeGuestU32(0x105d0014u, 0x0000001cu);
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
    writeGuestU32(0x105d000cu, 0x042a9d14u);
    writeGuestU32(0x105d0004u, 0x1043b9b0u);
    writeGuestU32(0x105d0008u, 0x042a9cc0u);
    writeGuestU32(0x105d0014u, 0x0000001cu);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d0008u, 0x042aa394u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x042aa398u);
    writeGuestU32(0x105d0004u, 0x1043bc54u);
    writeGuestU32(0x105d0014u, 0x00000010u);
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
    writeGuestU32(0x105d0004u, 0x1043c19cu);
    writeGuestU32(0x105d0008u, 0x042aa870u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x042aa8c4u);
    writeGuestU32(0x105d0014u, 0x00000010u);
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

[[maybe_unused]] void initHkType_042ab140() {
    registerHkClass(0x105d34a4u, 0x1043c328u, 0x00000000u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x1043c3bcu, 0x00000001u, 0x1043c3dcu, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d34dcu, 0x042ab138u);
    writeGuestU32(0x105d34d8u, 0x1043c338u);
    writeGuestU32(0x105d34e8u, 0x00000060u);
    writeGuestU32(0x105d34d4u, 0x1043c328u);
    writeGuestU32(0x105d34e4u, 0x00000000u);
    writeGuestU32(0x105d34e0u, 0x042ab13cu);
}

[[maybe_unused]] void initHkType_042ab40c() {
    registerHkClass(0x105d34ecu, 0x1043c46cu, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043c4ecu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x042ab204u);
    writeGuestU32(0x105d0014u, 0x00000008u);
    writeGuestU32(0x105d0004u, 0x1043c488u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x00000000u);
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
    writeGuestU32(0x105d0008u, 0x042ab550u);
    writeGuestU32(0x105d0004u, 0x1043c5e0u);
    writeGuestU32(0x105d0014u, 0x00000070u);
    writeGuestU32(0x105d000cu, 0x042ab554u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d000cu, 0x042ab708u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000004u);
    writeGuestU32(0x105d0004u, 0x1043c6dcu);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d0008u, 0x042ab714u);
    writeGuestU32(0x105d0004u, 0x1043c7dcu);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x042ab718u);
    writeGuestU32(0x105d0014u, 0x00000060u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000008u);
    writeGuestU32(0x105d000cu, 0x042ab79cu);
    writeGuestU32(0x105d0004u, 0x1043c8ecu);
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
    writeGuestU32(0x105d0004u, 0x1043c9d8u);
    writeGuestU32(0x105d000cu, 0x042abc74u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000004u);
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

[[maybe_unused]] void initHkType_042d83e4() {
    registerHkClass(0x105d3b20u, 0x1043d558u, 0x00000000u, 0x00000200u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043d5b0u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d3b58u, 0x042d83dcu);
    writeGuestU32(0x105d3b54u, 0x1043d56cu);
    writeGuestU32(0x105d3b64u, 0x00000200u);
    writeGuestU32(0x105d3b50u, 0x1043d558u);
    writeGuestU32(0x105d3b60u, 0x00000000u);
    writeGuestU32(0x105d3b5cu, 0x042d83e0u);
}

[[maybe_unused]] void initHkType_042d8820() {
    registerHkClass(0x105d3bb0u, 0x1043d7acu, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043d7dcu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d3be8u, 0x042d8818u);
    writeGuestU32(0x105d3be4u, 0x1043d7c0u);
    writeGuestU32(0x105d3bf4u, 0x00000004u);
    writeGuestU32(0x105d3be0u, 0x1043d7acu);
    writeGuestU32(0x105d3bf0u, 0x00000000u);
    writeGuestU32(0x105d3becu, 0x042d881cu);
}

[[maybe_unused]] void initHkType_042d89ec() {
    const u32 rd0 = readGuestU32(0x104837c0u);
    writeGuestU32(0x104837ccu, rd0);
    registerHkClass(0x105d3c40u, 0x1043d85cu, 0x105d5fd4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x1043d8a4u, 0x00000001u, 0x104837c4u, 0x00000001u, 0x1043d86cu, 0x00000000u,
                    0x00000000u, 0x00000001u);
}

[[maybe_unused]] void initHkType_042d8ab8() {
    registerHkClass(0x105d3c70u, 0x1043d944u, 0x105d5220u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x1043d9c0u, 0x00000001u, 0x1043d978u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10401af4u);
    writeGuestU32(0x105d3ca8u, 0x042d8a70u);
    writeGuestU32(0x105d3ca4u, 0x1043d954u);
    writeGuestU32(0x105d3cb4u, 0x00000040u);
    writeGuestU32(0x105d3ca0u, 0x1043d944u);
    writeGuestU32(0x105d3cb0u, res0);
    writeGuestU32(0x105d3cacu, 0x042d8aa4u);
}

[[maybe_unused]] void initHkType_042d8b84() {
    registerHkClass(0x105d3cb8u, 0x1043da04u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043da40u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d3cf0u, 0x00000000u);
    writeGuestU32(0x105d3cfcu, 0x00000010u);
    writeGuestU32(0x105d3cecu, 0x1043da10u);
    writeGuestU32(0x105d3ce8u, 0x1043da04u);
    writeGuestU32(0x105d3cf4u, 0x042d8b80u);
    writeGuestU32(0x105d3cf8u, 0x00000000u);
}

[[maybe_unused]] void initHkType_042d8cf8() {
    registerHkClass(0x105d3d00u, 0x1043db10u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_042d8e3c() {
    registerHkClass(0x105d3d30u, 0x1043db30u, 0x00000000u, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043ddd8u, 0x0000000au, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d3d70u, 0x00000000u);
    writeGuestU32(0x105d3d68u, 0x042d8d58u);
    writeGuestU32(0x105d3d74u, 0x0000002cu);
    writeGuestU32(0x105d3d64u, 0x1043db50u);
    writeGuestU32(0x105d3d60u, 0x1043db30u);
    writeGuestU32(0x105d3d6cu, 0x042d8d8cu);
    registerHkClass(0x105d3d78u, 0x1043db74u, 0x105d3cb8u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x1043dc1cu, 0x00000001u, 0x1043dd48u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d3db0u, 0x042d8d90u);
    writeGuestU32(0x105d3dacu, 0x1043db84u);
    writeGuestU32(0x105d3dbcu, 0x00000050u);
    writeGuestU32(0x105d3da8u, 0x1043db74u);
    writeGuestU32(0x105d3db8u, 0x00000000u);
    writeGuestU32(0x105d3db4u, 0x042d8e38u);
}

[[maybe_unused]] void initHkType_042d91e4() {
    const u32 rd0 = readGuestU32(0x104837dcu);
    writeGuestU32(0x10483800u, rd0);
    registerHkClass(0x105d3e08u, 0x1043df24u, 0x105bacb4u, 0x00000030u, 0x00000000u, 0x00000004u,
                    0x1043df98u, 0x00000001u, 0x104837e0u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_042db988() {
    registerHkClass(0x105d5040u, 0x1043e2ecu, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043e690u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000004u);
    writeGuestU32(0x105d0008u, 0x042db65cu);
    writeGuestU32(0x105d000cu, 0x042db730u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1043e308u);
    writeGuestU32(0x105d0014u, 0x00000050u);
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
    const u32 rd1 = readGuestU32(0x1048412cu);
    writeGuestU32(0x104838c4u, rd0);
    writeGuestU32(0x104838acu, rd1);
    writeGuestU32(0x105d000cu, 0x042db8c8u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000020u);
    writeGuestU32(0x105d0008u, 0x042db874u);
    writeGuestU32(0x105d0004u, 0x1043e398u);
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

[[maybe_unused]] void initHkType_042dbc34() {
    registerHkClass(0x105d5160u, 0x1043e89cu, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x1043e8e0u, 0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_042dbce4() {
    registerHkClass(0x105d5190u, 0x1043e948u, 0x105d5220u, 0x00000050u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x1043e9ecu, 0x00000005u, 0x1043e980u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104029c4u);
    writeGuestU32(0x105d51c8u, 0x042dbc9cu);
    writeGuestU32(0x105d51c4u, 0x1043e95cu);
    writeGuestU32(0x105d51d4u, 0x00000050u);
    writeGuestU32(0x105d51c0u, 0x1043e948u);
    writeGuestU32(0x105d51d0u, res0);
    writeGuestU32(0x105d51ccu, 0x042dbcd0u);
}

[[maybe_unused]] void initHkType_042dbebc() {
    registerHkClass(0x105d5220u, 0x1043eb08u, 0x105d60acu, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x1043eb9cu, 0x00000001u, 0x1043eb3cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    registerHkClass(0x105d5250u, 0x1043eb18u, 0x105d5220u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043eb54u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_042dbfd4() {
    registerHkClass(0x105d5280u, 0x1043ec5cu, 0x105d5250u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043ec90u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x10402ef0u);
    writeGuestU32(0x105d52b8u, 0x042dbf8cu);
    writeGuestU32(0x105d52b4u, 0x1043ec74u);
    writeGuestU32(0x105d52c4u, 0x00000060u);
    writeGuestU32(0x105d52b0u, 0x1043ec5cu);
    writeGuestU32(0x105d52c0u, res0);
    writeGuestU32(0x105d52bcu, 0x042dbfc0u);
}

[[maybe_unused]] void initHkType_042dc380() {
    registerHkClass(0x105d5358u, 0x1043edc4u, 0x105d5220u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1043ee78u, 0x00000007u, 0x1043ee14u, 0x00000000u,
                    0x00000000u, 0x00000006u);
    const u32 res0 = finishHkTypeInfo(0x10403380u);
    writeGuestU32(0x105d5390u, 0x042dc338u);
    writeGuestU32(0x105d538cu, 0x1043eddcu);
    writeGuestU32(0x105d539cu, 0x00000070u);
    writeGuestU32(0x105d5388u, 0x1043edc4u);
    writeGuestU32(0x105d5398u, res0);
    writeGuestU32(0x105d5394u, 0x042dc36cu);
}

[[maybe_unused]] void initHkType_042dc498() {
    registerHkClass(0x105d53a0u, 0x1043ef20u, 0x105d5220u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x1043ef80u, 0x00000001u, 0x1043f0d0u, 0x00000006u, 0x1043ef94u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10403734u);
    writeGuestU32(0x105d53d8u, 0x042dc450u);
    writeGuestU32(0x105d53d4u, 0x1043ef34u);
    writeGuestU32(0x105d53e4u, 0x00000060u);
    writeGuestU32(0x105d53d0u, 0x1043ef20u);
    writeGuestU32(0x105d53e0u, res0);
    writeGuestU32(0x105d53dcu, 0x042dc484u);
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
    writeGuestU32(0x105d0004u, 0x1043f478u);
    writeGuestU32(0x105d000cu, 0x042dfe98u);
    writeGuestU32(0x105d0014u, 0x00000070u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x042dfe80u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1043fb88u);
    writeGuestU32(0x105d0014u, 0x0000000cu);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x042e01f0u);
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
    writeGuestU32(0x105d0008u, 0x042e023cu);
    writeGuestU32(0x105d0010u, res1);
    writeGuestU32(0x105d000cu, 0x042e0270u);
    writeGuestU32(0x105d0004u, 0x1043fc44u);
    writeGuestU32(0x105d0014u, 0x0000002cu);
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

[[maybe_unused]] void initHkType_042e6bb8() {
    registerHkClass(0x105d5790u, 0x104404c0u, 0x00000000u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104406f8u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd0 = readGuestU32(0x10483c80u);
    writeGuestU32(0x105d57c4u, 0x104404ecu);
    writeGuestU32(0x105d57c0u, 0x104404c0u);
    writeGuestU32(0x10483d4cu, rd0);
    writeGuestU32(0x105d57ccu, 0x042e6af8u);
    writeGuestU32(0x105d57d4u, 0x00000014u);
    writeGuestU32(0x105d57d0u, 0x00000000u);
    writeGuestU32(0x105d57c8u, 0x042e6aa4u);
    registerHkClass(0x105d57d8u, 0x1044051cu, 0x105d5718u, 0x00000080u, 0x00000000u, 0x00000000u,
                    0x10440604u, 0x00000001u, 0x10483c84u, 0x0000000du, 0x1044058cu, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x10404d70u);
    writeGuestU32(0x105d5810u, 0x042e6b70u);
    writeGuestU32(0x105d580cu, 0x10440538u);
    writeGuestU32(0x105d581cu, 0x00000080u);
    writeGuestU32(0x105d5808u, 0x1044051cu);
    writeGuestU32(0x105d5818u, res1);
    writeGuestU32(0x105d5814u, 0x042e6ba4u);
}

[[maybe_unused]] void initHkType_042e7280() {
    registerHkClass(0x105d58f8u, 0x104409b8u, 0x105d3d78u, 0x0000005cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104409e4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d5930u, 0x042e70c4u);
    writeGuestU32(0x105d592cu, 0x104409ccu);
    writeGuestU32(0x105d593cu, 0x0000005cu);
    writeGuestU32(0x105d5928u, 0x104409b8u);
    writeGuestU32(0x105d5938u, 0x00000000u);
    writeGuestU32(0x105d5934u, 0x042e7200u);
}

[[maybe_unused]] void initHkType_042e7390() {
    registerHkClass(0x105d5940u, 0x10440a10u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10440b68u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d000cu, 0x042e7344u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000010u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x10440a28u);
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

[[maybe_unused]] void initHkType_042e74f8() {
    registerHkClass(0x105d59d0u, 0x10440c70u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10440c94u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d5a08u, 0x00000000u);
    writeGuestU32(0x105d5a14u, 0x00000004u);
    writeGuestU32(0x105d5a04u, 0x10440c80u);
    writeGuestU32(0x105d5a00u, 0x10440c70u);
    writeGuestU32(0x105d5a0cu, 0x042e74f4u);
    writeGuestU32(0x105d5a10u, 0x00000000u);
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
    writeGuestU32(0x105d0004u, 0x10440d1cu);
    writeGuestU32(0x105d0014u, 0x00000060u);
    writeGuestU32(0x105d000cu, 0x042e76e8u);
    writeGuestU32(0x105d0010u, res3);
    writeGuestU32(0x105d0008u, 0x042e76b4u);
}

[[maybe_unused]] void initHkType_042e7930() {
    registerHkClass(0x105d5af0u, 0x10441030u, 0x105bacb4u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10441158u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104410d0u);
    writeGuestU32(0x105d5b28u, 0x042e7894u);
    writeGuestU32(0x105d5b30u, res0);
    writeGuestU32(0x105d5b2cu, 0x042e78c8u);
    writeGuestU32(0x105d5b20u, 0x10441030u);
    writeGuestU32(0x105d5b24u, 0x10441054u);
    writeGuestU32(0x105d5b34u, 0x00000050u);
    registerHkClass(0x105d5b38u, 0x1044107cu, 0x105d5aa8u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104410b8u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10441fa4u);
    writeGuestU32(0x105d5b70u, 0x042e78dcu);
    writeGuestU32(0x105d5b6cu, 0x10441090u);
    writeGuestU32(0x105d5b7cu, 0x00000070u);
    writeGuestU32(0x105d5b68u, 0x1044107cu);
    writeGuestU32(0x105d5b78u, res1);
    writeGuestU32(0x105d5b74u, 0x042e7910u);
}

[[maybe_unused]] void initHkType_042e7c84() {
    registerHkClass(0x105d5b80u, 0x10441218u, 0x105d3c40u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104412d0u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    registerHkClass(0x105d5bb0u, 0x10441230u, 0x105d5b80u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10441268u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10444090u);
    writeGuestU32(0x105d5bf0u, res0);
    writeGuestU32(0x105d5be8u, 0x042e7b80u);
    writeGuestU32(0x105d5be4u, 0x10441244u);
    writeGuestU32(0x105d5bf4u, 0x00000040u);
    writeGuestU32(0x105d5becu, 0x042e7c70u);
    writeGuestU32(0x105d5be0u, 0x10441230u);
}

[[maybe_unused]] void initHkType_042e7df4() {
    registerHkClass(0x105d5bf8u, 0x10441330u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104413c8u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d5c2cu, 0x10441344u);
    writeGuestU32(0x105d5c3cu, 0x00000020u);
    writeGuestU32(0x105d5c30u, 0x00000000u);
    writeGuestU32(0x105d5c34u, 0x042e7da8u);
    writeGuestU32(0x105d5c28u, 0x10441330u);
    writeGuestU32(0x105d5c38u, 0x00000000u);
    registerHkClass(0x105d5c40u, 0x1044135cu, 0x105d5fd4u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10441398u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1044410cu);
    writeGuestU32(0x105d5c84u, 0x00000020u);
    writeGuestU32(0x105d5c74u, 0x10441370u);
    writeGuestU32(0x105d5c80u, res0);
    writeGuestU32(0x105d5c7cu, 0x042e7de0u);
    writeGuestU32(0x105d5c78u, 0x042e7dacu);
    writeGuestU32(0x105d5c70u, 0x1044135cu);
}

[[maybe_unused]] void initHkType_042e80ac() {
    registerHkClass(0x105d5cd0u, 0x10441480u, 0x105d59d0u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104414b8u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d5d08u, 0x042e8060u);
    writeGuestU32(0x105d5d04u, 0x10441498u);
    writeGuestU32(0x105d5d14u, 0x00000008u);
    writeGuestU32(0x105d5d00u, 0x10441480u);
    writeGuestU32(0x105d5d10u, 0x00000000u);
    writeGuestU32(0x105d5d0cu, 0x042e8098u);
}

[[maybe_unused]] void initHkType_042e8784() {
    registerHkClass(0x105d5dacu, 0x10441518u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_042e87e4() {
    registerHkClass(0x105d5ddcu, 0x10441530u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_042e89cc() {
    registerHkClass(0x105d5e0cu, 0x10441604u, 0x105bacb4u, 0x0000001cu, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x10441644u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104415c4u);
    writeGuestU32(0x105d5e44u, 0x042e8920u);
    writeGuestU32(0x105d5e40u, 0x10441624u);
    writeGuestU32(0x105d5e50u, 0x0000001cu);
    writeGuestU32(0x105d5e3cu, 0x10441604u);
    writeGuestU32(0x105d5e4cu, res0);
    writeGuestU32(0x105d5e48u, 0x042e89b8u);
}

[[maybe_unused]] void initHkType_042e8c2c() {
    registerHkClass(0x105d5eb4u, 0x104416d4u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_042e8c8c() {
    const u32 rd0 = readGuestU32(0x10483fd4u);
    writeGuestU32(0x10483ff8u, rd0);
    registerHkClass(0x105d5ee4u, 0x104416f0u, 0x105d5fd4u, 0x00000018u, 0x00000000u, 0x00000001u,
                    0x10441764u, 0x00000001u, 0x10483fd8u, 0x00000002u, 0x10441778u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_042e8d40() {
    registerHkClass(0x105d5f14u, 0x10441850u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    registerHkClass(0x105d5f44u, 0x10441864u, 0x105d5f14u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10441898u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10405274u);
    writeGuestU32(0x105d5f7cu, 0x042e8d14u);
    writeGuestU32(0x105d5f78u, 0x1044187cu);
    writeGuestU32(0x105d5f88u, 0x00000008u);
    writeGuestU32(0x105d5f74u, 0x10441864u);
    writeGuestU32(0x105d5f84u, res0);
    writeGuestU32(0x105d5f80u, 0x042e8d2cu);
}

[[maybe_unused]] void initHkType_042e9264() {
    registerHkClass(0x105d5fd4u, 0x10441a1cu, 0x105d5e6cu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10441a34u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x10404e3cu);
    writeGuestU32(0x105d600cu, 0x042e921cu);
    writeGuestU32(0x105d6008u, 0x10441a28u);
    writeGuestU32(0x105d6018u, 0x00000010u);
    writeGuestU32(0x105d6004u, 0x10441a1cu);
    writeGuestU32(0x105d6014u, res0);
    writeGuestU32(0x105d6010u, 0x042e9250u);
}

[[maybe_unused]] void initHkType_042e9374() {
    registerHkClass(0x105d601cu, 0x10441a58u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10441b34u, 0x00000004u, 0x10441accu, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d605cu, 0x00000000u);
    writeGuestU32(0x105d6058u, 0x042e9328u);
    const u32 rd0 = readGuestU32(0x1048412cu);
    writeGuestU32(0x105d6054u, 0x00000000u);
    writeGuestU32(0x105d6060u, 0x00000010u);
    writeGuestU32(0x10484070u, rd0);
    writeGuestU32(0x105d6050u, 0x10441a74u);
    writeGuestU32(0x105d604cu, 0x10441a58u);
    registerHkClass(0x105d6064u, 0x10441a94u, 0x105d5ee4u, 0x00000044u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10484008u, 0x00000005u, 0x10441adcu, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10444674u);
    writeGuestU32(0x105d609cu, 0x042e932cu);
    writeGuestU32(0x105d6098u, 0x10441aa8u);
    writeGuestU32(0x105d60a8u, 0x00000044u);
    writeGuestU32(0x105d6094u, 0x10441a94u);
    writeGuestU32(0x105d60a4u, res1);
    writeGuestU32(0x105d60a0u, 0x042e9360u);
}

[[maybe_unused]] void initHkType_042f2238() {
    const u32 rd0 = readGuestU32(0x1048412cu);
    writeGuestU32(0x104840a0u, rd0);
    registerHkClass(0x105d6294u, 0x1044280cu, 0x105d5220u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10484080u, 0x00000007u, 0x1044284cu, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10406758u);
    writeGuestU32(0x105d62ccu, 0x042f21f0u);
    writeGuestU32(0x105d62c8u, 0x10442820u);
    writeGuestU32(0x105d62d8u, 0x00000060u);
    writeGuestU32(0x105d62c4u, 0x1044280cu);
    writeGuestU32(0x105d62d4u, res1);
    writeGuestU32(0x105d62d0u, 0x042f2224u);
}

[[maybe_unused]] void initHkType_042f2fc8() {
    registerHkClass(0x105d62dcu, 0x1044289cu, 0x105d3bb0u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10442910u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d6314u, 0x042f2fc0u);
    writeGuestU32(0x105d6310u, 0x104428b8u);
    writeGuestU32(0x105d6320u, 0x0000000cu);
    writeGuestU32(0x105d630cu, 0x1044289cu);
    writeGuestU32(0x105d631cu, 0x00000000u);
    writeGuestU32(0x105d6318u, 0x042f2fc4u);
}

[[maybe_unused]] void initHkType_042f334c() {
    registerHkClass(0x105d6324u, 0x10442990u, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x10442a20u, 0x00000003u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d635cu, 0x00000000u);
    writeGuestU32(0x105d6358u, 0x104429a4u);
    writeGuestU32(0x105d6368u, 0x00000001u);
    writeGuestU32(0x105d6354u, 0x10442990u);
    writeGuestU32(0x105d6364u, 0x00000000u);
    writeGuestU32(0x105d6360u, 0x042f3348u);
}

[[maybe_unused]] void initHkType_043028a8() {
    registerHkClass(0x105d64acu, 0x104447a0u, 0x00000000u, 0x000001f0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104449f8u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d64e4u, 0x04302828u);
    writeGuestU32(0x105d64f0u, 0x000001f0u);
    writeGuestU32(0x105d64dcu, 0x104447a0u);
    writeGuestU32(0x105d64ecu, 0x00000000u);
    writeGuestU32(0x105d64e8u, 0x0430285cu);
    writeGuestU32(0x105d64e0u, 0x104447c0u);
    registerHkClass(0x105d64f4u, 0x104447e4u, 0x105d6fa4u, 0x00000290u, 0x00000000u, 0x00000000u,
                    0x1044485cu, 0x00000002u, 0x10444b18u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104077a8u);
    writeGuestU32(0x105d652cu, 0x04302860u);
    writeGuestU32(0x105d6528u, 0x104447fcu);
    writeGuestU32(0x105d6538u, 0x00000290u);
    writeGuestU32(0x105d6524u, 0x104447e4u);
    writeGuestU32(0x105d6534u, res0);
    writeGuestU32(0x105d6530u, 0x04302894u);
}

[[maybe_unused]] void initHkType_04302b64() {
    registerHkClass(0x105d653cu, 0x10444ba8u, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10444c7cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d0008u, 0x04302a0cu);
    writeGuestU32(0x105d0004u, 0x10444bccu);
    writeGuestU32(0x105d0014u, 0x00000050u);
    writeGuestU32(0x105d000cu, 0x04302a7cu);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d000cu, 0x04302ddcu);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x10444cfcu);
    writeGuestU32(0x105d0014u, 0x00000010u);
    writeGuestU32(0x105d0008u, 0x04302d70u);
}

[[maybe_unused]] void initHkType_04303010() {
    const u32 rd0 = readGuestU32(0x10484138u);
    writeGuestU32(0x1048415cu, rd0);
    registerHkClass(0x105d665cu, 0x10444db0u, 0x105d7244u, 0x00000028u, 0x00000000u, 0x00000000u,
                    0x10444e58u, 0x00000001u, 0x1048413cu, 0x00000005u, 0x10444e6cu, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x1044a004u);
    writeGuestU32(0x105d6694u, 0x04302f34u);
    writeGuestU32(0x105d6690u, 0x10444dccu);
    writeGuestU32(0x105d66a0u, 0x00000028u);
    writeGuestU32(0x105d668cu, 0x10444db0u);
    writeGuestU32(0x105d669cu, res1);
    writeGuestU32(0x105d6698u, 0x04302ffcu);
}

[[maybe_unused]] void initHkType_04303274() {
    registerHkClass(0x105d66a4u, 0x10444f88u, 0x00000000u, 0x000000a0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044500cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d66e0u, 0x043031b0u);
    writeGuestU32(0x105d66d8u, 0x10444fa8u);
    writeGuestU32(0x105d66dcu, 0x04303164u);
    writeGuestU32(0x105d66e4u, 0x00000000u);
    writeGuestU32(0x105d66e8u, 0x000000a0u);
    writeGuestU32(0x105d66d4u, 0x10444f88u);
    registerHkClass(0x105d66ecu, 0x10444fccu, 0x105d6fa4u, 0x000000b0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044503cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10406b08u);
    writeGuestU32(0x105d6724u, 0x043031b4u);
    writeGuestU32(0x105d6720u, 0x10444fe8u);
    writeGuestU32(0x105d6730u, 0x000000b0u);
    writeGuestU32(0x105d671cu, 0x10444fccu);
    writeGuestU32(0x105d672cu, res0);
    writeGuestU32(0x105d6728u, 0x04303260u);
}

[[maybe_unused]] void initHkType_04303854() {
    registerHkClass(0x105d6734u, 0x10445070u, 0x105d69bcu, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10445814u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x043033ecu);
    writeGuestU32(0x105d0004u, 0x10445088u);
    writeGuestU32(0x105d0014u, 0x00000010u);
    writeGuestU32(0x105d0008u, 0x043033d4u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0014u, 0x00000020u);
    writeGuestU32(0x105d000cu, 0x0430345cu);
    writeGuestU32(0x105d0004u, 0x1044515cu);
    writeGuestU32(0x105d0008u, 0x04303444u);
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
    writeGuestU32(0x105d0008u, 0x04303588u);
    writeGuestU32(0x105d0004u, 0x104452a4u);
    writeGuestU32(0x105d000cu, 0x043035a0u);
    writeGuestU32(0x105d0014u, 0x00000060u);
    writeGuestU32(0x105d0010u, 0x00000000u);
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
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x104454fcu);
    writeGuestU32(0x105d0008u, 0x043036d0u);
    writeGuestU32(0x105d0014u, 0x00000010u);
    writeGuestU32(0x105d000cu, 0x043036e8u);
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

[[maybe_unused]] void initHkType_04304924() {
    registerHkClass(0x105d6fa4u, 0x104472c0u, 0x105bacb4u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x10447358u, 0x00000001u, 0x104472d8u, 0x00000001u, 0x104472d4u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0430499c() {
    const u32 rd0 = readGuestU32(0x10484358u);
    writeGuestU32(0x10484364u, rd0);
    registerHkClass(0x105d6fd4u, 0x10447754u, 0x105bacb4u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x104477a0u, 0x00000001u, 0x1048435cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04304c24() {
    registerHkClass(0x105d7004u, 0x1044793cu, 0x00000000u, 0x00000150u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10447a0cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d7040u, 0x04304b50u);
    writeGuestU32(0x105d7038u, 0x10447964u);
    writeGuestU32(0x105d703cu, 0x04304af4u);
    writeGuestU32(0x105d7044u, 0x00000000u);
    writeGuestU32(0x105d7048u, 0x00000150u);
    writeGuestU32(0x105d7034u, 0x1044793cu);
    registerHkClass(0x105d704cu, 0x10447990u, 0x105d6fa4u, 0x00000160u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104479e8u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10447908u);
    writeGuestU32(0x105d7084u, 0x04304b54u);
    writeGuestU32(0x105d7080u, 0x104479b4u);
    writeGuestU32(0x105d7090u, 0x00000160u);
    writeGuestU32(0x105d707cu, 0x10447990u);
    writeGuestU32(0x105d708cu, res0);
    writeGuestU32(0x105d7088u, 0x04304c10u);
}

[[maybe_unused]] void initHkType_04304efc() {
    registerHkClass(0x105d7094u, 0x10447a54u, 0x00000000u, 0x000000c0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10447b10u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d70d0u, 0x04304e04u);
    writeGuestU32(0x105d70c8u, 0x10447a70u);
    writeGuestU32(0x105d70ccu, 0x04304d84u);
    writeGuestU32(0x105d70d4u, 0x00000000u);
    writeGuestU32(0x105d70d8u, 0x000000c0u);
    writeGuestU32(0x105d70c4u, 0x10447a54u);
    registerHkClass(0x105d70dcu, 0x10447a90u, 0x105d6fa4u, 0x000000d0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10447accu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10406d50u);
    writeGuestU32(0x105d7114u, 0x04304e08u);
    writeGuestU32(0x105d7110u, 0x10447aa8u);
    writeGuestU32(0x105d7120u, 0x000000d0u);
    writeGuestU32(0x105d710cu, 0x10447a90u);
    writeGuestU32(0x105d711cu, res0);
    writeGuestU32(0x105d7118u, 0x04304ee8u);
}

[[maybe_unused]] void initHkType_043051d4() {
    registerHkClass(0x105d7124u, 0x10447b70u, 0x00000000u, 0x000000c0u, 0x00000000u, 0x00000000u,
                    0x10447c14u, 0x00000001u, 0x10447c60u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d0008u, 0x0430505cu);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x043050dcu);
    writeGuestU32(0x105d0004u, 0x10447b8cu);
    writeGuestU32(0x105d0014u, 0x000000c0u);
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

[[maybe_unused]] void initHkType_04305598() {
    registerHkClass(0x105d71b4u, 0x10447dc4u, 0x00000000u, 0x000000a0u, 0x00000000u, 0x00000000u,
                    0x10447e68u, 0x00000001u, 0x10447ec8u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d71f0u, 0x04305490u);
    writeGuestU32(0x105d71e8u, 0x10447ddcu);
    writeGuestU32(0x105d71f8u, 0x000000a0u);
    writeGuestU32(0x105d71ecu, 0x043053fcu);
    writeGuestU32(0x105d71f4u, 0x00000000u);
    writeGuestU32(0x105d71e4u, 0x10447dc4u);
    registerHkClass(0x105d71fcu, 0x10447df8u, 0x105d6fa4u, 0x000000b0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10447e50u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10447da0u);
    writeGuestU32(0x105d7234u, 0x04305494u);
    writeGuestU32(0x105d7230u, 0x10447e0cu);
    writeGuestU32(0x105d7240u, 0x000000b0u);
    writeGuestU32(0x105d722cu, 0x10447df8u);
    writeGuestU32(0x105d723cu, res0);
    writeGuestU32(0x105d7238u, 0x04305584u);
}

[[maybe_unused]] void initHkType_04305704() {
    registerHkClass(0x105d7244u, 0x10447f10u, 0x105d6fd4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10447f30u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04305824() {
    registerHkClass(0x105d7274u, 0x10447f78u, 0x00000000u, 0x00000110u, 0x00000000u, 0x00000000u,
                    0x1044804cu, 0x00000001u, 0x104480e4u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d0008u, 0x04305774u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x043057a8u);
    writeGuestU32(0x105d0004u, 0x10447f9cu);
    writeGuestU32(0x105d0014u, 0x00000110u);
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

[[maybe_unused]] void initHkType_04305d08() {
    registerHkClass(0x105d7304u, 0x104482a0u, 0x00000000u, 0x00000120u, 0x00000000u, 0x00000000u,
                    0x104483bcu, 0x00000001u, 0x1044845cu, 0x00000009u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d7344u, 0x00000000u);
    writeGuestU32(0x105d733cu, 0x04305c58u);
    writeGuestU32(0x105d7348u, 0x00000120u);
    writeGuestU32(0x105d7334u, 0x104482a0u);
    writeGuestU32(0x105d7338u, 0x104482c8u);
    writeGuestU32(0x105d7340u, 0x04305c8cu);
    registerHkClass(0x105d734cu, 0x104482f4u, 0x105d6fa4u, 0x00000130u, 0x00000000u, 0x00000000u,
                    0x104483a8u, 0x00000001u, 0x10448390u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1044826cu);
    writeGuestU32(0x105d7384u, 0x04305c90u);
    writeGuestU32(0x105d7380u, 0x10448318u);
    writeGuestU32(0x105d7390u, 0x00000130u);
    writeGuestU32(0x105d737cu, 0x104482f4u);
    writeGuestU32(0x105d738cu, res0);
    writeGuestU32(0x105d7388u, 0x04305cf4u);
}

[[maybe_unused]] void initHkType_04306150() {
    const u32 rd0 = readGuestU32(0x10484374u);
    writeGuestU32(0x104843c8u, rd0);
    registerHkClass(0x105d740cu, 0x10448650u, 0x105d6fa4u, 0x000000b0u, 0x00000000u, 0x00000000u,
                    0x104486d8u, 0x00000001u, 0x10484378u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x104078c0u);
    writeGuestU32(0x105d7444u, 0x04306064u);
    writeGuestU32(0x105d7440u, 0x10448670u);
    writeGuestU32(0x105d7450u, 0x000000b0u);
    writeGuestU32(0x105d743cu, 0x10448650u);
    writeGuestU32(0x105d744cu, res1);
    writeGuestU32(0x105d7448u, 0x0430613cu);
}

[[maybe_unused]] void initHkType_04306410() {
    registerHkClass(0x105d7454u, 0x104488e4u, 0x00000000u, 0x000000a0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044897cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d7490u, 0x0430634cu);
    writeGuestU32(0x105d7488u, 0x10448908u);
    writeGuestU32(0x105d748cu, 0x04306300u);
    writeGuestU32(0x105d7494u, 0x00000000u);
    writeGuestU32(0x105d7498u, 0x000000a0u);
    writeGuestU32(0x105d7484u, 0x104488e4u);
    registerHkClass(0x105d749cu, 0x10448930u, 0x105d6fa4u, 0x000000b0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104489acu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104488b4u);
    writeGuestU32(0x105d74d4u, 0x04306350u);
    writeGuestU32(0x105d74d0u, 0x10448950u);
    writeGuestU32(0x105d74e0u, 0x000000b0u);
    writeGuestU32(0x105d74ccu, 0x10448930u);
    writeGuestU32(0x105d74dcu, res0);
    writeGuestU32(0x105d74d8u, 0x043063fcu);
}

[[maybe_unused]] void initHkType_04306828() {
    registerHkClass(0x105d752cu, 0x10448b0cu, 0x00000000u, 0x00000100u, 0x00000000u, 0x00000000u,
                    0x10448bdcu, 0x00000001u, 0x10448c34u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d7568u, 0x043067acu);
    writeGuestU32(0x105d7560u, 0x10448b2cu);
    writeGuestU32(0x105d7570u, 0x00000100u);
    writeGuestU32(0x105d7564u, 0x04306778u);
    writeGuestU32(0x105d756cu, 0x00000000u);
    writeGuestU32(0x105d755cu, 0x10448b0cu);
    registerHkClass(0x105d7574u, 0x10448b50u, 0x105d6fa4u, 0x00000110u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10448bc4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10407154u);
    writeGuestU32(0x105d75acu, 0x043067b0u);
    writeGuestU32(0x105d75a8u, 0x10448b6cu);
    writeGuestU32(0x105d75b8u, 0x00000110u);
    writeGuestU32(0x105d75a4u, 0x10448b50u);
    writeGuestU32(0x105d75b4u, res0);
    writeGuestU32(0x105d75b0u, 0x04306814u);
}

[[maybe_unused]] void initHkType_04306aa4() {
    registerHkClass(0x105d75bcu, 0x10448cdcu, 0x00000000u, 0x00000070u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10448d60u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d75f8u, 0x043069e0u);
    writeGuestU32(0x105d75f0u, 0x10448cfcu);
    writeGuestU32(0x105d75f4u, 0x04306994u);
    writeGuestU32(0x105d75fcu, 0x00000000u);
    writeGuestU32(0x105d7600u, 0x00000070u);
    writeGuestU32(0x105d75ecu, 0x10448cdcu);
    registerHkClass(0x105d7604u, 0x10448d1cu, 0x105d6fa4u, 0x00000080u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10448d90u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1040727cu);
    writeGuestU32(0x105d763cu, 0x043069e4u);
    writeGuestU32(0x105d7638u, 0x10448d34u);
    writeGuestU32(0x105d7648u, 0x00000080u);
    writeGuestU32(0x105d7634u, 0x10448d1cu);
    writeGuestU32(0x105d7644u, res0);
    writeGuestU32(0x105d7640u, 0x04306a90u);
}

[[maybe_unused]] void initHkType_04306d14() {
    registerHkClass(0x105d764cu, 0x10448db8u, 0x00000000u, 0x000000a0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10448e64u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d7684u, 0x04306c04u);
    writeGuestU32(0x105d7690u, 0x000000a0u);
    writeGuestU32(0x105d767cu, 0x10448db8u);
    writeGuestU32(0x105d768cu, 0x00000000u);
    writeGuestU32(0x105d7688u, 0x04306c50u);
    writeGuestU32(0x105d7680u, 0x10448ddcu);
    registerHkClass(0x105d7694u, 0x10448e04u, 0x105d6fa4u, 0x000000b0u, 0x00000000u, 0x00000000u,
                    0x10448eacu, 0x00000001u, 0x10448e94u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104073b0u);
    writeGuestU32(0x105d76ccu, 0x04306c54u);
    writeGuestU32(0x105d76c8u, 0x10448e24u);
    writeGuestU32(0x105d76d8u, 0x000000b0u);
    writeGuestU32(0x105d76c4u, 0x10448e04u);
    writeGuestU32(0x105d76d4u, res0);
    writeGuestU32(0x105d76d0u, 0x04306d00u);
}

[[maybe_unused]] void initHkType_04306f58() {
    registerHkClass(0x105d76dcu, 0x10448f00u, 0x00000000u, 0x00000170u, 0x00000000u, 0x00000000u,
                    0x10448ff0u, 0x00000001u, 0x104490e0u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x04306ea8u);
    writeGuestU32(0x105d0008u, 0x04306e74u);
    writeGuestU32(0x105d0004u, 0x10448f20u);
    writeGuestU32(0x105d0014u, 0x00000170u);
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

[[maybe_unused]] void initHkType_04307378() {
    registerHkClass(0x105d776cu, 0x104492a8u, 0x00000000u, 0x000000d0u, 0x00000000u, 0x00000000u,
                    0x10449354u, 0x00000001u, 0x104493c4u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d77a8u, 0x04307230u);
    writeGuestU32(0x105d77a0u, 0x104492c4u);
    writeGuestU32(0x105d77b0u, 0x000000d0u);
    writeGuestU32(0x105d77a4u, 0x0430719cu);
    writeGuestU32(0x105d77acu, 0x00000000u);
    writeGuestU32(0x105d779cu, 0x104492a8u);
    registerHkClass(0x105d77b4u, 0x104492e4u, 0x105d6fa4u, 0x000000e0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044933cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10449280u);
    writeGuestU32(0x105d77ecu, 0x04307234u);
    writeGuestU32(0x105d77e8u, 0x104492fcu);
    writeGuestU32(0x105d77f8u, 0x000000e0u);
    writeGuestU32(0x105d77e4u, 0x104492e4u);
    writeGuestU32(0x105d77f4u, res0);
    writeGuestU32(0x105d77f0u, 0x04307364u);
}

[[maybe_unused]] void initHkType_0430773c() {
    registerHkClass(0x105d77fcu, 0x10449530u, 0x00000000u, 0x00000080u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104495c0u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d7838u, 0x04307644u);
    writeGuestU32(0x105d7830u, 0x10449554u);
    writeGuestU32(0x105d7834u, 0x043075c0u);
    writeGuestU32(0x105d783cu, 0x00000000u);
    writeGuestU32(0x105d7840u, 0x00000080u);
    writeGuestU32(0x105d782cu, 0x10449530u);
    registerHkClass(0x105d7844u, 0x10449578u, 0x105d6fa4u, 0x00000090u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104495f0u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10449504u);
    writeGuestU32(0x105d787cu, 0x04307648u);
    writeGuestU32(0x105d7878u, 0x10449594u);
    writeGuestU32(0x105d7888u, 0x00000090u);
    writeGuestU32(0x105d7874u, 0x10449578u);
    writeGuestU32(0x105d7884u, res0);
    writeGuestU32(0x105d7880u, 0x04307728u);
}

[[maybe_unused]] void initHkType_04307cb0() {
    registerHkClass(0x105d78d4u, 0x10449810u, 0x00000000u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104498e0u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d0008u, 0x04307b80u);
    writeGuestU32(0x105d0004u, 0x10449834u);
    writeGuestU32(0x105d0014u, 0x00000060u);
    writeGuestU32(0x105d000cu, 0x04307bdcu);
    writeGuestU32(0x105d0010u, 0x00000000u);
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

[[maybe_unused]] void initHkType_043082a8() {
    registerHkClass(0x105d79acu, 0x10449b4cu, 0x00000000u, 0x00000150u, 0x00000000u, 0x00000000u,
                    0x10449c10u, 0x00000001u, 0x10449cb8u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d79e8u, 0x04308194u);
    writeGuestU32(0x105d79e0u, 0x10449b68u);
    writeGuestU32(0x105d79f0u, 0x00000150u);
    writeGuestU32(0x105d79e4u, 0x043080f8u);
    writeGuestU32(0x105d79ecu, 0x00000000u);
    writeGuestU32(0x105d79dcu, 0x10449b4cu);
    registerHkClass(0x105d79f4u, 0x10449b88u, 0x105d6fa4u, 0x00000180u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10449d60u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10449b24u);
    writeGuestU32(0x105d7a2cu, 0x04308198u);
    writeGuestU32(0x105d7a28u, 0x10449ba0u);
    writeGuestU32(0x105d7a38u, 0x00000180u);
    writeGuestU32(0x105d7a24u, 0x10449b88u);
    writeGuestU32(0x105d7a34u, res0);
    writeGuestU32(0x105d7a30u, 0x04308294u);
}

[[maybe_unused]] void initHkType_043085f0() {
    registerHkClass(0x105d7a3cu, 0x10449dacu, 0x00000000u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d7a74u, 0x00000000u);
    writeGuestU32(0x105d7a7cu, 0x00000000u);
    writeGuestU32(0x105d7a80u, 0x00000001u);
    writeGuestU32(0x105d7a6cu, 0x10449dacu);
    writeGuestU32(0x105d7a70u, 0x10449dd4u);
    writeGuestU32(0x105d7a78u, 0x04308414u);
    registerHkClass(0x105d7a84u, 0x10449e00u, 0x00000000u, 0x000000c0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10449e94u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d7ac4u, 0x00000000u);
    writeGuestU32(0x105d7ab4u, 0x10449e00u);
    writeGuestU32(0x105d7ac8u, 0x000000c0u);
    writeGuestU32(0x105d7ab8u, 0x10449e24u);
    writeGuestU32(0x105d7abcu, 0x04308418u);
    writeGuestU32(0x105d7ac0u, 0x043084c8u);
    registerHkClass(0x105d7accu, 0x10449e4cu, 0x105d6fa4u, 0x000000d0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10449ec4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1044a510u);
    writeGuestU32(0x105d7b04u, 0x043084ccu);
    writeGuestU32(0x105d7b00u, 0x10449e6cu);
    writeGuestU32(0x105d7b10u, 0x000000d0u);
    writeGuestU32(0x105d7afcu, 0x10449e4cu);
    writeGuestU32(0x105d7b0cu, res0);
    writeGuestU32(0x105d7b08u, 0x043085dcu);
}

[[maybe_unused]] void initHkType_043087d0() {
    registerHkClass(0x105d7b14u, 0x10449ef4u, 0x105d6fa4u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10449f10u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0430f4dc() {
    registerHkClass(0x105d7b44u, 0x1044a574u, 0x00000000u, 0x00000064u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044a89cu, 0x0000000au, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0004u, 0x1044a5a4u);
    writeGuestU32(0x105d0014u, 0x00000064u);
    writeGuestU32(0x105d0008u, 0x00000000u);
    writeGuestU32(0x105d000cu, 0x0430f458u);
    registerHkClass(0x105d7b8cu, 0x1044a5d4u, 0x105bacb4u, 0x000000d8u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044a98cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x1044a6e8u);
    writeGuestU32(0x105d0010u, res0);
    writeGuestU32(0x105d000cu, 0x0430f4b8u);
    writeGuestU32(0x105d0008u, 0x0430f45cu);
    writeGuestU32(0x105d0014u, 0x000000d8u);
    writeGuestU32(0x105d0004u, 0x1044a5f4u);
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
    writeGuestU32(0x105d0004u, 0x1044a67cu);
    writeGuestU32(0x105d0010u, 0x00000000u);
    writeGuestU32(0x105d0008u, 0x0430f4d4u);
    writeGuestU32(0x105d0014u, 0x00000048u);
    writeGuestU32(0x105d000cu, 0x0430f4d8u);
}

[[maybe_unused]] void initHkType_0430fa6c() {
    registerHkClass(0x105d7cacu, 0x1044ab40u, 0x105bacb4u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044aba8u, 0x00000004u, 0x1044ab6cu, 0x1044ab4cu,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0430faf8() {
    registerHkClass(0x105d7ce0u, 0x1044ac08u, 0x105d7cacu, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044ac18u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0430fbb4() {
    registerHkClass(0x105d7d10u, 0x1044ac3cu, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044ae48u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105d7d48u, 0x00000000u);
    writeGuestU32(0x105d7d44u, 0x1044ac64u);
    writeGuestU32(0x105d7d54u, 0x00000030u);
    writeGuestU32(0x105d7d40u, 0x1044ac3cu);
    writeGuestU32(0x105d7d50u, 0x00000000u);
    writeGuestU32(0x105d7d4cu, 0x0430fb68u);
    registerHkClass(0x105d7d58u, 0x1044ac8cu, 0x105d805cu, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044ad70u, 0x00000009u, 0x1044ace4u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x1044ea40u);
    writeGuestU32(0x105d7d90u, 0x0430fb6cu);
    writeGuestU32(0x105d7d8cu, 0x1044aca4u);
    writeGuestU32(0x105d7d9cu, 0x00000060u);
    writeGuestU32(0x105d7d88u, 0x1044ac8cu);
    writeGuestU32(0x105d7d98u, res0);
    writeGuestU32(0x105d7d94u, 0x0430fba0u);
}

[[maybe_unused]] void initHkType_0430fd1c() {
    registerHkClass(0x105d7da0u, 0x1044ae90u, 0x105d7cacu, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044aed4u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0430fff8() {
    registerHkClass(0x105d7e1cu, 0x1044af6cu, 0x105bacb4u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044afccu, 0x00000001u, 0x1044afc4u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1044b00cu);
    writeGuestU32(0x105d7e54u, 0x0430ff88u);
    writeGuestU32(0x105d7e50u, 0x1044af88u);
    writeGuestU32(0x105d7e5cu, res0);
    writeGuestU32(0x105d7e58u, 0x0430ffe4u);
    writeGuestU32(0x105d7e4cu, 0x1044af6cu);
    writeGuestU32(0x105d7e60u, 0x0000000cu);
    registerHkClass(0x105d7e64u, 0x1044afa8u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044b0a0u, 0x00000004u, 0x1044b01cu, 0x00000000u,
                    0x00000000u, 0x00000001u);
}

[[maybe_unused]] void initHkType_043101b0() {
    registerHkClass(0x105d7e94u, 0x1044b100u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044b140u, 0x00000003u, 0x00000000u, 0x00000000u,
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
    writeGuestU32(0x105d0008u, 0x04310224u);
    writeGuestU32(0x105d0010u, res0);
    writeGuestU32(0x105d0014u, 0x00000020u);
    writeGuestU32(0x105d0004u, 0x1044b21cu);
    writeGuestU32(0x105d000cu, 0x04310258u);
    registerHkClass(0x105d7f54u, 0x1044b248u, 0x105d7e94u, 0x00000024u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044b27cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04311200() {
    registerHkClass(0x105d811cu, 0x1044b69cu, 0x105d83ecu, 0x00000044u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1040b908u);
    writeGuestU32(0x105d8154u, 0x04310fdcu);
    writeGuestU32(0x105d8150u, 0x1044b6bcu);
    writeGuestU32(0x105d8160u, 0x00000044u);
    writeGuestU32(0x105d814cu, 0x1044b69cu);
    writeGuestU32(0x105d815cu, res0);
    writeGuestU32(0x105d8158u, 0x043111ecu);
}

[[maybe_unused]] void initHkType_04311328() {
    registerHkClass(0x105d8164u, 0x1044b6dcu, 0x105d88b8u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044b71cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x1044eef4u);
    writeGuestU32(0x105d819cu, 0x043112b8u);
    writeGuestU32(0x105d8198u, 0x1044b6fcu);
    writeGuestU32(0x105d81a8u, 0x0000000cu);
    writeGuestU32(0x105d8194u, 0x1044b6dcu);
    writeGuestU32(0x105d81a4u, res0);
    writeGuestU32(0x105d81a0u, 0x04311314u);
}

[[maybe_unused]] void initHkType_04311910() {
    registerHkClass(0x105d8284u, 0x1044b840u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044b958u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x04311798u);
    writeGuestU32(0x105e0014u, 0x00000010u);
    writeGuestU32(0x105e0004u, 0x1044b870u);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0008u, 0x00000000u);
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
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0004u, 0x1044bb20u);
    writeGuestU32(0x105e0014u, 0x0000000cu);
    writeGuestU32(0x105e0008u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x04311c64u);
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

[[maybe_unused]] void initHkType_04311f68() {
    registerHkClass(0x105d8434u, 0x1044bc38u, 0x105bd514u, 0x000000a0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044bc44u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0431210c() {
    registerHkClass(0x105d8464u, 0x1044bc9cu, 0x105bacb4u, 0x00000044u, 0x00000000u, 0x00000000u,
                    0x1044bd1cu, 0x00000001u, 0x1044bddcu, 0x00000007u, 0x1044bcfcu, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10409d84u);
    writeGuestU32(0x105d849cu, 0x04311fd8u);
    writeGuestU32(0x105d8498u, 0x1044bcb0u);
    writeGuestU32(0x105d84a8u, 0x00000044u);
    writeGuestU32(0x105d8494u, 0x1044bc9cu);
    writeGuestU32(0x105d84a4u, res0);
    writeGuestU32(0x105d84a0u, 0x043120f8u);
}

[[maybe_unused]] void initHkType_04312228() {
    registerHkClass(0x105d84acu, 0x1044be84u, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044bfc8u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0004u, 0x1044bea8u);
    writeGuestU32(0x105e0014u, 0x00000050u);
    writeGuestU32(0x105e0008u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x043121dcu);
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

[[maybe_unused]] void initHkType_04312488() {
    registerHkClass(0x105d8584u, 0x1044c184u, 0x105d8434u, 0x00000150u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044c194u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04312630() {
    registerHkClass(0x105d85fcu, 0x1044c1f0u, 0x105d69bcu, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044c2dcu, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d8634u, 0x043125f8u);
    writeGuestU32(0x105d8630u, 0x1044c210u);
    writeGuestU32(0x105d8640u, 0x00000030u);
    writeGuestU32(0x105d862cu, 0x1044c1f0u);
    writeGuestU32(0x105d863cu, 0x00000000u);
    writeGuestU32(0x105d8638u, 0x0431262cu);
}

[[maybe_unused]] void initHkType_043128d8() {
    registerHkClass(0x105d8644u, 0x1044c39cu, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044c44cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000001u, 0x00000000u);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0004u, 0x1044c3c4u);
    writeGuestU32(0x105e0014u, 0x00000004u);
    writeGuestU32(0x105e0008u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x043126f4u);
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

[[maybe_unused]] void initHkType_04312aac() {
    const u32 rd0 = readGuestU32(0x10484478u);
    writeGuestU32(0x104844b4u, rd0);
    registerHkClass(0x105d86d4u, 0x1044c490u, 0x105bacb4u, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x1044c500u, 0x00000003u, 0x1048447cu, 0x00000009u, 0x00000000u, 0x00000000u,
                    0x00000001u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x1040a668u);
    writeGuestU32(0x105d870cu, 0x04312a2cu);
    writeGuestU32(0x105d8708u, 0x1044c4a0u);
    writeGuestU32(0x105d8718u, 0x0000002cu);
    writeGuestU32(0x105d8704u, 0x1044c490u);
    writeGuestU32(0x105d8714u, res1);
    writeGuestU32(0x105d8710u, 0x04312a98u);
}

[[maybe_unused]] void initHkType_04312d70() {
    registerHkClass(0x105d8764u, 0x1044c6a8u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044c778u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0004u, 0x1044c6d0u);
    writeGuestU32(0x105e0014u, 0x00000030u);
    writeGuestU32(0x105e0008u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x04312d24u);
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
    registerHkClass(0x105d883cu, 0x1044ca70u, 0x105d7cacu, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044ca98u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_043133c4() {
    const u32 rd0 = readGuestU32(0x10484554u);
    const u32 rd1 = readGuestU32(0x1048455cu);
    writeGuestU32(0x104849d4u, rd0);
    const u32 rd2 = readGuestU32(0x10484560u);
    writeGuestU32(0x104845b4u, rd1);
    const u32 rd3 = readGuestU32(0x10484558u);
    writeGuestU32(0x104846d4u, rd3);
    writeGuestU32(0x104845ccu, rd2);
    registerHkClass(0x105d8870u, 0x1044cabcu, 0x105bacb4u, 0x000000f0u, 0x00000000u, 0x00000000u,
                    0x1044d4d0u, 0x00000005u, 0x10484564u, 0x00000036u, 0x1044d534u, 0x00000000u,
                    0x00000000u, 0x00000012u);
    const u32 res4 = finishHkTypeInfo(0x1044cb5cu);
    writeGuestU32(0x105d88b0u, res4);
    writeGuestU32(0x105d88a8u, 0x0431337cu);
    writeGuestU32(0x105d88a4u, 0x1044caccu);
    writeGuestU32(0x105d88b4u, 0x000000f0u);
    writeGuestU32(0x105d88acu, 0x043133b0u);
    writeGuestU32(0x105d88a0u, 0x1044cabcu);
}

[[maybe_unused]] void initHkType_043134d0() {
    registerHkClass(0x105d88b8u, 0x1044d690u, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
}

[[maybe_unused]] void initHkType_04313580() {
    registerHkClass(0x105d88e8u, 0x1044d6b0u, 0x105bacb4u, 0x00000380u, 0x00000000u, 0x00000000u,
                    0x1044d7c8u, 0x00000003u, 0x1044e108u, 0x00000056u, 0x00000000u, 0x00000000u,
                    0x00000001u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1040adb4u);
    writeGuestU32(0x105d8920u, 0x04313538u);
    writeGuestU32(0x105d891cu, 0x1044d6bcu);
    writeGuestU32(0x105d892cu, 0x00000380u);
    writeGuestU32(0x105d8918u, 0x1044d6b0u);
    writeGuestU32(0x105d8928u, res0);
    writeGuestU32(0x105d8924u, 0x0431356cu);
}

[[maybe_unused]] void initHkType_0431aa3c() {
    registerHkClass(0x105d8a34u, 0x1044f758u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044f9ccu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x0431a684u);
    writeGuestU32(0x105e0014u, 0x00000008u);
    writeGuestU32(0x105e0004u, 0x1044f790u);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0008u, 0x00000000u);
    registerHkClass(0x105d8a7cu, 0x1044f7d0u, 0x105d3894u, 0x00000090u, 0x00000000u, 0x00000000u,
                    0x1044f8ecu, 0x00000001u, 0x1044f984u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e0014u, 0x00000090u);
    writeGuestU32(0x105e0004u, 0x1044f844u);
    writeGuestU32(0x105e0008u, 0x0431a688u);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x0431a6bcu);
}

[[maybe_unused]] void initHkType_0431af88() {
    registerHkClass(0x105d8ac4u, 0x1044fa14u, 0x105d8a7cu, 0x00000090u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e0008u, 0x0431ab88u);
    writeGuestU32(0x105e0004u, 0x1044fa34u);
    writeGuestU32(0x105e000cu, 0x0431abfcu);
    writeGuestU32(0x105e0014u, 0x00000090u);
    writeGuestU32(0x105e0010u, 0x00000000u);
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

[[maybe_unused]] void initHkType_0431b104() {
    const u32 rd0 = readGuestU32(0x1048412cu);
    writeGuestU32(0x10484aa8u, rd0);
    registerHkClass(0x105d8b54u, 0x1044faa0u, 0x105d3c40u, 0x000000e0u, 0x00000000u, 0x00000001u,
                    0x1044fba0u, 0x00000003u, 0x10484a88u, 0x00000008u, 0x1044fbdcu, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res1 = finishHkTypeInfo(0x1040d2acu);
    writeGuestU32(0x105d8b8cu, 0x0431b0bcu);
    writeGuestU32(0x105d8b88u, 0x1044fabcu);
    writeGuestU32(0x105d8b98u, 0x000000e0u);
    writeGuestU32(0x105d8b84u, 0x1044faa0u);
    writeGuestU32(0x105d8b94u, res1);
    writeGuestU32(0x105d8b90u, 0x0431b0f0u);
}

[[maybe_unused]] void initHkType_0431b2d8() {
    registerHkClass(0x105d8b9cu, 0x1044fd90u, 0x105bacb4u, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044fe68u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1044fdf8u);
    writeGuestU32(0x105d8bd4u, 0x0431b1e4u);
    writeGuestU32(0x105d8bd0u, 0x1044fdacu);
    writeGuestU32(0x105d8be0u, 0x0000002cu);
    writeGuestU32(0x105d8bccu, 0x1044fd90u);
    writeGuestU32(0x105d8bdcu, res0);
    writeGuestU32(0x105d8bd8u, 0x0431b2c4u);
}

[[maybe_unused]] void initHkType_0431b590() {
    registerHkClass(0x105d8be4u, 0x1044feb0u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044ff98u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd0 = readGuestU32(0x10484b48u);
    writeGuestU32(0x10484b84u, rd0);
    writeGuestU32(0x105d8c20u, 0x0431b4d8u);
    writeGuestU32(0x105d8c14u, 0x1044feb0u);
    writeGuestU32(0x105d8c24u, 0x00000000u);
    writeGuestU32(0x105d8c1cu, 0x00000000u);
    writeGuestU32(0x105d8c18u, 0x1044fec4u);
    writeGuestU32(0x105d8c28u, 0x00000010u);
    registerHkClass(0x105d8c2cu, 0x1044fedcu, 0x105bacb4u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x10450020u, 0x00000001u, 0x10484b4cu, 0x00000003u, 0x1044fff0u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x1044ffb0u);
    writeGuestU32(0x105d8c6cu, res1);
    writeGuestU32(0x105d8c64u, 0x0431b4dcu);
    writeGuestU32(0x105d8c70u, 0x00000030u);
    writeGuestU32(0x105d8c68u, 0x0431b578u);
    writeGuestU32(0x105d8c5cu, 0x1044fedcu);
    writeGuestU32(0x105d8c60u, 0x1044fee8u);
    registerHkClass(0x105d8c74u, 0x1044fef8u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1044ffc0u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d8cacu, 0x00000000u);
    writeGuestU32(0x105d8ca4u, 0x1044fef8u);
    writeGuestU32(0x105d8ca8u, 0x1044ff18u);
    writeGuestU32(0x105d8cb8u, 0x00000008u);
    writeGuestU32(0x105d8cb0u, 0x0431b58cu);
    writeGuestU32(0x105d8cb4u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0431dec8() {
    registerHkClass(0x105d8cdcu, 0x10450134u, 0x00000000u, 0x00000100u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104501d8u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x0431de84u);
    writeGuestU32(0x105e0008u, 0x00000000u);
    writeGuestU32(0x105e0014u, 0x00000100u);
    writeGuestU32(0x105e0004u, 0x1045014cu);
    writeGuestU32(0x105e0010u, 0x00000000u);
    registerHkClass(0x105d8d24u, 0x10450168u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104501a8u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e0014u, 0x00000008u);
    writeGuestU32(0x105e0004u, 0x1045017cu);
    writeGuestU32(0x105e0008u, 0x0431de8cu);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x0431dec0u);
}

[[maybe_unused]] void initHkType_0431e014() {
    registerHkClass(0x105d8d6cu, 0x1045021cu, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104502ccu, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105d8da4u, 0x0431e00cu);
    writeGuestU32(0x105d8da0u, 0x10450240u);
    writeGuestU32(0x105d8db0u, 0x00000020u);
    writeGuestU32(0x105d8d9cu, 0x1045021cu);
    writeGuestU32(0x105d8dacu, 0x00000000u);
    writeGuestU32(0x105d8da8u, 0x0431e010u);
}

[[maybe_unused]] void initHkType_0431e124() {
    registerHkClass(0x105d8db4u, 0x10450374u, 0x00000000u, 0x00000040u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10450588u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105d8decu, 0x00000000u);
    writeGuestU32(0x105d8df8u, 0x00000040u);
    writeGuestU32(0x105d8de8u, 0x10450394u);
    writeGuestU32(0x105d8df0u, 0x0431e0d8u);
    writeGuestU32(0x105d8df4u, 0x00000000u);
    writeGuestU32(0x105d8de4u, 0x10450374u);
    registerHkClass(0x105d8dfcu, 0x104503b8u, 0x105d3c40u, 0x00000070u, 0x00000000u, 0x00000001u,
                    0x10450430u, 0x00000001u, 0x104504e0u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1040da3cu);
    writeGuestU32(0x105d8e34u, 0x0431e0dcu);
    writeGuestU32(0x105d8e30u, 0x104503d0u);
    writeGuestU32(0x105d8e40u, 0x00000070u);
    writeGuestU32(0x105d8e2cu, 0x104503b8u);
    writeGuestU32(0x105d8e3cu, res0);
    writeGuestU32(0x105d8e38u, 0x0431e110u);
}

[[maybe_unused]] void initHkType_04326e44() {
    writeGuestU32(0x105d8f3cu, 0x00000064u);
    writeGuestU32(0x105d8f34u, 0x00000064u);
    writeGuestU32(0x105d8f30u, 0x00000000u);
    writeGuestU32(0x105d8f38u, 0x00000000u);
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
    writeGuestU32(0x105e0004u, 0x00000014u);
    writeGuestU32(0x105e000cu, 0x00000014u);
    writeGuestU32(0x105e0008u, 0x00000000u);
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

[[maybe_unused]] void initHkType_04327bb0() {
    registerHkClass(0x105d917cu, 0x10452c34u, 0x105d3e08u, 0x00000038u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x10452c6cu, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10455030u);
    writeGuestU32(0x105d91b4u, 0x04327a78u);
    writeGuestU32(0x105d91b0u, 0x10452c50u);
    writeGuestU32(0x105d91c0u, 0x00000038u);
    writeGuestU32(0x105d91acu, 0x10452c34u);
    writeGuestU32(0x105d91bcu, res0);
    writeGuestU32(0x105d91b8u, 0x04327b9cu);
}

[[maybe_unused]] void initHkType_04328004() {
    registerHkClass(0x105d920cu, 0x10452db0u, 0x105d3e08u, 0x00000040u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x10452df4u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10455238u);
    writeGuestU32(0x105d9244u, 0x04327e98u);
    writeGuestU32(0x105d9240u, 0x10452dd0u);
    writeGuestU32(0x105d9250u, 0x00000040u);
    writeGuestU32(0x105d923cu, 0x10452db0u);
    writeGuestU32(0x105d924cu, res0);
    writeGuestU32(0x105d9248u, 0x04327ff0u);
}

[[maybe_unused]] void initHkType_043282a4() {
    registerHkClass(0x105d9254u, 0x10452e20u, 0x105bacb4u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x104530e8u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x10452f78u);
    writeGuestU32(0x105e0010u, res0);
    writeGuestU32(0x105e0014u, 0x00000050u);
    writeGuestU32(0x105e0008u, 0x043280c4u);
    writeGuestU32(0x105e000cu, 0x04328120u);
    writeGuestU32(0x105e0004u, 0x10452e40u);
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
    writeGuestU32(0x10484d60u, rd0);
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
    writeGuestU32(0x105d93c8u, 0x000003e8u);
    writeGuestU32(0x105d93c0u, 0x000003e8u);
    writeGuestU32(0x105d93c4u, 0x00000000u);
    writeGuestU32(0x105d93bcu, 0x00000000u);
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
    writeGuestU32(0x105e000cu, 0x0432a27cu);
    writeGuestU32(0x105e0014u, 0x00000008u);
    writeGuestU32(0x105e0004u, 0x10453d6cu);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0008u, 0x00000000u);
    registerHkClass(0x105d95f4u, 0x10453d8cu, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10453e88u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e0014u, 0x0000000cu);
    writeGuestU32(0x105e0008u, 0x00000000u);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x0432a280u);
    writeGuestU32(0x105e0004u, 0x10453dacu);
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
    writeGuestU32(0x105d96d8u, 0x000003e8u);
    writeGuestU32(0x105d96d0u, 0x000003e8u);
    writeGuestU32(0x105d96d4u, 0x00000000u);
    writeGuestU32(0x105d96ccu, 0x00000000u);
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
    writeGuestU32(0x105e000cu, 0x0432abf8u);
    writeGuestU32(0x105e0014u, 0x00000160u);
    writeGuestU32(0x105e0004u, 0x10454220u);
    writeGuestU32(0x105e0010u, res1);
    writeGuestU32(0x105e0008u, 0x0432aaa8u);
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
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0004u, 0x104546d8u);
    writeGuestU32(0x105e0014u, 0x00000050u);
    writeGuestU32(0x105e0008u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x0432b398u);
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
    registerHkClass(0x105d992cu, 0x10454824u, 0x105d7da0u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10454aa4u, 0x00000008u, 0x104548e4u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10455754u);
    writeGuestU32(0x105e000cu, 0x0432b76cu);
    writeGuestU32(0x105e0004u, 0x10454834u);
    writeGuestU32(0x105e0014u, 0x00000060u);
    writeGuestU32(0x105e0008u, 0x0432b6a8u);
    writeGuestU32(0x105e0010u, res0);
}

[[maybe_unused]] void initHkType_04332888() {
    registerHkClass(0x105d9aa8u, 0x104559f0u, 0x105bacb4u, 0x00000010u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x10455a30u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x10458368u);
    writeGuestU32(0x105d9ae0u, 0x0433280cu);
    writeGuestU32(0x105d9adcu, 0x10455a0cu);
    writeGuestU32(0x105d9aecu, 0x00000010u);
    writeGuestU32(0x105d9ad8u, 0x104559f0u);
    writeGuestU32(0x105d9ae8u, res0);
    writeGuestU32(0x105d9ae4u, 0x04332874u);
}

[[maybe_unused]] void initHkType_04332a90() {
    registerHkClass(0x105d9af0u, 0x10455a48u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10455af0u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e0008u, 0x04332948u);
    writeGuestU32(0x105e0014u, 0x00000020u);
    writeGuestU32(0x105e0004u, 0x10455a5cu);
    writeGuestU32(0x105e000cu, 0x0433294cu);
    writeGuestU32(0x105e0010u, 0x00000000u);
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

[[maybe_unused]] void initHkType_04332e14() {
    registerHkClass(0x105d9c28u, 0x10455c78u, 0x105da240u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10455c98u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_04332f58() {
    registerHkClass(0x105d9c58u, 0x10455cc0u, 0x00000000u, 0x00000028u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10455f34u, 0x0000000au, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0004u, 0x10455ce4u);
    writeGuestU32(0x105e0014u, 0x00000028u);
    writeGuestU32(0x105e0008u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x04332e84u);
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

[[maybe_unused]] void initHkType_043332cc() {
    registerHkClass(0x105d9d30u, 0x10456320u, 0x105da048u, 0x00000018u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10456434u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x104586acu);
    writeGuestU32(0x105d9d68u, 0x043331ecu);
    writeGuestU32(0x105d9d6cu, 0x04333248u);
    writeGuestU32(0x105d9d70u, res0);
    writeGuestU32(0x105d9d74u, 0x00000018u);
    writeGuestU32(0x105d9d64u, 0x10456344u);
    writeGuestU32(0x105d9d60u, 0x10456320u);
    registerHkClass(0x105d9d78u, 0x10456368u, 0x105da078u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10456494u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res1 = finishHkTypeInfo(0x10458670u);
    writeGuestU32(0x105d9db0u, 0x0433325cu);
    writeGuestU32(0x105d9dacu, 0x1045638cu);
    writeGuestU32(0x105d9dbcu, 0x00000014u);
    writeGuestU32(0x105d9da8u, 0x10456368u);
    writeGuestU32(0x105d9db8u, res1);
    writeGuestU32(0x105d9db4u, 0x043332b8u);
}

[[maybe_unused]] void initHkType_043334e4() {
    registerHkClass(0x105d9dc0u, 0x104564f4u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10456628u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0004u, 0x10456524u);
    writeGuestU32(0x105e0014u, 0x0000000cu);
    writeGuestU32(0x105e0008u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x04333440u);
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
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0004u, 0x104569d8u);
    writeGuestU32(0x105e0014u, 0x0000000cu);
    writeGuestU32(0x105e0008u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x04333a04u);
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

[[maybe_unused]] void initHkType_04334014() {
    registerHkClass(0x105da048u, 0x10456d8cu, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    registerHkClass(0x105da078u, 0x10456da4u, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_043342dc() {
    registerHkClass(0x105da0d8u, 0x10456dd4u, 0x00000000u, 0x000000e0u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10457178u, 0x00000012u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105da110u, 0x00000000u);
    writeGuestU32(0x105da10cu, 0x10456df0u);
    writeGuestU32(0x105da11cu, 0x000000e0u);
    writeGuestU32(0x105da108u, 0x10456dd4u);
    writeGuestU32(0x105da118u, 0x00000000u);
    writeGuestU32(0x105da114u, 0x04334130u);
    registerHkClass(0x105da120u, 0x10456e10u, 0x105d883cu, 0x00000094u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10457328u, 0x0000001au, 0x10457598u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x10458cdcu);
    writeGuestU32(0x105da158u, 0x04334134u);
    writeGuestU32(0x105da154u, 0x10456e24u);
    writeGuestU32(0x105da164u, 0x00000094u);
    writeGuestU32(0x105da150u, 0x10456e10u);
    writeGuestU32(0x105da160u, res0);
    writeGuestU32(0x105da15cu, 0x043342c8u);
}

[[maybe_unused]] void initHkType_043347f4() {
    registerHkClass(0x105da1b0u, 0x1045764cu, 0x00000000u, 0x00000060u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10457850u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0004u, 0x10457678u);
    writeGuestU32(0x105e0014u, 0x00000060u);
    writeGuestU32(0x105e0008u, 0x00000000u);
    writeGuestU32(0x105e000cu, 0x0433467cu);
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

[[maybe_unused]] void initHkType_04334f50() {
    registerHkClass(0x105da288u, 0x10457a08u, 0x00000000u, 0x00000140u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10457b64u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105da2c4u, 0x04334ea0u);
    writeGuestU32(0x105da2b8u, 0x10457a08u);
    writeGuestU32(0x105da2ccu, 0x00000140u);
    writeGuestU32(0x105da2bcu, 0x10457a30u);
    writeGuestU32(0x105da2c0u, 0x04334d64u);
    writeGuestU32(0x105da2c8u, 0x00000000u);
    registerHkClass(0x105da2d0u, 0x10457a5cu, 0x105da3a8u, 0x00000034u, 0x00000000u, 0x00000001u,
                    0x00000000u, 0x00000000u, 0x10457bf4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x10459068u);
    writeGuestU32(0x105da308u, 0x04334ea4u);
    writeGuestU32(0x105da304u, 0x10457a7cu);
    writeGuestU32(0x105da314u, 0x00000034u);
    writeGuestU32(0x105da300u, 0x10457a5cu);
    writeGuestU32(0x105da310u, res0);
    writeGuestU32(0x105da30cu, 0x04334f3cu);
}

[[maybe_unused]] void initHkType_0433571c() {
    registerHkClass(0x105da450u, 0x10457f9cu, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10458074u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105da484u, 0x10457fccu);
    writeGuestU32(0x105da494u, 0x00000030u);
    writeGuestU32(0x105da488u, 0x00000000u);
    writeGuestU32(0x105da48cu, 0x04335718u);
    writeGuestU32(0x105da480u, 0x10457f9cu);
    writeGuestU32(0x105da490u, 0x00000000u);
    registerHkClass(0x105da498u, 0x10458000u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10458020u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_043358f0() {
    registerHkClass(0x105da528u, 0x104580f0u, 0x105bacb4u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x10458180u, 0x00000001u, 0x10458150u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0433e124() {
    registerHkClass(0x105da558u, 0x10459398u, 0x00000000u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10459408u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105da590u, 0x00000000u);
    writeGuestU32(0x105da59cu, 0x00000020u);
    writeGuestU32(0x105da58cu, 0x104593b4u);
    writeGuestU32(0x105da588u, 0x10459398u);
    writeGuestU32(0x105da594u, 0x0433e120u);
    writeGuestU32(0x105da598u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0433e2f0() {
    registerHkClass(0x105da5a0u, 0x10459480u, 0x105bacb4u, 0x00000048u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10459594u, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res0 = finishHkTypeInfo(0x104594f0u);
    writeGuestU32(0x105e0010u, res0);
    writeGuestU32(0x105e000cu, 0x0433e210u);
    writeGuestU32(0x105e0008u, 0x0433e1dcu);
    writeGuestU32(0x105e0014u, 0x00000048u);
    writeGuestU32(0x105e0004u, 0x10459498u);
    registerHkClass(0x105da5e8u, 0x104594b0u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10459500u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e0004u, 0x104594c8u);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0008u, 0x0433e224u);
    writeGuestU32(0x105e0014u, 0x0000000cu);
    writeGuestU32(0x105e000cu, 0x0433e278u);
}

[[maybe_unused]] void initHkType_0433e454() {
    registerHkClass(0x105da630u, 0x10459624u, 0x00000000u, 0x00000050u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045967cu, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105da668u, 0x0433e44cu);
    writeGuestU32(0x105da664u, 0x10459638u);
    writeGuestU32(0x105da674u, 0x00000050u);
    writeGuestU32(0x105da660u, 0x10459624u);
    writeGuestU32(0x105da670u, 0x00000000u);
    writeGuestU32(0x105da66cu, 0x0433e450u);
}

[[maybe_unused]] void initHkType_0433e950() {
    const u32 rd0 = readGuestU32(0x10485200u);
    const u32 rd1 = readGuestU32(0x104851fcu);
    writeGuestU32(0x104850ccu, rd0);
    writeGuestU32(0x104850fcu, rd1);
    registerHkClass(0x105da708u, 0x10459950u, 0x00000000u, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1048507cu, 0x00000009u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105da740u, 0x0433e734u);
    writeGuestU32(0x105da744u, 0x0433e7b0u);
    writeGuestU32(0x105da73cu, 0x1045996cu);
    writeGuestU32(0x105da738u, 0x10459950u);
    writeGuestU32(0x105da748u, 0x00000000u);
    writeGuestU32(0x105da74cu, 0x0000002cu);
    registerHkClass(0x105da750u, 0x10459988u, 0x105da918u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10459a6cu, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res2 = finishHkTypeInfo(0x1045b448u);
    writeGuestU32(0x105da788u, 0x0433e908u);
    writeGuestU32(0x105da784u, 0x1045999cu);
    writeGuestU32(0x105da794u, 0x00000030u);
    writeGuestU32(0x105da780u, 0x10459988u);
    writeGuestU32(0x105da790u, res2);
    writeGuestU32(0x105da78cu, 0x0433e93cu);
}

[[maybe_unused]] void initHkType_0433ebb8() {
    const u32 rd0 = readGuestU32(0x104853ecu);
    const u32 rd1 = readGuestU32(0x104853e8u);
    const u32 rd2 = readGuestU32(0x104853e4u);
    writeGuestU32(0x104851bcu, rd1);
    writeGuestU32(0x104851d4u, rd0);
    writeGuestU32(0x1048518cu, rd2);
    registerHkClass(0x105da798u, 0x10459accu, 0x105da990u, 0x00000020u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x10485154u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 res3 = finishHkTypeInfo(0x1045b544u);
    writeGuestU32(0x105da7d0u, 0x0433eaccu);
    writeGuestU32(0x105da7ccu, 0x10459ae0u);
    writeGuestU32(0x105da7dcu, 0x00000020u);
    writeGuestU32(0x105da7c8u, 0x10459accu);
    writeGuestU32(0x105da7d8u, res3);
    writeGuestU32(0x105da7d4u, 0x0433eba4u);
}

[[maybe_unused]] void initHkType_0433edb4() {
    registerHkClass(0x105da828u, 0x10459ca0u, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x10459cbcu, 0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0433ef34() {
    registerHkClass(0x105da858u, 0x10459d14u, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 rd0 = readGuestU32(0x10485200u);
    const u32 rd1 = readGuestU32(0x104851fcu);
    writeGuestU32(0x1048520cu, rd0);
    writeGuestU32(0x10485284u, rd1);
    registerHkClass(0x105da888u, 0x10459d24u, 0x00000000u, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x10459dc0u, 0x00000002u, 0x10485204u, 0x0000000bu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    const u32 rd2 = readGuestU32(0x104851fcu);
    const u32 rd3 = readGuestU32(0x10485200u);
    writeGuestU32(0x105da8c4u, 0x0433ee1cu);
    writeGuestU32(0x105da8b8u, 0x10459d24u);
    writeGuestU32(0x1048535cu, rd3);
    writeGuestU32(0x1048538cu, rd2);
    writeGuestU32(0x105da8ccu, 0x0000002cu);
    writeGuestU32(0x105da8c0u, 0x00000000u);
    writeGuestU32(0x105da8c8u, 0x00000000u);
    writeGuestU32(0x105da8bcu, 0x10459d34u);
    registerHkClass(0x105da8d0u, 0x10459d44u, 0x00000000u, 0x0000002cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1048530cu, 0x00000009u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000002u);
    writeGuestU32(0x105da908u, 0x0433ee20u);
    writeGuestU32(0x105da90cu, 0x0433eebcu);
    writeGuestU32(0x105da910u, 0x00000000u);
    writeGuestU32(0x105da904u, 0x10459d58u);
    writeGuestU32(0x105da914u, 0x0000002cu);
    writeGuestU32(0x105da900u, 0x10459d44u);
    registerHkClass(0x105da918u, 0x10459d6cu, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x10459e08u, 0x00000001u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
}

[[maybe_unused]] void initHkType_0433f138() {
    registerHkClass(0x105da948u, 0x10459fc8u, 0x00000000u, 0x00000010u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045a22cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0014u, 0x00000010u);
    writeGuestU32(0x105e000cu, 0x0433f134u);
    writeGuestU32(0x105e0004u, 0x10459fecu);
    writeGuestU32(0x105e0008u, 0x0433f130u);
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
    writeGuestU32(0x105e000cu, 0x0433f248u);
    writeGuestU32(0x105e0004u, 0x1045a2a0u);
    writeGuestU32(0x105e0008u, 0x00000000u);
    writeGuestU32(0x105e0014u, 0x00000008u);
    writeGuestU32(0x105e0010u, 0x00000000u);
    registerHkClass(0x105daa38u, 0x1045a2bcu, 0x00000000u, 0x00000104u, 0x00000000u, 0x00000000u,
                    0x1045a7b4u, 0x00000004u, 0x1045a398u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e0004u, 0x1045a2ccu);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0008u, 0x0433f24cu);
    writeGuestU32(0x105e0014u, 0x00000104u);
    writeGuestU32(0x105e000cu, 0x0433f268u);
}

[[maybe_unused]] void initHkType_0433f5a4() {
    registerHkClass(0x105daa80u, 0x1045a804u, 0x00000000u, 0x0000000cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045ab9cu, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105daac0u, 0x00000000u);
    writeGuestU32(0x105daab0u, 0x1045a804u);
    writeGuestU32(0x105daac4u, 0x0000000cu);
    writeGuestU32(0x105daab4u, 0x1045a82cu);
    writeGuestU32(0x105daab8u, 0x0433f4b0u);
    writeGuestU32(0x105daabcu, 0x0433f4b4u);
    registerHkClass(0x105daac8u, 0x1045a858u, 0x00000000u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045a920u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105dab00u, 0x00000000u);
    writeGuestU32(0x105dab04u, 0x0433f554u);
    writeGuestU32(0x105daaf8u, 0x1045a858u);
    writeGuestU32(0x105dab0cu, 0x00000002u);
    writeGuestU32(0x105daafcu, 0x1045a87cu);
    writeGuestU32(0x105dab08u, 0x00000000u);
    registerHkClass(0x105dab10u, 0x1045a8a4u, 0x00000000u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045abe4u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105dab48u, 0x00000000u);
    writeGuestU32(0x105dab4cu, 0x0433f558u);
    writeGuestU32(0x105dab44u, 0x1045a8c8u);
    writeGuestU32(0x105dab54u, 0x00000007u);
    writeGuestU32(0x105dab50u, 0x00000000u);
    writeGuestU32(0x105dab40u, 0x1045a8a4u);
    registerHkClass(0x105dab58u, 0x1045a8f0u, 0x105da9c0u, 0x00000144u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045aa94u, 0x0000000bu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    const u32 res0 = finishHkTypeInfo(0x1045b710u);
    writeGuestU32(0x105dab90u, 0x0433f55cu);
    writeGuestU32(0x105dab8cu, 0x1045a908u);
    writeGuestU32(0x105dab9cu, 0x00000144u);
    writeGuestU32(0x105dab88u, 0x1045a8f0u);
    writeGuestU32(0x105dab98u, res0);
    writeGuestU32(0x105dab94u, 0x0433f590u);
}

[[maybe_unused]] void initHkType_0433fa44() {
    registerHkClass(0x105dabe8u, 0x1045ad20u, 0x00000000u, 0x00000004u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045ae30u, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105dac24u, 0x0433f920u);
    writeGuestU32(0x105dac28u, 0x00000000u);
    writeGuestU32(0x105dac2cu, 0x00000004u);
    writeGuestU32(0x105dac1cu, 0x1045ad3cu);
    writeGuestU32(0x105dac20u, 0x00000000u);
    writeGuestU32(0x105dac18u, 0x1045ad20u);
    registerHkClass(0x105dac30u, 0x1045ad5cu, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045afa8u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105dac68u, 0x0433f924u);
    writeGuestU32(0x105dac74u, 0x00000008u);
    writeGuestU32(0x105dac70u, 0x00000000u);
    writeGuestU32(0x105dac60u, 0x1045ad5cu);
    writeGuestU32(0x105dac64u, 0x1045ad7cu);
    writeGuestU32(0x105dac6cu, 0x0433f958u);
    registerHkClass(0x105dac78u, 0x1045ada0u, 0x00000000u, 0x00000030u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045aff0u, 0x00000007u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    writeGuestU32(0x105dacacu, 0x1045adb8u);
    writeGuestU32(0x105dacbcu, 0x00000030u);
    writeGuestU32(0x105daca8u, 0x1045ada0u);
    writeGuestU32(0x105dacb4u, 0x0433f9f8u);
    writeGuestU32(0x105dacb0u, 0x00000000u);
    writeGuestU32(0x105dacb8u, 0x00000000u);
    registerHkClass(0x105dacc0u, 0x1045add4u, 0x105bacb4u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    registerHkClass(0x105dacf0u, 0x1045ade8u, 0x105dacc0u, 0x0000003cu, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045af30u, 0x00000005u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x1045b928u);
    writeGuestU32(0x105dad28u, 0x0433f9fcu);
    writeGuestU32(0x105dad24u, 0x1045ae04u);
    writeGuestU32(0x105dad34u, 0x0000003cu);
    writeGuestU32(0x105dad20u, 0x1045ade8u);
    writeGuestU32(0x105dad30u, res0);
    writeGuestU32(0x105dad2cu, 0x0433fa30u);
}

[[maybe_unused]] void initHkType_043429b4() {
    registerHkClass(0x105dae40u, 0x1045bd2cu, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045bd80u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x1045bd98u);
    writeGuestU32(0x105dae78u, 0x04342914u);
    writeGuestU32(0x105dae74u, 0x1045bd34u);
    writeGuestU32(0x105dae84u, 0x00000014u);
    writeGuestU32(0x105dae70u, 0x1045bd2cu);
    writeGuestU32(0x105dae80u, res0);
    writeGuestU32(0x105dae7cu, 0x043429a0u);
}

[[maybe_unused]] void initHkType_04342c2c() {
    registerHkClass(0x105dae88u, 0x1045bda8u, 0x00000000u, 0x00000008u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045be2cu, 0x00000002u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u);
    writeGuestU32(0x105e0004u, 0x1045bdc0u);
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0014u, 0x00000008u);
    writeGuestU32(0x105e0008u, 0x04342b48u);
    writeGuestU32(0x105e000cu, 0x04342ba0u);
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

[[maybe_unused]] void initHkType_04342e54() {
    const u32 rd0 = readGuestU32(0x1048548cu);
    writeGuestU32(0x104854b0u, rd0);
    registerHkClass(0x105daf18u, 0x1045be88u, 0x105bacb4u, 0x0000001cu, 0x00000000u, 0x00000000u,
                    0x1045bf40u, 0x00000001u, 0x10485490u, 0x00000003u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x1045bf30u);
    writeGuestU32(0x105daf50u, 0x04342d88u);
    writeGuestU32(0x105daf4cu, 0x1045be9cu);
    writeGuestU32(0x105daf5cu, 0x0000001cu);
    writeGuestU32(0x105daf48u, 0x1045be88u);
    writeGuestU32(0x105daf58u, res1);
    writeGuestU32(0x105daf54u, 0x04342e40u);
}

[[maybe_unused]] void initHkType_04343100() {
    const u32 rd0 = readGuestU32(0x104854d8u);
    writeGuestU32(0x104854fcu, rd0);
    registerHkClass(0x105daf60u, 0x1045c024u, 0x105bacb4u, 0x00000028u, 0x00000000u, 0x00000000u,
                    0x1045c11cu, 0x00000001u, 0x104854dcu, 0x00000006u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res1 = finishHkTypeInfo(0x1045c0ccu);
    writeGuestU32(0x105daf98u, 0x04343004u);
    writeGuestU32(0x105daf94u, 0x1045c038u);
    writeGuestU32(0x105dafa4u, 0x00000028u);
    writeGuestU32(0x105daf90u, 0x1045c024u);
    writeGuestU32(0x105dafa0u, res1);
    writeGuestU32(0x105daf9cu, 0x043430ecu);
}

[[maybe_unused]] void initHkType_0434331c() {
    registerHkClass(0x105dafa8u, 0x1045c1e0u, 0x105bacb4u, 0x00000014u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000000u, 0x1045c220u, 0x00000001u, 0x00000000u, 0x00000000u,
                    0x00000000u, 0x00000001u);
    const u32 res0 = finishHkTypeInfo(0x1045c238u);
    writeGuestU32(0x105dafe0u, 0x043432d4u);
    writeGuestU32(0x105dafdcu, 0x1045c1f8u);
    writeGuestU32(0x105dafecu, 0x00000014u);
    writeGuestU32(0x105dafd8u, 0x1045c1e0u);
    writeGuestU32(0x105dafe8u, res0);
    writeGuestU32(0x105dafe4u, 0x04343308u);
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
    writeGuestU32(0x105e0010u, 0x00000000u);
    writeGuestU32(0x105e0008u, 0x04343ab8u);
    writeGuestU32(0x105e000cu, 0x04343b10u);
    writeGuestU32(0x105e0014u, 0x00000008u);
    writeGuestU32(0x105e0004u, 0x1045c430u);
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

BOTW_EXPORT(0x03ce2c84, &initHkType_03ce2c84);
BOTW_EXPORT(0x03ce4d4c, &initHkType_03ce4d4c);
BOTW_EXPORT(0x03ce6878, &initHkType_03ce6878);
BOTW_EXPORT(0x03ce7ac4, &initHkType_03ce7ac4);
BOTW_EXPORT(0x03ce8644, &initHkType_03ce8644);
BOTW_EXPORT(0x03cea9c8, &initHkType_03cea9c8);
BOTW_EXPORT(0x03cf0fcc, &initHkType_03cf0fcc);
BOTW_EXPORT(0x03e5daa8, &initHkType_03e5daa8);
BOTW_EXPORT(0x03e5e8b0, &initHkType_03e5e8b0);
BOTW_EXPORT(0x03e5f340, &initHkType_03e5f340);
BOTW_EXPORT(0x03e5f810, &initHkType_03e5f810);
BOTW_EXPORT(0x03e60568, &initHkType_03e60568);
BOTW_EXPORT(0x03e60d10, &initHkType_03e60d10);
BOTW_EXPORT(0x03e639dc, &initHkType_03e639dc);
BOTW_EXPORT(0x03e63d20, &initHkType_03e63d20);
BOTW_EXPORT(0x03e65050, &initHkType_03e65050);
BOTW_EXPORT(0x03e651d8, &initHkType_03e651d8);
BOTW_EXPORT(0x03e654b4, &initHkType_03e654b4);
BOTW_EXPORT(0x03eb7c24, &initHkType_03eb7c24);
BOTW_EXPORT(0x03ebce44, &initHkType_03ebce44);
BOTW_EXPORT(0x03f02460, &initHkType_03f02460);
BOTW_EXPORT(0x03f434f4, &initHkType_03f434f4);
BOTW_EXPORT(0x03f7edfc, &initHkType_03f7edfc);
BOTW_EXPORT(0x03f94fbc, &initHkType_03f94fbc);
BOTW_EXPORT(0x03f98778, &initHkType_03f98778);
BOTW_EXPORT(0x03fa3e7c, &initHkType_03fa3e7c);
BOTW_EXPORT(0x03fa41ec, &initHkType_03fa41ec);
BOTW_EXPORT(0x03fa4a98, &initHkType_03fa4a98);
BOTW_EXPORT(0x040687e4, &initHkType_040687e4);
BOTW_EXPORT(0x0406bc98, &initHkType_0406bc98);
BOTW_EXPORT(0x04078ac8, &initHkType_04078ac8);
BOTW_EXPORT(0x040a5da4, &initHkType_040a5da4);
BOTW_EXPORT(0x0410db04, &initHkType_0410db04);
BOTW_EXPORT(0x041c326c, &initHkType_041c326c);
BOTW_EXPORT(0x041c63e8, &initHkType_041c63e8);
BOTW_EXPORT(0x041c71a4, &initHkType_041c71a4);
BOTW_EXPORT(0x041c7420, &initHkType_041c7420);
BOTW_EXPORT(0x041c8768, &initHkType_041c8768);
BOTW_EXPORT(0x041c89ac, &initHkType_041c89ac);
BOTW_EXPORT(0x041c8be0, &initHkType_041c8be0);
BOTW_EXPORT(0x041c8e24, &initHkType_041c8e24);
BOTW_EXPORT(0x041c9078, &initHkType_041c9078);
BOTW_EXPORT(0x041c9500, &initHkType_041c9500);
BOTW_EXPORT(0x041c9b34, &initHkType_041c9b34);
BOTW_EXPORT(0x041ca184, &initHkType_041ca184);
BOTW_EXPORT(0x041ca3f0, &initHkType_041ca3f0);
BOTW_EXPORT(0x041cbea8, &initHkType_041cbea8);
BOTW_EXPORT(0x041cd31c, &initHkType_041cd31c);
BOTW_EXPORT(0x041cd8e8, &initHkType_041cd8e8);
BOTW_EXPORT(0x041fade0, &initHkType_041fade0);
BOTW_EXPORT(0x041faea0, &initHkType_041faea0);
BOTW_EXPORT(0x0421aa60, &initHkType_0421aa60);
BOTW_EXPORT(0x0421b5f0, &initHkType_0421b5f0);
BOTW_EXPORT(0x0421b88c, &initHkType_0421b88c);
BOTW_EXPORT(0x0421c628, &initHkType_0421c628);
BOTW_EXPORT(0x0421d3d8, &initHkType_0421d3d8);
BOTW_EXPORT(0x042237b0, &initHkType_042237b0);
BOTW_EXPORT(0x04223c68, &initHkType_04223c68);
BOTW_EXPORT(0x04224208, &initHkType_04224208);
BOTW_EXPORT(0x042244b8, &initHkType_042244b8);
BOTW_EXPORT(0x04225380, &initHkType_04225380);
BOTW_EXPORT(0x04226400, &initHkType_04226400);
BOTW_EXPORT(0x04227c80, &initHkType_04227c80);
BOTW_EXPORT(0x042283b4, &initHkType_042283b4);
BOTW_EXPORT(0x042289d0, &initHkType_042289d0);
BOTW_EXPORT(0x0422bcc4, &initHkType_0422bcc4);
BOTW_EXPORT(0x0423df28, &initHkType_0423df28);
BOTW_EXPORT(0x0423e298, &initHkType_0423e298);
BOTW_EXPORT(0x0423e774, &initHkType_0423e774);
BOTW_EXPORT(0x0423eb34, &initHkType_0423eb34);
BOTW_EXPORT(0x04240964, &initHkType_04240964);
BOTW_EXPORT(0x042410cc, &initHkType_042410cc);
BOTW_EXPORT(0x042449d8, &initHkType_042449d8);
BOTW_EXPORT(0x042453fc, &initHkType_042453fc);
BOTW_EXPORT(0x04245728, &initHkType_04245728);
BOTW_EXPORT(0x0424fd48, &initHkType_0424fd48);
BOTW_EXPORT(0x04272340, &initHkType_04272340);
BOTW_EXPORT(0x04272410, &initHkType_04272410);
BOTW_EXPORT(0x042727bc, &initHkType_042727bc);
BOTW_EXPORT(0x042729c0, &initHkType_042729c0);
BOTW_EXPORT(0x04273624, &initHkType_04273624);
BOTW_EXPORT(0x04273eb0, &initHkType_04273eb0);
BOTW_EXPORT(0x04274728, &initHkType_04274728);
BOTW_EXPORT(0x04274830, &initHkType_04274830);
BOTW_EXPORT(0x04274fd4, &initHkType_04274fd4);
BOTW_EXPORT(0x04275604, &initHkType_04275604);
BOTW_EXPORT(0x04275fac, &initHkType_04275fac);
BOTW_EXPORT(0x042763c4, &initHkType_042763c4);
BOTW_EXPORT(0x04276dd0, &initHkType_04276dd0);
BOTW_EXPORT(0x042776fc, &initHkType_042776fc);
BOTW_EXPORT(0x042777bc, &initHkType_042777bc);
BOTW_EXPORT(0x042778d4, &initHkType_042778d4);
BOTW_EXPORT(0x04277ab8, &initHkType_04277ab8);
BOTW_EXPORT(0x0427837c, &initHkType_0427837c);
BOTW_EXPORT(0x042784b0, &initHkType_042784b0);
BOTW_EXPORT(0x0427857c, &initHkType_0427857c);
BOTW_EXPORT(0x042788c8, &initHkType_042788c8);
BOTW_EXPORT(0x04289e24, &initHkType_04289e24);
BOTW_EXPORT(0x04289f3c, &initHkType_04289f3c);
BOTW_EXPORT(0x0428ab5c, &initHkType_0428ab5c);
BOTW_EXPORT(0x0428ac18, &initHkType_0428ac18);
BOTW_EXPORT(0x0428ad08, &initHkType_0428ad08);
BOTW_EXPORT(0x0428b4a0, &initHkType_0428b4a0);
BOTW_EXPORT(0x0428b560, &initHkType_0428b560);
BOTW_EXPORT(0x0428b9ec, &initHkType_0428b9ec);
BOTW_EXPORT(0x0428c768, &initHkType_0428c768);
BOTW_EXPORT(0x0428c9f4, &initHkType_0428c9f4);
BOTW_EXPORT(0x0428caa4, &initHkType_0428caa4);
BOTW_EXPORT(0x0428cb6c, &initHkType_0428cb6c);
BOTW_EXPORT(0x0428d200, &initHkType_0428d200);
BOTW_EXPORT(0x0428d584, &initHkType_0428d584);
BOTW_EXPORT(0x0428e01c, &initHkType_0428e01c);
BOTW_EXPORT(0x0428e0dc, &initHkType_0428e0dc);
BOTW_EXPORT(0x0428e68c, &initHkType_0428e68c);
BOTW_EXPORT(0x0428f400, &initHkType_0428f400);
BOTW_EXPORT(0x0428f880, &initHkType_0428f880);
BOTW_EXPORT(0x0428fb80, &initHkType_0428fb80);
BOTW_EXPORT(0x0428fe84, &initHkType_0428fe84);
BOTW_EXPORT(0x04290aa0, &initHkType_04290aa0);
BOTW_EXPORT(0x04290e94, &initHkType_04290e94);
BOTW_EXPORT(0x04291260, &initHkType_04291260);
BOTW_EXPORT(0x042a8fd0, &initHkType_042a8fd0);
BOTW_EXPORT(0x042ab140, &initHkType_042ab140);
BOTW_EXPORT(0x042d83e4, &initHkType_042d83e4);
BOTW_EXPORT(0x042d8820, &initHkType_042d8820);
BOTW_EXPORT(0x042d89ec, &initHkType_042d89ec);
BOTW_EXPORT(0x042d8ab8, &initHkType_042d8ab8);
BOTW_EXPORT(0x042d8b84, &initHkType_042d8b84);
BOTW_EXPORT(0x042d8cf8, &initHkType_042d8cf8);
BOTW_EXPORT(0x042d8e3c, &initHkType_042d8e3c);
BOTW_EXPORT(0x042d91e4, &initHkType_042d91e4);
BOTW_EXPORT(0x042dbc34, &initHkType_042dbc34);
BOTW_EXPORT(0x042dbce4, &initHkType_042dbce4);
BOTW_EXPORT(0x042dbebc, &initHkType_042dbebc);
BOTW_EXPORT(0x042dbfd4, &initHkType_042dbfd4);
BOTW_EXPORT(0x042dc380, &initHkType_042dc380);
BOTW_EXPORT(0x042dc498, &initHkType_042dc498);
BOTW_EXPORT(0x042e6bb8, &initHkType_042e6bb8);
BOTW_EXPORT(0x042e7280, &initHkType_042e7280);
BOTW_EXPORT(0x042e74f8, &initHkType_042e74f8);
BOTW_EXPORT(0x042e7930, &initHkType_042e7930);
BOTW_EXPORT(0x042e7c84, &initHkType_042e7c84);
BOTW_EXPORT(0x042e7df4, &initHkType_042e7df4);
BOTW_EXPORT(0x042e80ac, &initHkType_042e80ac);
BOTW_EXPORT(0x042e8784, &initHkType_042e8784);
BOTW_EXPORT(0x042e87e4, &initHkType_042e87e4);
BOTW_EXPORT(0x042e89cc, &initHkType_042e89cc);
BOTW_EXPORT(0x042e8c2c, &initHkType_042e8c2c);
BOTW_EXPORT(0x042e8c8c, &initHkType_042e8c8c);
BOTW_EXPORT(0x042e8d40, &initHkType_042e8d40);
BOTW_EXPORT(0x042e9264, &initHkType_042e9264);
BOTW_EXPORT(0x042e9374, &initHkType_042e9374);
BOTW_EXPORT(0x042f2238, &initHkType_042f2238);
BOTW_EXPORT(0x042f2fc8, &initHkType_042f2fc8);
BOTW_EXPORT(0x042f334c, &initHkType_042f334c);
BOTW_EXPORT(0x043028a8, &initHkType_043028a8);
BOTW_EXPORT(0x04303010, &initHkType_04303010);
BOTW_EXPORT(0x04303274, &initHkType_04303274);
BOTW_EXPORT(0x04304924, &initHkType_04304924);
BOTW_EXPORT(0x0430499c, &initHkType_0430499c);
BOTW_EXPORT(0x04304c24, &initHkType_04304c24);
BOTW_EXPORT(0x04304efc, &initHkType_04304efc);
BOTW_EXPORT(0x04305598, &initHkType_04305598);
BOTW_EXPORT(0x04305704, &initHkType_04305704);
BOTW_EXPORT(0x04305d08, &initHkType_04305d08);
BOTW_EXPORT(0x04306150, &initHkType_04306150);
BOTW_EXPORT(0x04306410, &initHkType_04306410);
BOTW_EXPORT(0x04306828, &initHkType_04306828);
BOTW_EXPORT(0x04306aa4, &initHkType_04306aa4);
BOTW_EXPORT(0x04306d14, &initHkType_04306d14);
BOTW_EXPORT(0x04307378, &initHkType_04307378);
BOTW_EXPORT(0x0430773c, &initHkType_0430773c);
BOTW_EXPORT(0x043082a8, &initHkType_043082a8);
BOTW_EXPORT(0x043085f0, &initHkType_043085f0);
BOTW_EXPORT(0x043087d0, &initHkType_043087d0);
BOTW_EXPORT(0x0430faf8, &initHkType_0430faf8);
BOTW_EXPORT(0x0430fbb4, &initHkType_0430fbb4);
BOTW_EXPORT(0x0430fff8, &initHkType_0430fff8);
BOTW_EXPORT(0x043101b0, &initHkType_043101b0);
BOTW_EXPORT(0x04311200, &initHkType_04311200);
BOTW_EXPORT(0x04311328, &initHkType_04311328);
BOTW_EXPORT(0x04311f68, &initHkType_04311f68);
BOTW_EXPORT(0x0431210c, &initHkType_0431210c);
BOTW_EXPORT(0x04312488, &initHkType_04312488);
BOTW_EXPORT(0x04312630, &initHkType_04312630);
BOTW_EXPORT(0x04312aac, &initHkType_04312aac);
BOTW_EXPORT(0x043133c4, &initHkType_043133c4);
BOTW_EXPORT(0x043134d0, &initHkType_043134d0);
BOTW_EXPORT(0x04313580, &initHkType_04313580);
BOTW_EXPORT(0x0431b104, &initHkType_0431b104);
BOTW_EXPORT(0x0431b2d8, &initHkType_0431b2d8);
BOTW_EXPORT(0x0431b590, &initHkType_0431b590);
BOTW_EXPORT(0x0431e014, &initHkType_0431e014);
BOTW_EXPORT(0x0431e124, &initHkType_0431e124);
BOTW_EXPORT(0x04327bb0, &initHkType_04327bb0);
BOTW_EXPORT(0x04328004, &initHkType_04328004);
BOTW_EXPORT(0x04332888, &initHkType_04332888);
BOTW_EXPORT(0x04332e14, &initHkType_04332e14);
BOTW_EXPORT(0x043332cc, &initHkType_043332cc);
BOTW_EXPORT(0x04334014, &initHkType_04334014);
BOTW_EXPORT(0x043342dc, &initHkType_043342dc);
BOTW_EXPORT(0x04334f50, &initHkType_04334f50);
BOTW_EXPORT(0x0433571c, &initHkType_0433571c);
BOTW_EXPORT(0x043358f0, &initHkType_043358f0);
BOTW_EXPORT(0x0433e124, &initHkType_0433e124);
BOTW_EXPORT(0x0433e454, &initHkType_0433e454);
BOTW_EXPORT(0x0433e950, &initHkType_0433e950);
BOTW_EXPORT(0x0433ebb8, &initHkType_0433ebb8);
BOTW_EXPORT(0x0433edb4, &initHkType_0433edb4);
BOTW_EXPORT(0x0433ef34, &initHkType_0433ef34);
BOTW_EXPORT(0x0433f5a4, &initHkType_0433f5a4);
BOTW_EXPORT(0x0433fa44, &initHkType_0433fa44);
BOTW_EXPORT(0x043429b4, &initHkType_043429b4);
BOTW_EXPORT(0x04342e54, &initHkType_04342e54);
BOTW_EXPORT(0x04343100, &initHkType_04343100);
BOTW_EXPORT(0x0434331c, &initHkType_0434331c);
