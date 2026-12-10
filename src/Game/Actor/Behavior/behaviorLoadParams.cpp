// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace uking::behavior {

namespace {

[[maybe_unused]] constexpr u32 kSafeStringVtblAddr = 0x10263910u;

struct GuestSafeString {
    be<u32> cstr;
    be<u32> vtbl;
};
BOTW_CHECK_SIZE(GuestSafeString, 0x08);

struct ParamBinding {
    u32 getter_addr;
    s32 field_offset;
    u32 name_cstr_addr;
};

[[maybe_unused]] void bindStaticParams(u8* self, u32 base_load_params, const ParamBinding* bindings,
                                       s32 count) {
    if (base_load_params != 0u)
        botw::abi::call<void>(base_load_params, self);
    botw::GuestLocal<GuestSafeString> key;
    for (s32 i = 0; i < count; ++i) {
        key->cstr = bindings[i].name_cstr_addr;
        key->vtbl = kSafeStringVtblAddr;
        botw::abi::call<void>(bindings[i].getter_addr, self, self + bindings[i].field_offset,
                              key.ptr());
    }
}

[[maybe_unused]] void loadParams_BeastGanonWPPrincessShout_029b1770(u8* self) {
    static constexpr ParamBinding kBindings[] = {
        {0x030ff774u, 80, 0x101795e4u},  {0x030ff740u, 84, 0x101795f0u},
        {0x030ff740u, 92, 0x101795f0u},  {0x030ff740u, 100, 0x101795f0u},
        {0x030ff740u, 108, 0x10179614u}, {0x030ff740u, 116, 0x10179620u},
        {0x030ff740u, 124, 0x1017962cu}, {0x030ff740u, 132, 0x1017962cu},
        {0x030ff740u, 140, 0x10179644u}, {0x030ff740u, 148, 0x101795c4u},
        {0x030ff92cu, 156, 0x101795d0u},
    };
    bindStaticParams(self, 0x029dd41cu, kBindings, 11);
}

[[maybe_unused]] void loadParams_NoSensorBombLandNoise_029c8f20(u8* self) {
    static constexpr ParamBinding kBindings[] = {
        {0x030ff774u, 32, 0x1017e204u},
        {0x030ff7a8u, 36, 0x1017e214u},
        {0x030ff7a8u, 40, 0x1017e214u},
    };
    bindStaticParams(self, 0x029c91a4u, kBindings, 3);
}

[[maybe_unused]] void loadParams_SwarmPatternMovingSphere_029e1944(u8* self) {
    static constexpr ParamBinding kBindings[] = {
        {0x030ff774u, 36, 0x10183bdcu},
        {0x030ff7a8u, 40, 0x10183bd4u},
        {0x030ff7a8u, 44, 0x10183bd4u},
    };
    bindStaticParams(self, 0x029df368u, kBindings, 3);
}

[[maybe_unused]] void loadParams_HorseTerrorBehavior_032e021c(u8* self) {
    static constexpr ParamBinding kBindings[] = {
        {0x030ff774u, 216, 0x102ab338u}, {0x030ff774u, 220, 0x102ab344u},
        {0x030ff774u, 224, 0x102ab350u}, {0x030ff774u, 228, 0x102ab350u},
        {0x030ff7a8u, 232, 0x102ab350u},
    };
    bindStaticParams(self, 0x0332d00cu, kBindings, 5);
}

} // namespace

BOTW_EXPORT(0x029b1770, &loadParams_BeastGanonWPPrincessShout_029b1770);
BOTW_EXPORT(0x029c8f20, &loadParams_NoSensorBombLandNoise_029c8f20);
BOTW_EXPORT(0x029e1944, &loadParams_SwarmPatternMovingSphere_029e1944);
BOTW_EXPORT(0x032e021c, &loadParams_HorseTerrorBehavior_032e021c);

} // namespace uking::behavior
