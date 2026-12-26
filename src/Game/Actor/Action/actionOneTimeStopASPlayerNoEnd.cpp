// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOneTimeStopASPlayerNoEnd.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OneTimeStopASPlayerNoEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f8cu, 0x10489f90u, 0x1008aae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048795cu, 0x10487960u, 0x1008aad0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1008aac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008aab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008aaa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008aa90u>>(type);
}

void OneTimeStopASPlayerNoEnd::leave_() { botw::abi::tail_call<void>(0x023fe894u, this); }
void OneTimeStopASPlayerNoEnd::loadParams_() { botw::abi::tail_call<void>(0x023fe630u, this); }

void OneTimeStopASPlayerNoEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe5b0u, this);
    u8 val_1 = detail::readField<u8>(this, 0xb);
    detail::writeField<u8>(this, 0xb, static_cast<u8>((val_1 & 0xfffffffbu)));
}

void OneTimeStopASPlayerNoEnd::calc_() {
    botw::abi::call<void>(0x023fe62cu, this);
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02344d98, &OneTimeStopASPlayerNoEnd::enter_);
BOTW_EXPORT(0x02344dd0, &OneTimeStopASPlayerNoEnd::calc_);
BOTW_EXPORT(0x02344e20, &OneTimeStopASPlayerNoEnd::leave_);
BOTW_EXPORT(0x02344e24, &OneTimeStopASPlayerNoEnd::loadParams_);
BOTW_EXPORT(0x02344f08, &OneTimeStopASPlayerNoEnd::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02344cd0,
            &constructActionWithPad<OneTimeStopASPlayerNoEnd, 0x1008aaf8u, 0x023fe510u, 0x14u>);

} // namespace uking::action
