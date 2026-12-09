// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiReturnFromReactionSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool ReturnFromReactionSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7d0u, 0x1048d7d4u, 0x1014af5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014af4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014af3cu>>(type);
}

bool ReturnFromReactionSelect::init_(sead::Heap* heap) { return true; }

void ReturnFromReactionSelect::leave_() {}

void ReturnFromReactionSelect::loadParams_() {
    getStaticParam(&mIsChangeToNormalByFinish_s, "IsChangeToNormalByFinish");
    getStaticParam(&mIsEnableRetFromDamage_s, "IsEnableRetFromDamage");
    getStaticParam(&mIsEnableRetFromGuard_s, "IsEnableRetFromGuard");
    getStaticParam(&mIsEnableRetFromRebound_s, "IsEnableRetFromRebound");
}

bool ReturnFromReactionSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02874944, &ReturnFromReactionSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028744a4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028744f8, &ReturnFromReactionSelect::init_);
BOTW_EXPORT(0x028746f0, &ReturnFromReactionSelect::leave_);
BOTW_EXPORT(0x028746f4, &ReturnFromReactionSelect::loadParams_);

BOTW_EXPORT(0x02874414, (&constructAiZero<ReturnFromReactionSelect, kAiCtor, 0x1014b024u>));
BOTW_EXPORT(0x02874a00, &ReturnFromReactionSelect::isFailed);

} // namespace uking::ai
