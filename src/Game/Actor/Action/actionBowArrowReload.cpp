// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowArrowReload.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BowArrowReload::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a90u, 0x10487a94u, 0x100273bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x100273acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002738cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002737cu>>(type);
}

void BowArrowReload::calc_() { botw::abi::tail_call<void>(0x03261828u, this); }

void BowArrowReload::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x03261774u, this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02121e88, &BowArrowReload::enter_);
BOTW_EXPORT(0x02121ec0, &BowArrowReload::calc_);
BOTW_EXPORT(0x021223e8, &BowArrowReload::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02121e24, &constructActionWithPad<BowArrowReload, 0x1002740cu, 0x03261350u, 0x7cu>);

} // namespace uking::action
