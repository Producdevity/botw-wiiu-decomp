#include "Game/Actor/AI/aiPriestBossNormalQuickRecover.h"

namespace uking::ai {

bool PriestBossNormalQuickRecover::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

void PriestBossNormalQuickRecover::leave_() { botw::abi::call<void>(0x027fea38u, this); }

bool PriestBossNormalQuickRecover::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d4b4u, 0x1048d4b8u, 0x101410fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x101410ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101410dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101410ccu>>(type);
}

void PriestBossNormalQuickRecover::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this);
    getDynamicParam(&mIsFromRagdoll_d, "IsFromRagdoll");
}

BOTW_EXPORT(0x02832da4, &PriestBossNormalQuickRecover::loadParams_);
BOTW_EXPORT(0x02832c28, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027fe828u>);
BOTW_EXPORT(0x02832c7c, &PriestBossNormalQuickRecover::init_);
BOTW_EXPORT(0x02832da0, &PriestBossNormalQuickRecover::leave_);
BOTW_EXPORT(0x02833170, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028331ac, &aiPostLeave);
BOTW_EXPORT(0x028331b8, &PriestBossNormalQuickRecover::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
