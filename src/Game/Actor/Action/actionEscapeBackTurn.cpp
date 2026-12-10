// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEscapeBackTurn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool EscapeBackTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488298u, 0x10488294u, 0x1003b8f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1003b8e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003b8d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003b8c0u>>(type);
}

void EscapeBackTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02196054u, this);
    detail::writeField<u32>(this, 0x64, static_cast<u32>(0u));
    botw::abi::call<void>(0x02196074u, this);
}

void EscapeBackTurn::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x02196294, &EscapeBackTurn::enter_);
BOTW_EXPORT(0x02196b08, &EscapeBackTurn::leave_);
BOTW_EXPORT(0x02197098, &EscapeBackTurn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02197194, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
