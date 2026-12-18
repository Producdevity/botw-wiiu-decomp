// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalMoveStraightTimed.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "math/seadVector.h"

namespace uking::action {

void AnimalMoveStraightTimed::calc_() {
    botw::abi::call<void>(0x037924b4u, &mTimer);
    if (!(static_cast<f32>(mTimer) > 1.1920928955078125e-07f))
        detail::setFinished(this);

    void* animal_ctrl = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424);
    void* actor = detail::ptrOf(mActor);
    void* as_list = detail::readPtr(actor, 0x394);
    void* motion_acc = botw::abi::call<void*>(0x037966a8u, actor);
    void* animal_unit = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);

    if (animal_ctrl == nullptr || as_list == nullptr || motion_acc == nullptr ||
        animal_unit == nullptr) {
        detail::setFailed(this);
        return;
    }

    if (detail::readBool(*detail::ptrOf(mIsFinishOnLOSCheckFail_s))) {
        botw::GuestLocal<sead::Vector3f> fwd{};
        fwd->x = detail::readField<f32>(motion_acc, 0x34);
        fwd->y = detail::readField<f32>(motion_acc, 0x38);
        fwd->z = detail::readField<f32>(motion_acc, 0x3c);

        u32 gear = detail::readField<u8>(animal_ctrl, 0x0f);
        const s32 gear_type = static_cast<s32>(detail::readField<u8>(animal_ctrl, 0x0e));
        if (gear == 0u)
            gear = detail::readField<u8>(animal_ctrl, 0x0d);

        void* speed_tbl = (gear != 0u) ? detail::readPtr(animal_ctrl, 0xf4) : nullptr;
        f32 base_speed = 0.0f;
        if (speed_tbl == nullptr) {
            base_speed = detail::readGlobal<f32>(0x1054d580u);
        } else {
            const s32 max_type = detail::readField<s32>(animal_ctrl, 0xf8);
            const s32 idx = (gear_type < max_type) ? gear_type : 0;
            base_speed =
                detail::readField<f32>(speed_tbl, idx * 32 + static_cast<s32>(gear * 8u) - 4);
        }

        const f32 speed_scale = detail::readField<f32>(animal_ctrl, 0xec);
        const f32 step_dist =
            (static_cast<f32>(*detail::ptrOf(mLOSCheckTimeAhead_s)) * (base_speed * speed_scale)) /
            30.0f;
        void* cur_actor = detail::ptrOf(mActor);
        fwd->x = static_cast<f32>(fwd->x) * step_dist + detail::readField<f32>(cur_actor, 0x204);
        fwd->y = static_cast<f32>(fwd->y) * step_dist + detail::readField<f32>(cur_actor, 0x214);
        fwd->z = static_cast<f32>(fwd->z) * step_dist + detail::readField<f32>(cur_actor, 0x224);

        botw::GuestLocal<sead::Vector3f> start_pos{};
        start_pos->x = detail::readField<f32>(cur_actor, 0x204);
        start_pos->y = detail::readField<f32>(cur_actor, 0x214);
        start_pos->z = detail::readField<f32>(cur_actor, 0x224);
        botw::GuestLocal<sead::Vector3f> hit_out{};
        if (botw::abi::call<u32>(0x02b683c4u, cur_actor, start_pos.ptr(), fwd.ptr(), hit_out.ptr(),
                                 -1, 0.0f, -1.0f) == 0u) {
            detail::setFinished(this);
        }
    }

    botw::abi::call<void>(0x03309c1cu, animal_ctrl, as_list, motion_acc);

    s32 gear = static_cast<s32>(detail::readField<u8>(animal_ctrl, 0x0f));
    if (gear == 0)
        gear = static_cast<s32>(detail::readField<u8>(animal_ctrl, 0x0d));
    if (gear <= 0)
        gear = 1;

    const s32 use_type = static_cast<s32>(*detail::ptrOf(mUseGearType_s));
    void* speed_tbl = detail::readPtr(animal_ctrl, 0xf4);
    f32 base_speed = 0.0f;
    if (speed_tbl == nullptr) {
        base_speed = detail::readGlobal<f32>(0x1054d580u);
    } else {
        const s32 max_type = detail::readField<s32>(animal_ctrl, 0xf8);
        const s32 idx = (use_type < max_type) ? use_type : 0;
        base_speed = detail::readField<f32>(speed_tbl, idx * 32 + gear * 8 - 4);
    }

    const f32 move_speed = base_speed * detail::readField<f32>(animal_ctrl, 0xec);
    void* unit_sub = detail::readPtr(detail::readPtr(animal_unit, 0x04), 0x78);
    const f32 max_unit_speed = detail::readField<f32>(unit_sub, 0x08);
    constexpr f32 kFltMax = 3.4028234663852886e+38f;

    if (!(move_speed < max_unit_speed)) {
        f32 clamped = move_speed;
        if (kFltMax < std::fabs(clamped))
            clamped = 1000000.0f;
        void* lock_obj = detail::fieldPtr(animal_unit, 0x198);
        botw::abi::call<void>(0x030bb668u, lock_obj);
        detail::writeField<f32>(animal_unit, 0x274, clamped);
        detail::writeField<u32>(animal_unit, 0x1d4,
                                detail::readField<u32>(animal_unit, 0x1d4) | 0x800u);
        botw::abi::call<void>(0x030bb69cu, lock_obj);
    }

    if (!(kFltMax < std::fabs(move_speed)) && move_speed == move_speed && !(move_speed < 0.0f)) {
        void* lock_obj = detail::fieldPtr(animal_unit, 0x198);
        botw::abi::call<void>(0x030bb668u, lock_obj);
        detail::writeField<f32>(animal_unit, 0x270, move_speed);
        detail::writeField<u32>(animal_unit, 0x1d4,
                                detail::readField<u32>(animal_unit, 0x1d4) | 0x400u);
        botw::abi::call<void>(0x030bb69cu, lock_obj);
    }

    f32 dir_x = detail::readGlobal<f32>(0x10549dd0u);
    f32 dir_y = detail::readGlobal<f32>(0x10549dd4u);
    f32 dir_z = detail::readGlobal<f32>(0x10549dd8u);
    if (detail::readBool(*detail::ptrOf(mUseDesiredMoveDir_s))) {
        dir_x = detail::readField<f32>(animal_ctrl, 0xd0);
        dir_y = detail::readField<f32>(animal_ctrl, 0xd4);
        dir_z = detail::readField<f32>(animal_ctrl, 0xd8);
    }
    if (dir_x == 0.0f && dir_y == 0.0f && dir_z == 0.0f) {
        dir_x = detail::readField<f32>(motion_acc, 0x34);
        dir_y = detail::readField<f32>(motion_acc, 0x38);
        dir_z = detail::readField<f32>(motion_acc, 0x3c);
    }

    botw::GuestLocal<sead::Vector3f> vel{};
    vel->x = dir_x * move_speed;
    vel->y = dir_y * move_speed;
    vel->z = dir_z * move_speed;
    botw::abi::call<void>(0x03467924u, animal_unit, vel.ptr());

    botw::GuestLocal<be<s32>> gear_type_local{};
    botw::GuestLocal<be<s32>> gear_val_local{};
    *gear_type_local = static_cast<s32>(*detail::ptrOf(mUseGearType_s));
    *gear_val_local = gear;
    botw::abi::call<void>(0x032e1190u, animal_ctrl, gear_type_local.ptr(), gear_val_local.ptr());
}

bool AnimalMoveStraightTimed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874a8u, 0x104874acu, 0x10017d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10017d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10017d58u>>(type);
}

bool AnimalMoveStraightTimed::init_(sead::Heap* heap) { return true; }

void AnimalMoveStraightTimed::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 frames = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mFramesUntilFinish_s)));
    mTimer = frames;
    mInitTimer = frames;
    mElapsed = -1.0f;
    auto* ctrl = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424);
    if (!ctrl) {
        detail::setFailed(this);
        return;
    }
    const u32 minGear = static_cast<u32>(static_cast<s32>(*detail::ptrOf(mMinUseGear_s)));
    const u32 maxGear = static_cast<u32>(static_cast<s32>(*detail::ptrOf(mMaxUseGear_s)));
    const u32 span = maxGear - minGear;
    auto* rng = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046c948u)));
    const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
    const u32 chosenGear =
        minGear + static_cast<u32>((static_cast<u64>(r) * static_cast<u64>(span)) >> 32);
    botw::GuestLocal<be<s32>> gearType;
    botw::GuestLocal<be<u32>> gearVal;
    *gearType = static_cast<s32>(*detail::ptrOf(mUseGearType_s));
    *gearVal = chosenGear;
    botw::abi::call<void>(0x032e1190u, ctrl, gearType.ptr(), gearVal.ptr());
}

void AnimalMoveStraightTimed::leave_() {
    auto* animal_unit = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (animal_unit)
        botw::abi::call<void>(0x034679dcu, animal_unit);
}

void AnimalMoveStraightTimed::loadParams_() {
    getStaticParam(&mFramesUntilFinish_s, "FramesUntilFinish");
    getStaticParam(&mMinUseGear_s, "MinUseGear");
    getStaticParam(&mMaxUseGear_s, "MaxUseGear");
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mMinGearAtAutoGearDown_s, "MinGearAtAutoGearDown");
    getStaticParam(&mLOSCheckTimeAhead_s, "LOSCheckTimeAhead");
    getStaticParam(&mIsFinishOnLOSCheckFail_s, "IsFinishOnLOSCheckFail");
    getStaticParam(&mUseDesiredMoveDir_s, "UseDesiredMoveDir");
    getStaticParam(&mIsAutoGearDownEnabled_s, "IsAutoGearDownEnabled");
}

BOTW_EXPORT(0x020c7c3c, &AnimalMoveStraightTimed::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020c72fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020c7350, &AnimalMoveStraightTimed::init_);
BOTW_EXPORT(0x020c7358, &AnimalMoveStraightTimed::enter_);
BOTW_EXPORT(0x020c7468, &AnimalMoveStraightTimed::calc_);
BOTW_EXPORT(0x020c79b8, &AnimalMoveStraightTimed::leave_);
BOTW_EXPORT(0x020c79f4, &AnimalMoveStraightTimed::loadParams_);

} // namespace uking::action
