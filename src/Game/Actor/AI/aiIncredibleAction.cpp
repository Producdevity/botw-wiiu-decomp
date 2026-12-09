// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiIncredibleAction.h"

namespace uking::ai {

bool IncredibleAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c6acu, 0x1048c6b0u, 0x10113118u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101130e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101130d0u>>(type);
}

bool IncredibleAction::init_(sead::Heap* heap) { return true; }

void IncredibleAction::loadParams_() {
    getStaticParam(&mIsInvincible_s, "IsInvincible");
    getStaticParam(&mIsUnmoving_s, "IsUnmoving");
    getStaticParam(&mIsNoCollide_s, "IsNoCollide");
    getStaticParam(&mIsUseIncredibleActionDCCallback_s, "IsUseIncredibleActionDCCallback");
}

BOTW_EXPORT(0x026d0bc4, &IncredibleAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026d0458, &IncredibleAction::init_);
BOTW_EXPORT(0x026d0898, &IncredibleAction::loadParams_);

} // namespace uking::ai
