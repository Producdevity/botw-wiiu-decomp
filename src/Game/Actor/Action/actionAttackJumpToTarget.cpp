// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAttackJumpToTarget.h"

namespace uking::action {

void AttackJumpToTarget::loadParams_() {
    botw::abi::call<void>(0x022c00bcu, this); // uking::action::JumpToTarget::loadParams_
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mIsIgnoreSmallHit_s, "IsIgnoreSmallHit");
    getStaticParam(&mPosOffsetDist_s, "PosOffsetDist");
    getStaticParam(&mIsCheckNoChangeAS_s, "IsCheckNoChangeAS");
}

BOTW_EXPORT(0x020f346c, &AttackJumpToTarget::loadParams_);

} // namespace uking::action
