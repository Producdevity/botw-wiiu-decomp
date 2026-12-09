// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMimicEnemyNormal.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void MimicEnemyNormal::loadParams_() {
    botw::abi::call<void>(0x025c6c6cu, this); // uking::ai::EnemyNormal::loadParams_
    getStaticParam(&mPlayerForceFindDist_s, "PlayerForceFindDist");
    getStaticParam(&mRideHorseMaskPlayerFindDist_s, "RideHorseMaskPlayerFindDist");
    getAITreeVariable(&mIsStartResetMimicry_a, "IsStartResetMimicry");
}

void MimicEnemyNormal::leave_() { botw::abi::call<void>(0x025c6c00u, this); }

bool MimicEnemyNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc6cu, 0x1048cc68u, 0x10127f64u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x10127f44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10127f34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10127f24u>>(type);
}

bool MimicEnemyNormal::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x02766cd8, &MimicEnemyNormal::loadParams_);

BOTW_EXPORT(0x02765cf8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025c21d0u>);
BOTW_EXPORT(0x02766cd4, &MimicEnemyNormal::leave_);
BOTW_EXPORT(0x02767294, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02767300, &MimicEnemyNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027674a4, &MimicEnemyNormal::isChangeable);

} // namespace uking::ai
