// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelNavMeshMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool LynelNavMeshMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a0cu, 0x10489a08u, 0x1007b1d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104874b0u, 0x104874bcu, 0x1007b1c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007b1b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007b1a0u>>(type);
}

bool LynelNavMeshMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032ca8b0u, this, heap);
}

void LynelNavMeshMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x032ca8b8u, this);
    botw::abi::call<void>(0x02b3ba3cu, detail::fieldPtr(this, 0x44), detail::ptrOf(mActor));
}

void LynelNavMeshMove::leave_() {
    botw::abi::call<void>(0x02b3ba3cu, &mNavHelper, detail::ptrOf(mActor));
    botw::abi::call<void>(0x032cbc00u, this);
}

void LynelNavMeshMove::loadParams_() {
    botw::abi::call<void>(0x032cbc04u, this);
    getDynamicParam(&mTargetPos_d, "TargetPos");
    botw::abi::call<void>(0x02b3b9f4u, &mNavHelper, this);
}

BOTW_EXPORT(0x022eddc8, &LynelNavMeshMove::enter_);
BOTW_EXPORT(0x022edf10, &LynelNavMeshMove::leave_);
BOTW_EXPORT(0x022edf4c, &LynelNavMeshMove::loadParams_);
BOTW_EXPORT(0x022eddc4, &LynelNavMeshMove::init_);
BOTW_EXPORT(0x022ee38c, &LynelNavMeshMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
