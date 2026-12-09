// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemoteBomb.h"

namespace uking::ai {

bool RemoteBomb::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7b0u, 0x1048d7b4u, 0x1014a86cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014a85cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014a84cu>>(type);
}

void RemoteBomb::loadParams_() {
    getStaticParam(&mWindRatio_s, "WindRatio");
    getStaticParam(&mXLinkKey_s, "XLinkKey");
    getAITreeVariable(&mIsIgniteCarriedBomb_a, "IsIgniteCarriedBomb");
}

BOTW_EXPORT(0x02872b70, &RemoteBomb::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028725f0, &RemoteBomb::loadParams_);

} // namespace uking::ai
