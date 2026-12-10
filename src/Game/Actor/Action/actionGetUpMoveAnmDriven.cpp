// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetUpMoveAnmDriven.h"

namespace uking::action {

bool GetUpMoveAnmDriven::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890a0u, 0x104890a4u, 0x100630d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489094u, 0x10489090u, 0x100630c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048908cu, 0x10489088u, 0x100630b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100630a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10063090u>>(type);
}

bool GetUpMoveAnmDriven::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022544ccu, this, heap);
}

void GetUpMoveAnmDriven::loadParams_() {
    botw::abi::call<void>(0x02254514u, this);
    getStaticParam(&mTargetBoneName_s, "TargetBoneName");
}

BOTW_EXPORT(0x022572a4, &GetUpMoveAnmDriven::loadParams_);
BOTW_EXPORT(0x02257008, &GetUpMoveAnmDriven::init_);
BOTW_EXPORT(0x02256fb4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02254478u>);
BOTW_EXPORT(0x022573f0, &GetUpMoveAnmDriven::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
