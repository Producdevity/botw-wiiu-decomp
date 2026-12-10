// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFollowDungeonRotate.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void FollowDungeonRotate::loadParams_() {
    getStaticParam(&mIsChangeableOnEnter_s, "IsChangeableOnEnter");
    getStaticParam(&mIsSetNoHit_s, "IsSetNoHit");
}

bool FollowDungeonRotate::init_(sead::Heap* heap) { return true; }

void FollowDungeonRotate::leave_() {}

bool FollowDungeonRotate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886fcu, 0x10488700u, 0x10048f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10048f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10048f30u>>(type);
}

void FollowDungeonRotate::calc_() { detail::vcallAt<void>(this, 0xc, 0x104); }

BOTW_EXPORT(0x021dbf9c, &FollowDungeonRotate::calc_);
BOTW_EXPORT(0x021dbfb0, &FollowDungeonRotate::loadParams_);

BOTW_EXPORT(0x021dbe44, &constructAction<FollowDungeonRotate, 0x10048f8cu>);
BOTW_EXPORT(0x021dbeb4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021dbf08, &FollowDungeonRotate::init_);
BOTW_EXPORT(0x021dbfac, &FollowDungeonRotate::leave_);
BOTW_EXPORT(0x021dc154, &FollowDungeonRotate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
