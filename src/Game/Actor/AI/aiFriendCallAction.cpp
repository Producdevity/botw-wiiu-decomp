// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFriendCallAction.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"

namespace uking::ai {

bool FriendCallAction::handleAck_(const ksys::MessageAck& ack) {
    return callSubobject<0x34u, 0x02b38decu, bool>(this, &ack);
}

bool FriendCallAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c088u, 0x1048c084u, 0x100faae4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100faad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100faac4u>>(type);
}

bool FriendCallAction::init_(sead::Heap* heap) { return true; }

void FriendCallAction::leave_() {}

void FriendCallAction::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mNearDistH_s, "NearDistH");
    getStaticParam(&mNearDistVMax_s, "NearDistVMax");
    getStaticParam(&mNearDistVMin_s, "NearDistVMin");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x0262ab04, &FriendCallAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02629a8c, &FriendCallAction::init_);
BOTW_EXPORT(0x0262a30c, &FriendCallAction::leave_);
BOTW_EXPORT(0x0262a310, &FriendCallAction::loadParams_);

BOTW_EXPORT(0x0262a584, &FriendCallAction::handleAck_);

} // namespace uking::ai
