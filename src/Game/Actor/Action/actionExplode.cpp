// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionExplode.h"

namespace uking::action {

void Explode::loadParams_() {
    getStaticParam(&mSizeUpTime_s, "SizeUpTime");
    getStaticParam(&mExplodeTime_s, "ExplodeTime");
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mUseDefaultEffect_s, "UseDefaultEffect");
    getStaticParam(&mIsDelete_s, "IsDelete");
    getStaticParam(&mIsDamageGuarantee_s, "IsDamageGuarantee");
    getStaticParam(&mIsVanish_s, "IsVanish");
}

bool Explode::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104880c0u, 0x104880c4u, 0x10045450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10045440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10045430u>>(type);
}

BOTW_EXPORT(0x021ccea8, &Explode::loadParams_);

BOTW_EXPORT(0x021cd4e0, &Explode::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
