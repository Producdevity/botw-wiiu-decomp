// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeamMove.h"

namespace uking::action {

void BeamMove::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mShieldDamage_s, "ShieldDamage");
    getStaticParam(&mForceExplodeFrame_s, "ForceExplodeFrame");
    getAITreeVariable(&mIsReflectThrownBullet_a, "IsReflectThrownBullet");
}

void BeamMove::leave_() {}

bool BeamMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487958u, 0x10487954u, 0x10024318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10024308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100242f8u>>(type);
}

BOTW_EXPORT(0x021115a8, &BeamMove::loadParams_);

BOTW_EXPORT(0x021108f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021115a4, &BeamMove::leave_);
BOTW_EXPORT(0x021122c0, &BeamMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
