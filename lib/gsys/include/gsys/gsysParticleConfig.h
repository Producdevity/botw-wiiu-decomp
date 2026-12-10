// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterIO.h"

namespace sead {
class Heap;
} // namespace sead

namespace gsys {

class ParticleConfig {
  public:
    static constexpr u32 kHostIONodeBaseVtable = 0x10354f7cu;
    static constexpr u32 kHostIONodeVtable = 0x10354ff4u;
    static constexpr u32 kParamIOVtable = 0x10355204u;
    static constexpr u32 kData2Vtable = 0x103551bcu;
    static constexpr u32 kParamU32Vtable = 0x1035509cu;
    static constexpr u32 kParamBoolVtable = 0x1035500cu;
    static constexpr u32 kParamFixedStr64Vtable = 0x1035512cu;
    static constexpr u32 kFixedStr64BaseVtable = 0x10354f8cu;
    static constexpr u32 kFixedStr64Vtable = 0x10354fbcu;
    static constexpr u32 kSetNodeMetaIcon = 0x03a1bbd4u;

    ParticleConfig* construct();
    void initialize(sead::Heap* heap, sead::Heap* hio_heap);
    void applyResouce(const void* data);
    const char* getLightMapName(u32 index) const;

#if BOTW_GUEST_LAYOUT
    gptr<const void> mHostIONodeVtable;
#endif
    agl::utl::IParameterIO mParamIO;
    agl::utl::IParameterObj mUnusedObj;
    be<u8> mUnusedFlag0;
    be<u8> mUnusedFlag1;
    BOTW_PAD(0x1ae, 0x02);
    sead::FixedSafeString<64> mUnusedStr;
    agl::utl::IParameterObj mData2;
    agl::utl::Parameter<u32> mGpuParticleHeapSize;
    agl::utl::Parameter<u32> mEffectModelHeapSize;
    agl::utl::Parameter<u32> mPtclEmitCallbackHeapSize;
    agl::utl::Parameter<bool> mEnableParticleLinearDepth;
    agl::utl::Parameter<bool> mEnableBatchProcessStreamOut;
    agl::utl::Parameter<sead::FixedSafeString<64>> mLightMapNames[8];
};
BOTW_CHECK_SIZE(ParticleConfig, 0x528);
BOTW_CHECK_OFFSET(ParticleConfig, mParamIO, 0x004);
BOTW_CHECK_OFFSET(ParticleConfig, mUnusedObj, 0x190);
BOTW_CHECK_OFFSET(ParticleConfig, mUnusedStr, 0x1b0);
BOTW_CHECK_OFFSET(ParticleConfig, mData2, 0x1fc);
BOTW_CHECK_OFFSET(ParticleConfig, mGpuParticleHeapSize, 0x218);
BOTW_CHECK_OFFSET(ParticleConfig, mLightMapNames, 0x268);

} // namespace gsys
