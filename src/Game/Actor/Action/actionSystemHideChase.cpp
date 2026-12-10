// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSystemHideChase.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SystemHideChase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489014u, 0x10489018u, 0x100af034u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048900cu, 0x10489010u, 0x100af024u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100af014u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100af004u>>(type);
}

bool SystemHideChase::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02419ba4u, this, heap);
}
void SystemHideChase::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02419d64u, this, params);
    botw::abi::call<void>(0x0339ded4u, detail::ptrOf(mActor), detail::ptrOf(mTargetPos_d));
}
void SystemHideChase::leave_() { botw::abi::tail_call<void>(0x0241a10cu, this); }

void SystemHideChase::loadParams_() {
    botw::abi::call<void>(0x0241a21cu, this);
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0241a758, &SystemHideChase::loadParams_);
BOTW_EXPORT(0x0241a6e0, &SystemHideChase::init_);
BOTW_EXPORT(0x0241a6e4, &SystemHideChase::enter_);
BOTW_EXPORT(0x0241a754, &SystemHideChase::leave_);
BOTW_EXPORT(0x0241a68c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02419b50u>);
BOTW_EXPORT(0x0241ab78, &SystemHideChase::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0241a620, &constructActionWithPad<SystemHideChase, 0x100af058u, 0x02419aa0u, 0x14u>);

} // namespace uking::action
