// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEmitChmFieldFromWeapon.h"

namespace uking::action {

bool ForkEmitChmFieldFromWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a6cu, 0x10488a70u, 0x100513d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888d4u, 0x104888d8u, 0x100513c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888ccu, 0x104888d0u, 0x100513b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100513a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10051398u>>(type);
}

bool ForkEmitChmFieldFromWeapon::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0222654cu, this, heap);
}
void ForkEmitChmFieldFromWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02226550u, this, params);
}
void ForkEmitChmFieldFromWeapon::calc_() { botw::abi::tail_call<void>(0x022265a0u, this); }
void ForkEmitChmFieldFromWeapon::leave_() { botw::abi::tail_call<void>(0x02226640u, this); }

void ForkEmitChmFieldFromWeapon::loadParams_() {
    botw::abi::call<void>(0x02226644u, this);
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
}

BOTW_EXPORT(0x021ff50c, &ForkEmitChmFieldFromWeapon::loadParams_);
BOTW_EXPORT(0x021ff4fc, &ForkEmitChmFieldFromWeapon::init_);
BOTW_EXPORT(0x021ff500, &ForkEmitChmFieldFromWeapon::enter_);
BOTW_EXPORT(0x021ff504, &ForkEmitChmFieldFromWeapon::calc_);
BOTW_EXPORT(0x021ff508, &ForkEmitChmFieldFromWeapon::leave_);
BOTW_EXPORT(0x021ff4a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022264f8u>);
BOTW_EXPORT(0x021ffa90, &ForkEmitChmFieldFromWeapon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
