// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossPhaseSelector.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossPhaseSelector::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this); // base::loadParams_
    getStaticParam(&mIsSelectOnlyOnce_s, "IsSelectOnlyOnce");
}

bool PriestBossPhaseSelector::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

void PriestBossPhaseSelector::leave_() { botw::abi::call<void>(0x027fea38u, this); }

bool PriestBossPhaseSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d508u, 0x1048d50cu, 0x10142658u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x10142648u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10142638u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10142628u>>(type);
}

BOTW_EXPORT(0x0283af50, &PriestBossPhaseSelector::loadParams_);

BOTW_EXPORT(0x0283ad2c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027fe828u>);
BOTW_EXPORT(0x0283ade0, &PriestBossPhaseSelector::init_);
BOTW_EXPORT(0x0283af4c, &PriestBossPhaseSelector::leave_);
BOTW_EXPORT(0x0283b030, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0283b078, &PriestBossPhaseSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
