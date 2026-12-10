// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetTgIgnoreObstacle.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetTgIgnoreObstacle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a56cu, 0x1048a570u, 0x1009c800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009c7f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009c7e0u>>(type);
}

void SetTgIgnoreObstacle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::tail_call<void>(0x02c1b560u, detail::ptrOf(mActor), 1u);
}

BOTW_EXPORT(0x023aa2f4, &SetTgIgnoreObstacle::enter_);
BOTW_EXPORT(0x023aa234, &constructAction<SetTgIgnoreObstacle, 0x1009c818u>);
BOTW_EXPORT(0x023aa298, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023aa3ec, &SetTgIgnoreObstacle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
