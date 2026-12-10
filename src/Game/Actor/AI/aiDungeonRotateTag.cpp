#include "Game/Actor/AI/aiDungeonRotateTag.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void DungeonRotateTag::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = rawPtr(mActor);
    if (!botw::abi::call<bool>(0x0339a0d0u, actor) && botw::abi::call<bool>(0x0339a0e0u, actor)) {
        botw::abi::call<void>(0x02585fd8u, this);
    } else {
        botw::abi::call<void>(0x02585fc8u, this);
    }
}

void DungeonRotateTag::calc_() {
    auto* actor = rawPtr(mActor);
    if (!botw::abi::call<bool>(0x0339a0e0u, actor))
        return;
    if (aiIsCurrentChildRaw(this, rodataStr<0x100e5794u>("待機")) &&
        botw::abi::call<bool>(0x0339a0d0u, actor)) {
        botw::abi::call<void>(0x02585fc8u, this);
        return;
    }
    if (aiIsCurrentChildRaw(this, rodataStr<0x100e579cu>("回転")) &&
        !botw::abi::call<bool>(0x0339a0d0u, actor)) {
        botw::abi::call<void>(0x02585fd8u, this);
    }
}

bool DungeonRotateTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb58u, 0x1048bb5cu, 0x100e5774u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e5764u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e5754u>>(type);
}

BOTW_EXPORT(0x02585f5c, (&constructAiZero<DungeonRotateTag, kAiCtor, 0x100e57acu>));
BOTW_EXPORT(0x02585fe8, &DungeonRotateTag::enter_);
BOTW_EXPORT(0x02586064, &DungeonRotateTag::calc_);
BOTW_EXPORT(0x0258620c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02586248, &aiPostLeave);
BOTW_EXPORT(0x02586254, &DungeonRotateTag::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02586310, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
