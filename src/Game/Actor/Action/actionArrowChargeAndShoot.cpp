// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArrowChargeAndShoot.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ArrowChargeAndShoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b3a8u, 0x1048b3acu, 0x100cc874u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1b4u, 0x1048b1b8u, 0x100cc864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cc854u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cc844u>>(type);
}

void ArrowChargeAndShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0289849cu, this, params);
}
void ArrowChargeAndShoot::calc_() { botw::abi::tail_call<void>(0x02898520u, this); }

void ArrowChargeAndShoot::loadParams_() {
    botw::abi::call<void>(0x028986c0u, this);
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

BOTW_EXPORT(0x024e540c, &ArrowChargeAndShoot::loadParams_);
BOTW_EXPORT(0x024e532c, &ArrowChargeAndShoot::enter_);
BOTW_EXPORT(0x024e5330, &ArrowChargeAndShoot::calc_);
BOTW_EXPORT(0x024e52d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024e5628, &ArrowChargeAndShoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024e5264,
            &constructActionWithPad<ArrowChargeAndShoot, 0x100cc8a0u, 0x02898410u, 0x1cu>);

} // namespace uking::action
