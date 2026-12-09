#include "Game/Actor/AI/aiPriestBossEyeBeamThird.h"

namespace uking::ai {

bool PriestBossEyeBeamThird::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02815934u, this, heap);
}

void PriestBossEyeBeamThird::leave_() { botw::abi::call<void>(0x028160d4u, this); }

bool PriestBossEyeBeamThird::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d34cu, 0x1048d348u, 0x1013dbc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d334u, 0x1048d330u, 0x1013dbb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013dba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013db98u>>(type);
}

BOTW_EXPORT(0x02819fb0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028154e0u>);
BOTW_EXPORT(0x0281a004, &PriestBossEyeBeamThird::init_);
BOTW_EXPORT(0x0281a810, &PriestBossEyeBeamThird::leave_);
BOTW_EXPORT(0x0281a970, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0281a9ac, &aiPostLeave);
BOTW_EXPORT(0x0281a9e0, &PriestBossEyeBeamThird::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
