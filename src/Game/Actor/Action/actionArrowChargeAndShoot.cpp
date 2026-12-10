// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArrowChargeAndShoot.h"

#include "Game/Actor/Action/actionCommon.h"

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

bool ArrowChargeAndShoot::isChangeable() const {
    void* ptr_1 = detail::readPtr(this, 0x28);
    u8 val_2 = detail::readField<u8>(ptr_1, 0x0);
    if (val_2 != 0) {
        return false;
    }
    u32 res_3 = detail::vcallAt<u32>(this, 0xc, 0xd4);
    u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_3), 0xc, 0x34);
    if (res_4 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    void* ptr_5 = detail::readPtr(this, 0x24);
    u8 val_6 = detail::readField<u8>(ptr_5, 0x0);
    if (val_6 == 0) {
        return ((0u & 0xffu)) != 0;
    } else {
        u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(res_3), 0xc, 0x2c);
        if (res_7 != 0) {
            return ((1u & 0xffu)) != 0;
        }
        u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(res_3), 0xc, 0x24);
        if (res_8 != 0) {
            return ((1u & 0xffu)) != 0;
        }
        return ((0u & 0xffu)) != 0;
    }
}

BOTW_EXPORT(0x024e5524, &ArrowChargeAndShoot::isChangeable);
BOTW_EXPORT(0x024e540c, &ArrowChargeAndShoot::loadParams_);
BOTW_EXPORT(0x024e532c, &ArrowChargeAndShoot::enter_);
BOTW_EXPORT(0x024e5330, &ArrowChargeAndShoot::calc_);
BOTW_EXPORT(0x024e52d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024e5628, &ArrowChargeAndShoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024e5264,
            &constructActionWithPad<ArrowChargeAndShoot, 0x100cc8a0u, 0x02898410u, 0x1cu>);

} // namespace uking::action
