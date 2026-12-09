// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHiddenOctarockFindPlayer.h"

namespace uking::ai {

bool HiddenOctarockFindPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c578u, 0x1048c574u, 0x1010e4a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010e498u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010e488u>>(type);
}

bool HiddenOctarockFindPlayer::init_(sead::Heap* heap) { return true; }

void HiddenOctarockFindPlayer::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mActorRadius_s, "ActorRadius");
    getStaticParam(&mLostDistOffset_s, "LostDistOffset");
    getStaticParam(&mNoticeDelayTime_s, "NoticeDelayTime");
}

BOTW_EXPORT(0x026ac850, &HiddenOctarockFindPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026ab744, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026ab798, &HiddenOctarockFindPlayer::init_);
BOTW_EXPORT(0x026ac2a0, &HiddenOctarockFindPlayer::loadParams_);

} // namespace uking::ai
