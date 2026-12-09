#include "Game/Actor/AI/aiPriestBossWarpToSafePos.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool PriestBossWarpToSafePos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

void PriestBossWarpToSafePos::calc_() {
    botw::abi::call<void>(0x027fea34u, this);
    if (aiIsChildFinished(this) || aiIsChildFailed(this))
        return;

    auto* child = vcallGetCurrentChild();
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsChildFinished(child))
            aiSetFinished(this);
        else
            aiSetFailed(this);
        return;
    }

    if (aiIsChildChangeable(child))
        mFlags.set(Flag_Changeable);
}

void PriestBossWarpToSafePos::leave_() { botw::abi::call<void>(0x027fea38u, this); }

bool PriestBossWarpToSafePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d5d4u, 0x1048d5d0u, 0x10143bb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x10143ba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10143b98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10143b88u>>(type);
}

BOTW_EXPORT(0x02843248, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027fe828u>);
BOTW_EXPORT(0x0284329c, &PriestBossWarpToSafePos::init_);
BOTW_EXPORT(0x028436c0, &PriestBossWarpToSafePos::calc_);
BOTW_EXPORT(0x028437f8, &PriestBossWarpToSafePos::leave_);
BOTW_EXPORT(0x02843a64, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02843aa0, &aiPostLeave);
BOTW_EXPORT(0x02843aac, &PriestBossWarpToSafePos::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
