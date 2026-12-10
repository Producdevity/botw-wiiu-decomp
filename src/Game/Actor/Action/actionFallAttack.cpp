// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFallAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void FallAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mAtkBodyName_s, "AtkBodyName");
    getStaticParam(&mJustAvoidDist_s, "JustAvoidDist");
}

bool FallAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f1cu, 0x10486f20u, 0x10045e20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10045de8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10045dd8u>>(type);
}

bool FallAttack::isFinished() const {
    return botw::abi::tail_call<bool>(0x02c1b6c0u, detail::ptrOf(mActor), 0u);
}

BOTW_EXPORT(0x021cf8bc, &FallAttack::isFinished);
BOTW_EXPORT(0x021cffb4, &FallAttack::loadParams_);
BOTW_EXPORT(0x021d0344, &FallAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
