#include "Game/Actor/AI/aiAppearFromTargetFrontGround.h"

namespace uking::ai {

bool AppearFromTargetFrontGround::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024df864u, this, heap);
}

void AppearFromTargetFrontGround::leave_() { botw::abi::call<void>(0x024e1094u, this); }

bool AppearFromTargetFrontGround::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b380u, 0x1048b384u, 0x100cbef8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b36cu, 0x1048b368u, 0x100cbee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cbed8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cbec8u>>(type);
}

void AppearFromTargetFrontGround::loadParams_() { botw::abi::call<void>(0x024e1284u, this); }

BOTW_EXPORT(0x024e2af4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024df7dcu>);
BOTW_EXPORT(0x024e2b48, &AppearFromTargetFrontGround::init_);
BOTW_EXPORT(0x024e2b54, &AppearFromTargetFrontGround::leave_);
BOTW_EXPORT(0x024e2b9c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024e2bd8, &aiPostLeave);
BOTW_EXPORT(0x024e2bf4, &AppearFromTargetFrontGround::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024e2b58, &AppearFromTargetFrontGround::loadParams_);

} // namespace uking::ai
