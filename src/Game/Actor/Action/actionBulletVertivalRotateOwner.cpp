// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBulletVertivalRotateOwner.h"

namespace uking::action {

void BulletVertivalRotateOwner::loadParams_() {
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotSpdAccRatio_s, "RotSpdAccRatio");
    getStaticParam(&mOffsetY_s, "OffsetY");
}

bool BulletVertivalRotateOwner::init_(sead::Heap* heap) { return true; }

void BulletVertivalRotateOwner::leave_() {}

bool BulletVertivalRotateOwner::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487af4u, 0x10487af0u, 0x10028770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10028760u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10028750u>>(type);
}

BOTW_EXPORT(0x0212fd88, &BulletVertivalRotateOwner::loadParams_);

BOTW_EXPORT(0x0212f544, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0212f598, &BulletVertivalRotateOwner::init_);
BOTW_EXPORT(0x0212fd84, &BulletVertivalRotateOwner::leave_);
BOTW_EXPORT(0x0212ff30, &BulletVertivalRotateOwner::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
