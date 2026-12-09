// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectMasterSword : public GParamListObject {
  public:
    GParamListObjectMasterSword();

    agl::utl::Parameter<bool> mIsMasterSword;
    agl::utl::Parameter<s32> mTrueFormAttackPower;
    agl::utl::Parameter<s32> mTrueFormMagicPower;
    agl::utl::Parameter<f32> mTrueFormBreakRatio;
    agl::utl::Parameter<f32> mSearchEvilDist;
    agl::utl::Parameter<s32> mRecoverTime;
    agl::utl::Parameter<sead::SafeString> mSleepActorName;
    agl::utl::Parameter<sead::SafeString> mTrueFormActorName;
};
BOTW_CHECK_SIZE(GParamListObjectMasterSword, 0xa8);

inline GParamListObjectMasterSword::GParamListObjectMasterSword() {
    auto* const obj = &mObj;

    mIsMasterSword.init(false, "IsMasterSword", "", obj);
    mTrueFormAttackPower.init(-1, "TrueFormAttackPower", "", obj);
    mTrueFormMagicPower.init(-1, "TrueFormMagicPower", "", obj);
    mTrueFormBreakRatio.init(0.5f, "TrueFormBreakRatio", "", obj);
    mSearchEvilDist.init(-1.0f, "SearchEvilDist", "", obj);
    mRecoverTime.init(30, "RecoverTime", "", obj);
    mSleepActorName.init("", "SleepActorName", "", obj);
    mTrueFormActorName.init("", "TrueFormActorName", "", obj);
}

} // namespace ksys::res
