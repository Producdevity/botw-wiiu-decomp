// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowArrowShoot.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BowArrowShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a98u, 0x10487a9cu, 0x10027574u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x10027564u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10027544u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10027534u>>(type);
}

void BowArrowShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x03261774u, this);
    u8 val_1 = detail::readField<u8>(this, 0xb);
    detail::writeField<u8>(this, 0xb, static_cast<u8>((val_1 & 0xfffffffbu)));
}

void BowArrowShoot::calc_() {
    botw::abi::call<void>(0x03261828u, this);
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x021225c4, &BowArrowShoot::enter_);
BOTW_EXPORT(0x021225fc, &BowArrowShoot::calc_);
BOTW_EXPORT(0x02122bec, &BowArrowShoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02122560, &constructActionWithPad<BowArrowShoot, 0x100275c4u, 0x03261350u, 0x7cu>);

} // namespace uking::action
