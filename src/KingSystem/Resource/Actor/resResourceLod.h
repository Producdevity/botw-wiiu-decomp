// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Resource/resParamIOResource.h"
#include "utility/aglParameter.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys::res {

class Lod : public ParamIOResource {
  public:
    bool parse_(u8* data, u32 size, sead::Heap* heap);

    agl::utl::IParameterObj mHeader;
    agl::utl::Parameter<bool> mDisableOutScreenCalcStop;
    agl::utl::Parameter<bool> mDisableXLinkSkip;
    agl::utl::Parameter<s32> mDisableCalcSkipFrame;
    agl::utl::Parameter<bool> mDisableConstActor;
    agl::utl::Parameter<f32> mDistanceScale;
    agl::utl::Parameter<bool> mDisableBehaviorSkip;
    agl::utl::Parameter<bool> mDisableCalcRescueDistLimit;
};
BOTW_CHECK_OFFSET(Lod, mHeader, 0x240);
BOTW_CHECK_OFFSET(Lod, mDisableOutScreenCalcStop, 0x25c);
BOTW_CHECK_OFFSET(Lod, mDisableXLinkSkip, 0x26c);
BOTW_CHECK_OFFSET(Lod, mDisableCalcSkipFrame, 0x27c);
BOTW_CHECK_OFFSET(Lod, mDisableConstActor, 0x28c);
BOTW_CHECK_OFFSET(Lod, mDistanceScale, 0x29c);
BOTW_CHECK_OFFSET(Lod, mDisableBehaviorSkip, 0x2ac);
BOTW_CHECK_OFFSET(Lod, mDisableCalcRescueDistLimit, 0x2bc);
BOTW_CHECK_SIZE(Lod, 0x2cc);

} // namespace ksys::res
