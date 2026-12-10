// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGrabRightTurn.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GrabRightTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489230u, 0x1048922cu, 0x10067134u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x10067124u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10067114u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10067104u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100670f4u>>(type);
}

void GrabRightTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02438238u, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10067148u), 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x02269f40, &GrabRightTurn::enter_);
BOTW_EXPORT(0x0226a0a4, &GrabRightTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02269edc, &constructActionWithPad<GrabRightTurn, 0x10067164u, 0x02437f54u, 0x50u>);

} // namespace uking::action
