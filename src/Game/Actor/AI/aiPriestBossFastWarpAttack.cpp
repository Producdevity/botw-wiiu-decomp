#include "Game/Actor/AI/aiPriestBossFastWarpAttack.h"

namespace uking::ai {

bool PriestBossFastWarpAttack::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028da54cu, this, heap);
}

bool PriestBossFastWarpAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d358u, 0x1048d35cu, 0x1013de24u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d350u, 0x1048d354u, 0x1013de14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013de04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013ddf4u>>(type);
}

void PriestBossFastWarpAttack::loadParams_() { botw::abi::call<void>(0x028dacacu, this); }

BOTW_EXPORT(0x0281abac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028da320u>);
BOTW_EXPORT(0x0281b164, &PriestBossFastWarpAttack::init_);
BOTW_EXPORT(0x0281b4f4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0281b530, &aiPostLeave);
BOTW_EXPORT(0x0281b564, &PriestBossFastWarpAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0281b330, &PriestBossFastWarpAttack::loadParams_);

} // namespace uking::ai
