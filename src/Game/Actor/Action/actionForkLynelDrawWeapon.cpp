// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkLynelDrawWeapon.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkLynelDrawWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c08u, 0x10488c0cu, 0x10055900u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100558f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100558e0u>>(type);
}

bool ForkLynelDrawWeapon::init_(sead::Heap* heap) { return true; }

void ForkLynelDrawWeapon::leave_() {}

void ForkLynelDrawWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx0_s, "WeaponIdx0");
    getStaticParam(&mWeaponIdx1_s, "WeaponIdx1");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mASWeaponIdx_s, "ASWeaponIdx");
    getStaticParam(&mASName_s, "ASName");
}

void ForkLynelDrawWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    if (val_1 == 0) {
        detail::setFailed(this);
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mASWeaponIdx_s), 0x0);
    u32 res_3 = botw::abi::call<u32>(0x0294d734u, detail::ptrOf(mActor), val_2);
    if (res_3 == 0) {
        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mSeqBank_s), 0x0);
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mTargetBone_s), 0x0);
        u32 val_6 = detail::readField<u32>(this, 0x24);
        botw::abi::call<void>(0x037946f0u, this, val_6, 0u, val_5, val_4, -1.0f);
        return;
    }
    u32 res_7 = botw::abi::call<u32>(0x03798bf0u, res_3);
    botw::abi::call<void>(0x0370ee34u, val_1, 0x2cu, res_7);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_8 = detail::readField<u32>(detail::ptrOf(mSeqBank_s), 0x0);
    u32 val_9 = detail::readField<u32>(detail::ptrOf(mTargetBone_s), 0x0);
    u32 val_10 = detail::readField<u32>(this, 0x24);
    botw::abi::call<void>(0x037946f0u, this, val_10, 0u, val_9, val_8, -1.0f);
}

void ForkLynelDrawWeapon::calc_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    if (val_1 == 0) {
        detail::setFailed(this);
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mASWeaponIdx_s), 0x0);
    u32 res_3 = botw::abi::call<u32>(0x0294d734u, detail::ptrOf(mActor), val_2);
    if (res_3 == 0) {
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mSeqBank_s), 0x0);
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mTargetBone_s), 0x0);
        u32 res_6 =
            botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 0x53u, 0u, val_5, val_4);
        if (res_6 == 0) {
            u32 res_9 = botw::abi::call<u32>(0x03794838u, this);
            if (res_9 == 0) {
                return;
            }
            detail::setFinished(this);
            return;
        } else {
            u32 val_10 = detail::readField<u32>(detail::ptrOf(mWeaponIdx0_s), 0x0);
            if (static_cast<s32>(val_10) < 0) {
                u32 val_11 = detail::readField<u32>(detail::ptrOf(mWeaponIdx1_s), 0x0);
                if (static_cast<s32>(val_11) < 0) {
                    u32 res_14 = botw::abi::call<u32>(0x03794838u, this);
                    if (res_14 == 0) {
                        return;
                    }
                    detail::setFinished(this);
                    return;
                } else {
                    botw::abi::call<void>(0x02950b50u, detail::ptrOf(mActor), val_11);
                    u32 res_17 = botw::abi::call<u32>(0x03794838u, this);
                    if (res_17 == 0) {
                        return;
                    }
                    detail::setFinished(this);
                    return;
                }
            } else {
                botw::abi::call<void>(0x02950b50u, detail::ptrOf(mActor), val_10);
                u32 val_18 = detail::readField<u32>(detail::ptrOf(mWeaponIdx1_s), 0x0);
                if (static_cast<s32>(val_18) < 0) {
                    u32 res_21 = botw::abi::call<u32>(0x03794838u, this);
                    if (res_21 == 0) {
                        return;
                    }
                    detail::setFinished(this);
                    return;
                } else {
                    botw::abi::call<void>(0x02950b50u, detail::ptrOf(mActor), val_18);
                    u32 res_24 = botw::abi::call<u32>(0x03794838u, this);
                    if (res_24 == 0) {
                        return;
                    }
                    detail::setFinished(this);
                    return;
                }
            }
        }
    } else {
        u32 res_25 = botw::abi::call<u32>(0x03798bf0u, res_3);
        botw::abi::call<void>(0x0370ee34u, val_1, 0x2cu, res_25);
        u32 val_26 = detail::readField<u32>(detail::ptrOf(mSeqBank_s), 0x0);
        u32 val_27 = detail::readField<u32>(detail::ptrOf(mTargetBone_s), 0x0);
        u32 res_28 =
            botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 0x53u, 0u, val_27, val_26);
        if (res_28 == 0) {
            u32 res_31 = botw::abi::call<u32>(0x03794838u, this);
            if (res_31 == 0) {
                return;
            }
            detail::setFinished(this);
            return;
        } else {
            u32 val_32 = detail::readField<u32>(detail::ptrOf(mWeaponIdx0_s), 0x0);
            if (static_cast<s32>(val_32) < 0) {
                u32 val_33 = detail::readField<u32>(detail::ptrOf(mWeaponIdx1_s), 0x0);
                if (static_cast<s32>(val_33) < 0) {
                    u32 res_36 = botw::abi::call<u32>(0x03794838u, this);
                    if (res_36 == 0) {
                        return;
                    }
                    detail::setFinished(this);
                    return;
                } else {
                    botw::abi::call<void>(0x02950b50u, detail::ptrOf(mActor), val_33);
                    u32 res_39 = botw::abi::call<u32>(0x03794838u, this);
                    if (res_39 == 0) {
                        return;
                    }
                    detail::setFinished(this);
                    return;
                }
            } else {
                botw::abi::call<void>(0x02950b50u, detail::ptrOf(mActor), val_32);
                u32 val_40 = detail::readField<u32>(detail::ptrOf(mWeaponIdx1_s), 0x0);
                if (static_cast<s32>(val_40) < 0) {
                    u32 res_43 = botw::abi::call<u32>(0x03794838u, this);
                    if (res_43 == 0) {
                        return;
                    }
                    detail::setFinished(this);
                    return;
                } else {
                    botw::abi::call<void>(0x02950b50u, detail::ptrOf(mActor), val_40);
                    u32 res_46 = botw::abi::call<u32>(0x03794838u, this);
                    if (res_46 == 0) {
                        return;
                    }
                    detail::setFinished(this);
                    return;
                }
            }
        }
    }
}

BOTW_EXPORT(0x0221214c, &ForkLynelDrawWeapon::enter_);
BOTW_EXPORT(0x02212214, &ForkLynelDrawWeapon::calc_);
BOTW_EXPORT(0x022126e0, &ForkLynelDrawWeapon::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022120f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02212144, &ForkLynelDrawWeapon::init_);
BOTW_EXPORT(0x02212320, &ForkLynelDrawWeapon::leave_);
BOTW_EXPORT(0x02212324, &ForkLynelDrawWeapon::loadParams_);

} // namespace uking::action
