// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTeleportTargetFrontInAir.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

void TeleportTargetFrontInAir::calc_() {
    const f32 dist_threshold = detail::readGlobal<f32>(0x100b0d30u);
    const f32 timer_threshold = detail::readGlobal<f32>(0x100b0d2cu);
    const u32 timer_init_a_bits = detail::readGlobal<u32>(0x100b0d28u);
    const u32 timer_init_b_bits = detail::readGlobal<u32>(0x100b0d24u);
    const u32 state = detail::readField<u32>(this, 0x34);

    if (state == 0u) {
        botw::abi::call<void>(0x02423080u, this);
        detail::writeField<u32>(this, 0x34, 1u);
        return;
    }

    if (state == 1u) {
        if (botw::abi::call<u32>(0x024230d8u, this) != 0u) {
            detail::writeField<u32>(this, 0x34, 5u);
            botw::abi::call<void>(0x024231d4u, this);
            setFailed();
            return;
        }
        botw::abi::call<void>(0x02423080u, this);
        if (botw::abi::call<u32>(0x02423280u, this, detail::fieldPtr(this, 0x38)) != 0u) {
            detail::writeField<u32>(this, 0x44, timer_init_a_bits);
            detail::writeField<u32>(this, 0x4c, timer_init_b_bits);
            detail::writeField<u32>(this, 0x34, 2u);
            detail::writeField<u32>(this, 0x48, timer_init_a_bits);
        }
        return;
    }

    if (state == 2u) {
        botw::abi::call<void>(0x024235e8u, this, detail::fieldPtr(this, 0x38));
        botw::abi::call<void>(0x02423628u, this);
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x44));
        const auto* av = actor::actorView(mActor);
        botw::GuestLocal<sead::Vector3f> actor_pos;
        detail::writeField<u32>(actor_pos.ptr(), 0x0, detail::readField<u32>(av, 0x204));
        detail::writeField<u32>(actor_pos.ptr(), 0x4, detail::readField<u32>(av, 0x214));
        detail::writeField<u32>(actor_pos.ptr(), 0x8, detail::readField<u32>(av, 0x224));
        const f32 dist =
            botw::abi::call<f32>(0x03c6fd44u, detail::fieldPtr(this, 0x38), actor_pos.ptr());
        if (!(dist > dist_threshold) || !(detail::readField<f32>(this, 0x44) > timer_threshold)) {
            const auto* cur_av = actor::actorView(mActor);
            detail::writeField<u32>(this, 0x38, detail::readField<u32>(cur_av, 0x204));
            const f32 actor_y = detail::readField<f32>(cur_av, 0x214);
            detail::writeField<f32>(this, 0x3c, actor_y);
            detail::writeField<u32>(this, 0x40, detail::readField<u32>(cur_av, 0x224));
            const f32 height_offset = static_cast<f32>(*detail::ptrOf(mHeightOffset_s));
            detail::writeField<u32>(this, 0x4c, timer_init_b_bits);
            detail::writeField<u32>(this, 0x44, timer_init_a_bits);
            detail::writeField<u32>(this, 0x48, timer_init_a_bits);
            detail::writeField<f32>(this, 0x3c, actor_y + height_offset);
            detail::writeField<u32>(this, 0x34, 3u);
        }
        return;
    }

    if (state == 3u) {
        botw::abi::call<void>(0x024235e8u, this, detail::fieldPtr(this, 0x38));
        botw::abi::call<void>(0x02423628u, this);
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x44));
        const auto* av = actor::actorView(mActor);
        botw::GuestLocal<sead::Vector3f> actor_pos;
        detail::writeField<u32>(actor_pos.ptr(), 0x0, detail::readField<u32>(av, 0x204));
        detail::writeField<u32>(actor_pos.ptr(), 0x4, detail::readField<u32>(av, 0x214));
        detail::writeField<u32>(actor_pos.ptr(), 0x8, detail::readField<u32>(av, 0x224));
        const f32 dist =
            botw::abi::call<f32>(0x03c6fd44u, detail::fieldPtr(this, 0x38), actor_pos.ptr());
        if (!(dist > dist_threshold) || !(detail::readField<f32>(this, 0x44) > timer_threshold)) {
            detail::writeField<u32>(this, 0x34, 4u);
        }
        return;
    }

    if (state == 4u) {
        botw::abi::call<void>(0x02b741a4u, detail::ptrOf(mActor),
                              detail::readGlobal<f32>(0x100b0d14u));
        botw::abi::call<void>(0x02423628u, this);
        setFinished();
    }
}

bool TeleportTargetFrontInAir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048abe0u, 0x1048abdcu, 0x100b0d04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b0cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b0ce4u>>(type);
}

bool TeleportTargetFrontInAir::init_(sead::Heap* heap) { return true; }

void TeleportTargetFrontInAir::loadParams_() {
    getStaticParam(&mDistMin_s, "DistMin");
    getStaticParam(&mDistMax_s, "DistMax");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getStaticParam(&mTerritoryArea_s, "TerritoryArea");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
}

void TeleportTargetFrontInAir::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02b62e68u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x28), 0u, 0u);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x3b0);
    if (val_1 == 0) {
        detail::writeField<u32>(this, 0x34, static_cast<u32>(0u));
        void* ptr_2 = detail::fieldPtr(detail::globalPtr(0x10550000u), -0x6230);
        f32 fval_3 = detail::readField<f32>(ptr_2, 0x0);
        detail::writeField<f32>(this, 0x38, fval_3);
        f32 fval_4 = detail::readField<f32>(ptr_2, 0x4);
        detail::writeField<f32>(this, 0x3c, fval_4);
        f32 fval_5 = detail::readField<f32>(ptr_2, 0x8);
        detail::writeField<f32>(this, 0x40, fval_5);
        u32 res_6 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
        if (res_6 != 0) {
            return;
        }
        u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
        if (val_7 != 0) {
            return;
        }
        detail::writeField<u32>(this, 0x34, static_cast<u32>(4u));
        detail::setFailed(this);
        return;
    } else {
        u16 val_8 = detail::readField<u16>(detail::globalPtr(val_1), 0x26);
        detail::writeField<u16>(detail::globalPtr(val_1), 0x26, static_cast<u16>((val_8 | 1u)));
        detail::writeField<u32>(this, 0x34, static_cast<u32>(0u));
        void* ptr_9 = detail::fieldPtr(detail::globalPtr(0x10550000u), -0x6230);
        f32 fval_10 = detail::readField<f32>(ptr_9, 0x0);
        detail::writeField<f32>(this, 0x38, fval_10);
        f32 fval_11 = detail::readField<f32>(ptr_9, 0x4);
        detail::writeField<f32>(this, 0x3c, fval_11);
        f32 fval_12 = detail::readField<f32>(ptr_9, 0x8);
        detail::writeField<f32>(this, 0x40, fval_12);
        u32 res_13 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
        if (res_13 != 0) {
            return;
        }
        u32 val_14 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
        if (val_14 != 0) {
            return;
        }
        detail::writeField<u32>(this, 0x34, static_cast<u32>(4u));
        detail::setFailed(this);
        return;
    }
}

void TeleportTargetFrontInAir::leave_() {
    botw::abi::call<void>(0x02b63234u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x28), 0u);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x3b0);
    if (val_1 == 0) {
        return;
    }
    u16 val_2 = detail::readField<u16>(detail::globalPtr(val_1), 0x26);
    detail::writeField<u16>(detail::globalPtr(val_1), 0x26,
                            static_cast<u16>((val_2 & 0xfffffffeu)));
}

BOTW_EXPORT(0x02422fd0, &TeleportTargetFrontInAir::enter_);
BOTW_EXPORT(0x0242376c, &TeleportTargetFrontInAir::calc_);
BOTW_EXPORT(0x02423b30, &TeleportTargetFrontInAir::leave_);
BOTW_EXPORT(0x02423d8c, &TeleportTargetFrontInAir::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02422f74, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02422fc8, &TeleportTargetFrontInAir::init_);
BOTW_EXPORT(0x02423b84, &TeleportTargetFrontInAir::loadParams_);

} // namespace uking::action
