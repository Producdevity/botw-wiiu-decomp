// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWait.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Wait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489308u, 0x1048930cu, 0x100b6f00u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x100b6ef0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b6ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b6ed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b6ec0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b6eb0u>>(type);
}

void Wait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0244694cu, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100b6f14u), 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x02446560, &Wait::enter_);
BOTW_EXPORT(0x02446658, &Wait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024467d8, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x024464fc, &constructActionWithPad<Wait, 0x100b6f1cu, 0x0244682cu, 0x1cu>);

} // namespace uking::action
