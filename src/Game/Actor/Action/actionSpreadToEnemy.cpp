// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSpreadToEnemy.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SpreadToEnemy::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a900u, 0x1048a904u, 0x100a7eccu>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100a7e7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100a7e6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a7e5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a7e4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a7e3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a7e2cu>>(type);
}

void SpreadToEnemy::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02344914u, this, params);
}
void SpreadToEnemy::calc_() { botw::abi::tail_call<void>(0x0234498cu, this); }
void SpreadToEnemy::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }

void SpreadToEnemy::loadParams_() {
    botw::abi::call<void>(0x02344994u, this);
    getStaticParam(&mSpreadDist_s, "SpreadDist");
}

bool SpreadToEnemy::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x023edf94, &SpreadToEnemy::isFinished);
BOTW_EXPORT(0x023ede50, &SpreadToEnemy::loadParams_);
BOTW_EXPORT(0x023ede44, &SpreadToEnemy::enter_);
BOTW_EXPORT(0x023ede48, &SpreadToEnemy::calc_);
BOTW_EXPORT(0x023ede4c, &SpreadToEnemy::leave_);
BOTW_EXPORT(0x023edfe4, &SpreadToEnemy::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
