// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseSaddleDefaultAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool HorseSaddleDefaultAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fde8u, 0x10492cfcu, 0x102a8de8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8db8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8da8u>>(type);
}

void HorseSaddleDefaultAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
    detail::writeField<u8>(this, 0x1230, static_cast<u8>(0x10u));
}

BOTW_EXPORT(0x032cfbf0, &HorseSaddleDefaultAction::enter_);
BOTW_EXPORT(0x032d0314, &HorseSaddleDefaultAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
