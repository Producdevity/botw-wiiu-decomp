// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalPartNormal.h"

namespace uking::ai {

bool StalPartNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc84u, 0x1048dc88u, 0x1015ebccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015ebbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015ebacu>>(type);
}

bool StalPartNormal::init_(sead::Heap* heap) { return true; }

void StalPartNormal::loadParams_() {
    getStaticParam(&mTerritoryArea_s, "TerritoryArea");
    getStaticParam(&mCatchArea_s, "CatchArea");
    getStaticParam(&mWaitTimer_s, "WaitTimer");
    getStaticParam(&mTgtOffset_s, "TgtOffset");
}

BOTW_EXPORT(0x028fe9f0, &StalPartNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028fcb88, &StalPartNormal::init_);
BOTW_EXPORT(0x028fe2ac, &StalPartNormal::loadParams_);

} // namespace uking::ai
