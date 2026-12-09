// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/Resource/GeneralParamList/resGParamListObject.h"

namespace ksys::res {

class GParamListObjectLumberjackTree : public GParamListObject {
  public:
    GParamListObjectLumberjackTree();

    agl::utl::Parameter<f32> mImpulseThreshold;
    agl::utl::Parameter<bool> mIsValid;
    agl::utl::Parameter<sead::SafeString> mStumpName;
    agl::utl::Parameter<sead::SafeString> mTrunkName;
    agl::utl::Parameter<sead::SafeString> mWeaponWoodName;
    agl::utl::Parameter<sead::SafeString> mBranchName;
};
BOTW_CHECK_SIZE(GParamListObjectLumberjackTree, 0x90);

inline GParamListObjectLumberjackTree::GParamListObjectLumberjackTree() {
    auto* const obj = &mObj;

    mImpulseThreshold.init(100.0f, "ImpulseThreshold", "", obj);
    mIsValid.init(false, "IsValid", "", obj);
    mStumpName.init("", "StumpName", "", obj);
    mTrunkName.init("", "TrunkName", "", obj);
    mWeaponWoodName.init("", "WeaponWoodName", "", obj);
    mBranchName.init("", "BranchName", "", obj);
}

} // namespace ksys::res
