// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackWalk.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BackWalk::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487844u, 0x10487848u, 0x10020d48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487580u, 0x10487584u, 0x10020d38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487578u, 0x1048757cu, 0x10020d28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10020d18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10020d08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10020cf8u>>(type);
}

void BackWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10020d5cu), 1u, 0u, 0u, -1.0f);
    botw::abi::call<void>(0x0230b0ccu, this);
}

BOTW_EXPORT(0x020ff4b8, &BackWalk::enter_);
BOTW_EXPORT(0x020ff5b4, &BackWalk::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020ff734, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0230b068u>);

BOTW_EXPORT(0x020ff454, &constructActionWithPad<BackWalk, 0x10020d68u, 0x0230afecu, 0x78u>);

} // namespace uking::action
