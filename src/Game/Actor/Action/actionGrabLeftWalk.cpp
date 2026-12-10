// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGrabLeftWalk.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GrabLeftWalk::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048921cu, 0x10489220u, 0x10066e24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x10066e14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10066e04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10066df4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10066de4u>>(type);
}

void GrabLeftWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022f89fcu, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10066e38u), 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x02269944, &GrabLeftWalk::enter_);
BOTW_EXPORT(0x02269a48, &GrabLeftWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022698e0, &constructActionWithPad<GrabLeftWalk, 0x10066e4cu, 0x022f88ccu, 0x80u>);

} // namespace uking::action
