// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectGolem : public GParamListObject {
  public:
    GParamListObjectGolem();

    agl::utl::Parameter<sead::SafeString> mUpperArmRActor;
    agl::utl::Parameter<sead::SafeString> mLowerArmRActor;
    agl::utl::Parameter<sead::SafeString> mUpperArmLActor;
    agl::utl::Parameter<sead::SafeString> mLowerArmLActor;
    agl::utl::Parameter<sead::SafeString> mDefaultWeakPointActor;
    agl::utl::Parameter<bool> mIsDefaultChemicalOn;
};
BOTW_CHECK_SIZE(GParamListObjectGolem, 0x94);

inline GParamListObjectGolem::GParamListObjectGolem() {
    auto* const obj = &mObj;

    mUpperArmRActor.init("", "UpperArmRActor", "", obj);
    mLowerArmRActor.init("", "LowerArmRActor", "", obj);
    mUpperArmLActor.init("", "UpperArmLActor", "", obj);
    mLowerArmLActor.init("", "LowerArmLActor", "", obj);
    mDefaultWeakPointActor.init("", "DefaultWeakPointActor", "", obj);
    mIsDefaultChemicalOn.init(false, "IsDefaultChemicalOn", "", obj);
}

} // namespace ksys::res
