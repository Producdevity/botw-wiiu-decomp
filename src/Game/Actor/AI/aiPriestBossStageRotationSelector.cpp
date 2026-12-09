#include "Game/Actor/AI/aiPriestBossStageRotationSelector.h"

namespace uking::ai {

bool PriestBossStageRotationSelector::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

void PriestBossStageRotationSelector::leave_() { botw::abi::call<void>(0x027fea38u, this); }

bool PriestBossStageRotationSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d540u, 0x1048d544u, 0x10143524u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x10143514u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10143504u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101434f4u>>(type);
}

void PriestBossStageRotationSelector::loadParams_() { botw::abi::call<void>(0x027fea3cu, this); }

BOTW_EXPORT(0x02840874, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027fe828u>);
BOTW_EXPORT(0x028408e8, &PriestBossStageRotationSelector::init_);
BOTW_EXPORT(0x028409c4, &PriestBossStageRotationSelector::leave_);
BOTW_EXPORT(0x02840a58, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02840a94, &aiPostLeave);
BOTW_EXPORT(0x02840aa0, &PriestBossStageRotationSelector::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028409c8, &PriestBossStageRotationSelector::loadParams_);

} // namespace uking::ai
