// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerBeamMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerBeamMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a0b4u, 0x1048a0b8u, 0x1008e7ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a0acu, 0x1048a0b0u, 0x1008e7dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x1008e7ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008e7bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008e7acu>>(type);
}

void PlayerBeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02468d80u, this, params);
    const u64 handle = botw::abi::call<u64>(0x0359baa8u, detail::ptrOf(mActor),
                                            detail::globalPtr(0x1008e844u), 0u);
    mBeamHandleHi = static_cast<u32>(handle >> 32);
    mBeamHandleLo = static_cast<u32>(handle);
}

void PlayerBeamMove::loadParams_() { botw::abi::tail_call<void>(0x02469258u, this); }

BOTW_EXPORT(0x0235cecc, &PlayerBeamMove::enter_);
BOTW_EXPORT(0x0235cfc4, &PlayerBeamMove::loadParams_);
BOTW_EXPORT(0x0235ce78, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02468d28u>);
BOTW_EXPORT(0x0235d8b8, &PlayerBeamMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0235ce08, &constructActionWithPad<PlayerBeamMove, 0x1008e880u, 0x02468c84u, 0x64u>);

} // namespace uking::action
