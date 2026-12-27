// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonWeaponNearAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool GanonWeaponNearAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f3cu, 0x10488f40u, 0x10061040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10060fc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10060fb8u>>(type);
}

bool GanonWeaponNearAttack::init_(sead::Heap* heap) { return true; }

void GanonWeaponNearAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAtkMinPower_s, "AtkMinPower");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mAttackCancelDist_s, "AttackCancelDist");
    getStaticParam(&mAttackCancelAng_s, "AttackCancelAng");
    getStaticParam(&mBattleNodeOffsetLR_s, "BattleNodeOffsetLR");
    getStaticParam(&mBattleNodeOffsetUD_s, "BattleNodeOffsetUD");
    getStaticParam(&mIsGuardPierce_s, "IsGuardPierce");
    getStaticParam(&mIsGuardBreak_s, "IsGuardBreak");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool GanonWeaponNearAttack::isFinished() const {
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    u8 val_2 = detail::readField<u8>(this, 0xb);
    if ((val_2 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

void GanonWeaponNearAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
    u32 val_1 = detail::readField<u32>(this, 0x44);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
    mFlags.set(Flag_Changeable);
    auto* gval_3 = detail::readGlobalPtr(0x10488f34u);
    if (gval_3 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u8>(this, 0x53, static_cast<u8>(0u));
            detail::writeField<u8>(this, 0x50, static_cast<u8>(1u));
            detail::writeField<u8>(this, 0x51, static_cast<u8>(0u));
            detail::writeField<u8>(this, 0x52, static_cast<u8>(0u));
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_4 == 0) {
            detail::writeField<u8>(this, 0x53, static_cast<u8>(0u));
            detail::writeField<u8>(this, 0x50, static_cast<u8>(1u));
            detail::writeField<u8>(this, 0x51, static_cast<u8>(0u));
            detail::writeField<u8>(this, 0x52, static_cast<u8>(0u));
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u8>(this, 0x53, static_cast<u8>(0u));
            detail::writeField<u8>(this, 0x50, static_cast<u8>(1u));
            detail::writeField<u8>(this, 0x51, static_cast<u8>(0u));
            detail::writeField<u8>(this, 0x52, static_cast<u8>(0u));
            return;
        }
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4, static_cast<u32>((val_5 | 0x200u)));
        detail::writeField<u8>(this, 0x53, static_cast<u8>(0u));
        detail::writeField<u8>(this, 0x50, static_cast<u8>(1u));
        detail::writeField<u8>(this, 0x51, static_cast<u8>(0u));
        detail::writeField<u8>(this, 0x52, static_cast<u8>(0u));
        return;
    } else {
        detail::writeGlobal<u32>(0x10488f34u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10488f38u, static_cast<u32>(0x10061090u));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u8>(this, 0x53, static_cast<u8>(0u));
            detail::writeField<u8>(this, 0x50, static_cast<u8>(1u));
            detail::writeField<u8>(this, 0x51, static_cast<u8>(0u));
            detail::writeField<u8>(this, 0x52, static_cast<u8>(0u));
            return;
        }
        u32 res_6 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_6 == 0) {
            detail::writeField<u8>(this, 0x53, static_cast<u8>(0u));
            detail::writeField<u8>(this, 0x50, static_cast<u8>(1u));
            detail::writeField<u8>(this, 0x51, static_cast<u8>(0u));
            detail::writeField<u8>(this, 0x52, static_cast<u8>(0u));
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u8>(this, 0x53, static_cast<u8>(0u));
            detail::writeField<u8>(this, 0x50, static_cast<u8>(1u));
            detail::writeField<u8>(this, 0x51, static_cast<u8>(0u));
            detail::writeField<u8>(this, 0x52, static_cast<u8>(0u));
            return;
        }
        u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4, static_cast<u32>((val_7 | 0x200u)));
        detail::writeField<u8>(this, 0x53, static_cast<u8>(0u));
        detail::writeField<u8>(this, 0x50, static_cast<u8>(1u));
        detail::writeField<u8>(this, 0x51, static_cast<u8>(0u));
        detail::writeField<u8>(this, 0x52, static_cast<u8>(0u));
        return;
    }
}

void GanonWeaponNearAttack::calc_() {
    void* actor = detail::ptrOf(mActor);
    const f32 avoid_bias = detail::readGlobal<f32>(0x100610b4u);
    const f32 side_dist =
        static_cast<f32>(static_cast<f32>(*detail::ptrOf(mJustAvoidSideDist_s)) + avoid_bias);
    const f32 back_dist =
        static_cast<f32>(static_cast<f32>(*detail::ptrOf(mJustAvoidBackDist_s)) + avoid_bias);
    const f32 avoid_angle = *detail::ptrOf(mJustAvoidAngle_s);
    botw::abi::call<void>(0x0294ffa8u, actor, 0u, side_dist, back_dist, avoid_angle);
    botw::abi::call<void>(0x0294c4d4u, actor, detail::ptrOf(mTargetPos_d), 1u, 1u);
    botw::abi::call<void>(0x02950aa0u, actor, 0u,
                          static_cast<f32>(*detail::ptrOf(mBattleNodeOffsetLR_s)));
    botw::abi::call<void>(0x02950ad8u, actor, 0u,
                          static_cast<f32>(*detail::ptrOf(mBattleNodeOffsetUD_s)));

    if (void* phys = botw::abi::call<void*>(0x037966a8u, actor)) {
        botw::abi::call<void>(0x0344ae90u, phys, detail::fieldPtr(phys, 0x40));
        botw::abi::call<void>(0x0344afc8u, phys, detail::globalPtr(0x10549dd0u));
    }

    botw::GuestLocal<sead::SafeString> str_buf(sead::SafeString::fromGuestAddr(0x10263a00u));
    if (botw::abi::call<u32>(0x02953430u, actor, str_buf.ptr(), 0u, 0u) != 0u ||
        botw::abi::call<u32>(0x02953498u, actor, 0x51u, str_buf.ptr(), 0u, 0u) != 0u) {
        botw::abi::call<void>(0x0224c850u, this, str_buf.ptr());
        detail::writeField<u8>(this, 0x50, 0u);
        detail::writeField<u8>(this, 0x51, 0u);
    } else if (botw::abi::call<u32>(0x02953484u, actor, str_buf.ptr(), 0u, 0u) != 0u) {
        botw::abi::call<void>(0x0224c9d8u, this, str_buf.ptr());
        if (detail::readField<u8>(this, 0x51) == 0u) {
            detail::writeField<u8>(this, 0x52, 1u);
        }
    }

    bool call_reset = false;
    if (detail::readField<u8>(this, 0x53) != 0u) {
        call_reset = botw::abi::call<u32>(0x02953444u, actor, 0x12u, 0u, 0u, 0u) != 0u;
    } else if (botw::abi::call<u32>(0x029534d8u, actor, 0x12u, 0u, 0u, 0u) != 0u) {
        detail::writeField<u8>(this, 0x53, 1u);
        call_reset = botw::abi::call<u32>(0x02953444u, actor, 0x12u, 0u, 0u, 0u) != 0u;
    }
    if (call_reset) {
        botw::abi::call<void>(0x0294c588u, actor);
        const f32 reset_offset = detail::readGlobal<f32>(0x100610b8u);
        botw::abi::call<void>(0x02950aa0u, actor, 0u, reset_offset);
        botw::abi::call<void>(0x02950ad8u, actor, 0u, reset_offset);
    }

    if (detail::readField<u8>(this, 0x51) == 0u) {
        const u8 res = static_cast<u8>(botw::abi::call<u32>(0x02c19940u, actor));
        detail::writeField<u8>(this, 0x51, res);
        if (detail::readField<u8>(this, 0x50) != 0u) {
            const u8 res2 = static_cast<u8>(botw::abi::call<u32>(0x0224cb44u, this));
            detail::writeField<u8>(this, 0x52, res2);
        }
    }

    if ((botw::abi::call<u32>(0x02b62630u) != 0u || detail::readField<u8>(this, 0x52) != 0u) &&
        botw::abi::call<u32>(0x029534d8u, actor, 2u, 0u, 0u, 0u) != 0u) {
        setFinished();
    }
    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
        setFinished();
    }
}

BOTW_EXPORT(0x0223abfc, &GanonWeaponNearAttack::isFinished);
BOTW_EXPORT(0x0224c71c, &GanonWeaponNearAttack::enter_);
BOTW_EXPORT(0x0224cc90, &GanonWeaponNearAttack::calc_);
BOTW_EXPORT(0x0224db18, &GanonWeaponNearAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0224c6c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0224c714, &GanonWeaponNearAttack::init_);
BOTW_EXPORT(0x0224d174, &GanonWeaponNearAttack::loadParams_);

} // namespace uking::action
