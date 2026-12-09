// Adapted from open-ead/agl (see CREDITS.md) and verified against Wii U v208.
#include "botw/abi.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"

namespace agl::utl {

namespace {

[[maybe_unused]] const char* getStringParameterPtr(const ParameterBase* param) {
    const auto* str = reinterpret_cast<const sead::SafeString*>(reinterpret_cast<const u8*>(param) +
                                                                sizeof(ParameterBase));
    str->callAssureTermination();
    return str->cstr();
}

[[maybe_unused]] bool isSameParameterType(const ParameterBase* self, const ParameterBase* other) {
#if BOTW_GUEST_LAYOUT
    const u32 other_vtable = *reinterpret_cast<const be<u32>*>(other);
    const u32 other_type_id = *botw::guest_to_host<be<u32>>(other_vtable);
    const u32 self_type_id =
        *reinterpret_cast<const be<u32>*>(reinterpret_cast<const u8*>(self) + 0x10);
    return other_type_id == self_type_id;
#else
    return self == other;
#endif
}

} // namespace

BOTW_EXPORT(0x0349e224, &getStringParameterPtr);
BOTW_EXPORT(0x034c8570, &getStringParameterPtr);
BOTW_EXPORT(0x034c85b0, &getStringParameterPtr);
BOTW_EXPORT(0x0353b288, &getStringParameterPtr);
BOTW_EXPORT(0x035d583c, &getStringParameterPtr);
BOTW_EXPORT(0x035d587c, &getStringParameterPtr);
BOTW_EXPORT(0x035de848, &getStringParameterPtr);
BOTW_EXPORT(0x035e17f0, &getStringParameterPtr);
BOTW_EXPORT(0x035e6424, &getStringParameterPtr);
BOTW_EXPORT(0x035e7f14, &getStringParameterPtr);
BOTW_EXPORT(0x035e8f08, &getStringParameterPtr);
BOTW_EXPORT(0x035e9e20, &getStringParameterPtr);
BOTW_EXPORT(0x035eb498, &getStringParameterPtr);
BOTW_EXPORT(0x0367b6f8, &getStringParameterPtr);
BOTW_EXPORT(0x0367b738, &getStringParameterPtr);
BOTW_EXPORT(0x0377aa50, &getStringParameterPtr);
BOTW_EXPORT(0x0380b004, &getStringParameterPtr);
BOTW_EXPORT(0x03814c20, &getStringParameterPtr);
BOTW_EXPORT(0x0381b790, &getStringParameterPtr);
BOTW_EXPORT(0x0381df08, &getStringParameterPtr);
BOTW_EXPORT(0x0381df48, &getStringParameterPtr);
BOTW_EXPORT(0x03888ccc, &getStringParameterPtr);
BOTW_EXPORT(0x03888d0c, &getStringParameterPtr);
BOTW_EXPORT(0x03888dd4, &getStringParameterPtr);
BOTW_EXPORT(0x03899194, &getStringParameterPtr);
BOTW_EXPORT(0x038991d4, &getStringParameterPtr);
BOTW_EXPORT(0x038994c8, &getStringParameterPtr);
BOTW_EXPORT(0x0389a798, &getStringParameterPtr);
BOTW_EXPORT(0x0389a7d8, &getStringParameterPtr);
BOTW_EXPORT(0x038d47d0, &getStringParameterPtr);
BOTW_EXPORT(0x038d60ac, &getStringParameterPtr);
BOTW_EXPORT(0x038dacf8, &getStringParameterPtr);
BOTW_EXPORT(0x0392d45c, &getStringParameterPtr);
BOTW_EXPORT(0x03933430, &getStringParameterPtr);
BOTW_EXPORT(0x0393ae3c, &getStringParameterPtr);
BOTW_EXPORT(0x0393ccb8, &getStringParameterPtr);
BOTW_EXPORT(0x0393e394, &getStringParameterPtr);
BOTW_EXPORT(0x03ace2a0, &getStringParameterPtr);
BOTW_EXPORT(0x03ace2e0, &getStringParameterPtr);
BOTW_EXPORT(0x03ad14c0, &getStringParameterPtr);
BOTW_EXPORT(0x03ad1500, &getStringParameterPtr);
BOTW_EXPORT(0x03ad1744, &getStringParameterPtr);
BOTW_EXPORT(0x03ad1784, &getStringParameterPtr);
BOTW_EXPORT(0x03ad19c8, &getStringParameterPtr);
BOTW_EXPORT(0x03ad1a08, &getStringParameterPtr);
BOTW_EXPORT(0x03ad1c38, &getStringParameterPtr);
BOTW_EXPORT(0x03af199c, &getStringParameterPtr);
BOTW_EXPORT(0x03af19dc, &getStringParameterPtr);
BOTW_EXPORT(0x03b30ab0, &getStringParameterPtr);
BOTW_EXPORT(0x03b30af0, &getStringParameterPtr);
BOTW_EXPORT(0x03b3732c, &getStringParameterPtr);
BOTW_EXPORT(0x03b3736c, &getStringParameterPtr);
BOTW_EXPORT(0x03b55af8, &getStringParameterPtr);
BOTW_EXPORT(0x03b55b38, &getStringParameterPtr);

BOTW_EXPORT(0x0349e290, &isSameParameterType);
BOTW_EXPORT(0x034b8be4, &isSameParameterType);
BOTW_EXPORT(0x034c8804, &isSameParameterType);
BOTW_EXPORT(0x034c96fc, &isSameParameterType);
BOTW_EXPORT(0x0353b33c, &isSameParameterType);
BOTW_EXPORT(0x03546df8, &isSameParameterType);
BOTW_EXPORT(0x035d5ae4, &isSameParameterType);
BOTW_EXPORT(0x035dc404, &isSameParameterType);
BOTW_EXPORT(0x035de8fc, &isSameParameterType);
BOTW_EXPORT(0x035e6490, &isSameParameterType);
BOTW_EXPORT(0x035e7fc8, &isSameParameterType);
BOTW_EXPORT(0x035e8f74, &isSameParameterType);
BOTW_EXPORT(0x035e9ed4, &isSameParameterType);
BOTW_EXPORT(0x035eb54c, &isSameParameterType);
BOTW_EXPORT(0x0367bdb0, &isSameParameterType);
BOTW_EXPORT(0x0377ab04, &isSameParameterType);
BOTW_EXPORT(0x0380b070, &isSameParameterType);
BOTW_EXPORT(0x0381e168, &isSameParameterType);
BOTW_EXPORT(0x03888e88, &isSameParameterType);
BOTW_EXPORT(0x03899534, &isSameParameterType);
BOTW_EXPORT(0x0389a9f8, &isSameParameterType);
BOTW_EXPORT(0x038d614c, &isSameParameterType);
BOTW_EXPORT(0x038dad64, &isSameParameterType);
BOTW_EXPORT(0x038dda2c, &isSameParameterType);
BOTW_EXPORT(0x0392aca0, &isSameParameterType);
BOTW_EXPORT(0x0392bd80, &isSameParameterType);
BOTW_EXPORT(0x0392d510, &isSameParameterType);
BOTW_EXPORT(0x039334e4, &isSameParameterType);
BOTW_EXPORT(0x03936478, &isSameParameterType);
BOTW_EXPORT(0x0393aef0, &isSameParameterType);
BOTW_EXPORT(0x0393b550, &isSameParameterType);
BOTW_EXPORT(0x0393bb64, &isSameParameterType);
BOTW_EXPORT(0x0393cd6c, &isSameParameterType);
BOTW_EXPORT(0x0393d3a4, &isSameParameterType);
BOTW_EXPORT(0x0393e448, &isSameParameterType);
BOTW_EXPORT(0x0393e840, &isSameParameterType);
BOTW_EXPORT(0x03aa22c0, &isSameParameterType);
BOTW_EXPORT(0x03aa30a4, &isSameParameterType);
BOTW_EXPORT(0x03aa522c, &isSameParameterType);
BOTW_EXPORT(0x03aabdc4, &isSameParameterType);
BOTW_EXPORT(0x03aac5f0, &isSameParameterType);
BOTW_EXPORT(0x03ab4200, &isSameParameterType);
BOTW_EXPORT(0x03ab6c68, &isSameParameterType);
BOTW_EXPORT(0x03abaca4, &isSameParameterType);
BOTW_EXPORT(0x03ac9ff4, &isSameParameterType);
BOTW_EXPORT(0x03acd710, &isSameParameterType);
BOTW_EXPORT(0x03ad4120, &isSameParameterType);
BOTW_EXPORT(0x03ad4eac, &isSameParameterType);
BOTW_EXPORT(0x03af1e10, &isSameParameterType);
BOTW_EXPORT(0x03b00d88, &isSameParameterType);
BOTW_EXPORT(0x03b0ba18, &isSameParameterType);
BOTW_EXPORT(0x03b11e3c, &isSameParameterType);
BOTW_EXPORT(0x03b1d8d4, &isSameParameterType);
BOTW_EXPORT(0x03b228b0, &isSameParameterType);
BOTW_EXPORT(0x03b28034, &isSameParameterType);
BOTW_EXPORT(0x03b293b0, &isSameParameterType);
BOTW_EXPORT(0x03b3777c, &isSameParameterType);
BOTW_EXPORT(0x03b4af24, &isSameParameterType);
BOTW_EXPORT(0x03b55ec4, &isSameParameterType);

} // namespace agl::utl
