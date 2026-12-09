#include "Game/Actor/AI/aiPriestBossCircleFormationRush.h"

namespace uking::ai {

bool PriestBossCircleFormationRush::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0281b804u, this, heap);
}

bool PriestBossCircleFormationRush::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d300u, 0x1048d304u, 0x1013c668u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d2f8u, 0x1048d2fcu, 0x1013c648u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013c638u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013c628u>>(type);
}

BOTW_EXPORT(0x02810504, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0281b7a8u>);
BOTW_EXPORT(0x02810558, &PriestBossCircleFormationRush::init_);
BOTW_EXPORT(0x0281139c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028113d8, &aiPostLeave);
BOTW_EXPORT(0x028113f0, &PriestBossCircleFormationRush::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
