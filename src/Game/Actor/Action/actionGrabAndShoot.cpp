// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGrabAndShoot.h"

namespace uking::action {

void GrabAndShoot::loadParams_() {
    getStaticParam(&mGrabIdx_s, "GrabIdx");
    getStaticParam(&mShootSpeed_s, "ShootSpeed");
    getStaticParam(&mShootAng_s, "ShootAng");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mBlurMax_s, "BlurMax");
}

bool GrabAndShoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104891f8u, 0x104891f4u, 0x10066708u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100666f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100666e8u>>(type);
}

bool GrabAndShoot::isChangeable() const { return false; }

void GrabAndShoot::leave_() {}

BOTW_EXPORT(0x02267f4c, &GrabAndShoot::loadParams_);

BOTW_EXPORT(0x022683fc, &GrabAndShoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022684b8, &GrabAndShoot::isChangeable);
BOTW_EXPORT(0x022684c0, &GrabAndShoot::leave_);
BOTW_EXPORT(0x022684c4, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
