// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowChildDeviceGaleArrow.h"
#include "Game/Actor/messageHelpers.h"

namespace uking::action {

bool BowChildDeviceGaleArrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ad0u, 0x10487accu, 0x10027d18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10027d08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10027cf8u>>(type);
}

bool BowChildDeviceGaleArrow::init_(sead::Heap* heap) { return true; }

void BowChildDeviceGaleArrow::leave_() {}

void BowChildDeviceGaleArrow::loadParams_() {
    getStaticParam(&mMaxMoveSpeed_s, "MaxMoveSpeed");
    getStaticParam(&mRotateSpeedMax_s, "RotateSpeedMax");
    getStaticParam(&mRotateAccel_s, "RotateAccel");
    getStaticParam(&mRotateOffset_s, "RotateOffset");
    getStaticParam(&mCenterOffset_s, "CenterOffset");
    getDynamicParam(&mID_d, "ID");
    getDynamicParam(&mXRotateAngle_d, "XRotateAngle");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

bool BowChildDeviceGaleArrow::handleMessage_(const ksys::Message* message) {
    constexpr u32 kShootMessage = 0x08000052u;
    constexpr u32 kEndMessage = 0x08000051u;
    if (message == nullptr || actor::hasReceiverIndex(message))
        return false;
    if (actor::getMessageType(message) == kShootMessage) {
        mState = 1;
        return true;
    }
    if (actor::getMessageType(message) == kEndMessage) {
        mIsEnding = 1;
        return true;
    }
    return false;
}

BOTW_EXPORT(0x02129308, &BowChildDeviceGaleArrow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02127ab8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02127b0c, &BowChildDeviceGaleArrow::init_);
BOTW_EXPORT(0x0212879c, &BowChildDeviceGaleArrow::leave_);
BOTW_EXPORT(0x021287a0, &BowChildDeviceGaleArrow::loadParams_);
BOTW_EXPORT(0x02128bc4, &BowChildDeviceGaleArrow::handleMessage_);

} // namespace uking::action
