#include "Game/Actor/AI/aiPriestBossSynchroMode.h"

namespace uking::ai {

bool PriestBossSynchroMode::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

void PriestBossSynchroMode::leave_() { botw::abi::call<void>(0x027fea38u, this); }

bool PriestBossSynchroMode::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d5c0u, 0x1048d5c4u, 0x101436ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x101436dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101436ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101436bcu>>(type);
}

BOTW_EXPORT(0x02840c64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027fe828u>);
BOTW_EXPORT(0x02840cb8, &PriestBossSynchroMode::init_);
BOTW_EXPORT(0x02841728, &PriestBossSynchroMode::leave_);
BOTW_EXPORT(0x02841a04, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02841a40, &aiPostLeave);
BOTW_EXPORT(0x02841a4c, &PriestBossSynchroMode::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
