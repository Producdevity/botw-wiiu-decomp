// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardJust.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GuardJust::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489374u, 0x10489378u, 0x1006a24cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x1006a23cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1006a22cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1006a21cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006a20cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006a1fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006a1ecu>>(type);
}

void GuardJust::calc_() { botw::abi::tail_call<void>(0x0234498cu, this); }
void GuardJust::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }
void GuardJust::loadParams_() { botw::abi::tail_call<void>(0x02344994u, this); }

void GuardJust::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02344914u, this, params);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x1006a260u), 0u, 0u, 0u, -1.0f);
}

bool GuardJust::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x022791f4, &GuardJust::enter_);
BOTW_EXPORT(0x022792e4, &GuardJust::isFinished);
BOTW_EXPORT(0x02279244, &GuardJust::calc_);
BOTW_EXPORT(0x02279248, &GuardJust::leave_);
BOTW_EXPORT(0x0227924c, &GuardJust::loadParams_);
BOTW_EXPORT(0x02279334, &GuardJust::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0227912c, &constructActionWithPad<GuardJust, 0x1006a26cu, 0x02344874u, 0x14u>);

} // namespace uking::action
