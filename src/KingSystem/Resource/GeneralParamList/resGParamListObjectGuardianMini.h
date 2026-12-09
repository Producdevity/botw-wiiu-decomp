// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectGuardianMini : public GParamListObject {
  public:
    GParamListObjectGuardianMini();

    agl::utl::Parameter<s32> mColorType;
    agl::utl::Parameter<sead::SafeString> mBodyMatName;
    agl::utl::Parameter<sead::SafeString> mGuardJustActor;
    agl::utl::Parameter<sead::SafeString> mBeamName;
    agl::utl::Parameter<sead::SafeString> mLineBeamName;
    agl::utl::Parameter<sead::SafeString> mFinalBeamName;
};
BOTW_CHECK_SIZE(GParamListObjectGuardianMini, 0x94);

inline GParamListObjectGuardianMini::GParamListObjectGuardianMini() {
    auto* const obj = &mObj;

    mColorType.init(0, "ColorType", "", obj);
    mBodyMatName.init("", "BodyMatName", "", obj);
    mGuardJustActor.init("", "GuardJustActor", "", obj);
    mBeamName.init("", "BeamName", "", obj);
    mLineBeamName.init("", "LineBeamName", "", obj);
    mFinalBeamName.init("", "FinalBeamName", "", obj);
}

} // namespace ksys::res
