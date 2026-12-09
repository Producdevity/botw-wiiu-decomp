// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokAnswerResponceRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void KorokAnswerResponceRoot::loadParams_() {
    getMapUnitParam(&mEffectDispSize_m, "EffectDispSize");
    getMapUnitParam(&mIsNoResponceSound_m, "IsNoResponceSound");
    getMapUnitParam(&mEffectDispActorName_m, "EffectDispActorName");
    getMapUnitParam(&mEffectDIspOffset_m, "EffectDIspOffset");
}

bool KorokAnswerResponceRoot::init_(sead::Heap* heap) { return true; }

void KorokAnswerResponceRoot::leave_() {}

bool KorokAnswerResponceRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c7e0u, 0x1048c7dcu, 0x10117bacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10117b9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10117b8cu>>(type);
}

BOTW_EXPORT(0x026e9b20, &KorokAnswerResponceRoot::loadParams_);

BOTW_EXPORT(0x026e9200, &KorokAnswerResponceRoot::init_);
BOTW_EXPORT(0x026e9b1c, &KorokAnswerResponceRoot::leave_);
BOTW_EXPORT(0x026e9c74, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e9cbc, &KorokAnswerResponceRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
