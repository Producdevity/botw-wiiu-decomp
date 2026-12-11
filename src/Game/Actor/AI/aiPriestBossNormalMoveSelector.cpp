#include "Game/Actor/AI/aiPriestBossNormalMoveSelector.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool PriestBossNormalMoveSelector::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

void PriestBossNormalMoveSelector::calc_() {
    botw::abi::call<void>(0x027fea34u, this);
    if (aiIsChildFinished(this) || aiIsChildFailed(this))
        return;
    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child))
        aiSetFinished(this);
}

void PriestBossNormalMoveSelector::leave_() { botw::abi::call<void>(0x027fea38u, this); }

bool PriestBossNormalMoveSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d4b0u, 0x1048d4acu, 0x10140f44u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x10140f34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10140f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10140f14u>>(type);
}

void PriestBossNormalMoveSelector::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this);
    getDynamicParam(&mMoveTargetPos_d, "MoveTargetPos");
}

BOTW_EXPORT(0x0283258c, &PriestBossNormalMoveSelector::loadParams_);
BOTW_EXPORT(0x02831f1c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027fe828u>);
BOTW_EXPORT(0x02831f70, &PriestBossNormalMoveSelector::init_);
BOTW_EXPORT(0x028324c8, &PriestBossNormalMoveSelector::calc_);
BOTW_EXPORT(0x02832588, &PriestBossNormalMoveSelector::leave_);
BOTW_EXPORT(0x02832a78, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02832ab4, &aiPostLeave);
BOTW_EXPORT(0x02832ac0, &PriestBossNormalMoveSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
