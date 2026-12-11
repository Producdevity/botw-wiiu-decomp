#include "Game/Actor/AI/aiSiteBossReflectArrowRoot.h"

namespace uking::ai {

bool SiteBossReflectArrowRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028cae1cu, this, heap);
}

bool SiteBossReflectArrowRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048daa8u, 0x1048daacu, 0x10157d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048daa0u, 0x1048daa4u, 0x10157cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10157ce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10157cd4u>>(type);
}

void SiteBossReflectArrowRoot::loadParams_() {
    botw::abi::call<void>(0x28cc020u, this);
    getDynamicParam(&mIsReflectAmongChild_d, "IsReflectAmongChild");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x028c3c90, &SiteBossReflectArrowRoot::loadParams_);
BOTW_EXPORT(0x028c3348, &SiteBossReflectArrowRoot::init_);
BOTW_EXPORT(0x028c4eb4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028c4ef0, &aiPostLeave);
BOTW_EXPORT(0x028c4f08, &SiteBossReflectArrowRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
