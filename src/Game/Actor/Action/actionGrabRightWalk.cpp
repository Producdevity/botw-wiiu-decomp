// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGrabRightWalk.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GrabRightWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489234u, 0x10489238u, 0x100672ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x100672bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100672acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006729cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006728cu>>(type);
}

void GrabRightWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022f89fcu, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100672e0u), 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x0226a2a4, &GrabRightWalk::enter_);
BOTW_EXPORT(0x0226a3a8, &GrabRightWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0226a240, &constructActionWithPad<GrabRightWalk, 0x100672f4u, 0x022f88ccu, 0x80u>);

} // namespace uking::action
