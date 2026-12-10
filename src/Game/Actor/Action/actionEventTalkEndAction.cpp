// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventTalkEndAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool EventTalkEndAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fda4u, 0x10492cb0u, 0x102a6694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a6684u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a6674u>>(type);
}

void EventTalkEndAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
}

void EventTalkEndAction::calc_() {
    auto* gval_1 = detail::readGlobalPtr(0x1047b054u);
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_3 != 0) {
        return;
    }
    u32 res_4 = botw::abi::call<u32>(0x035fd78cu, gval_1);
    if (res_4 == 0) {
        detail::setFinished(this);
        return;
    } else {
        u8 val_5 = detail::readField<u8>(this, 0x10);
        if (val_5 != 0) {
            return;
        }
        detail::writeField<u8>(this, 0x10, static_cast<u8>(1u));
        botw::abi::call<void>(0x035feca4u, gval_1, 0u);
        return;
    }
}

BOTW_EXPORT(0x032ba774, &EventTalkEndAction::enter_);
BOTW_EXPORT(0x032ba780, &EventTalkEndAction::calc_);
BOTW_EXPORT(0x032ba718, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032ba964, &EventTalkEndAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
