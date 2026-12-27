// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGuidedMove.h"

#include <array>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

f32 invSqrtGuided(f32 x, u32 half_addr, u32 three_addr) {
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 est_f = static_cast<f32>(est);
    const f32 half_est = est_f * detail::readGlobal<f32>(half_addr);
    return -std::fmaf(est_f * est_f, x, -detail::readGlobal<f32>(three_addr)) * half_est;
}

u32 lookupGuidedAtanIdx(f32 ratio) { return botw::abi::call<u32>(0x030ab9a0u, ratio); }

u32 calcGuidedAtan2Idx(f32 x, f32 z, f32 zero_f) {
    if (z == zero_f && x == zero_f)
        return 0u;
    if (!(z < zero_f)) {
        if (!(x < zero_f)) {
            if (!(z < x))
                return lookupGuidedAtanIdx(x / z);
            return 0x40000000u - lookupGuidedAtanIdx(z / x);
        }
        if (!(z < -x))
            return 0u - lookupGuidedAtanIdx(-(x / z));
        return 0xc0000000u + lookupGuidedAtanIdx(-(z / x));
    }
    if (!(x < zero_f)) {
        if (!(-z < x))
            return 0x80000000u - lookupGuidedAtanIdx(-(x / z));
        return 0x40000000u + lookupGuidedAtanIdx(-(z / x));
    }
    if (!(z > x))
        return 0x80000000u + lookupGuidedAtanIdx(x / z);
    return 0xc0000000u - lookupGuidedAtanIdx(z / x);
}

} // namespace

void PlayerGuidedMove::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    f32 stick = detail::readField<f32>(detail::ptrOf(mStickValue_d), 0);
    const f32 min_stick = detail::readGlobal<f32>(0x101ccd98u);
    if (stick < min_stick)
        stick = detail::readGlobal<f32>(0x101ccd98u);
    mStickClampMin = stick;
    mStickSpeed = stick;

    const f32 dir_x = static_cast<f32>(mTargetDir.x);
    const f32 dir_y = static_cast<f32>(mTargetDir.y);
    const f32 dir_z = static_cast<f32>(mTargetDir.z);
    const f32 zero_f = detail::readGlobal<f32>(0x101ccd9cu);
    const u32 target_yaw = calcGuidedAtan2Idx(dir_x, dir_z, zero_f);

    botw::GuestLocal<std::array<be<u32>, 4>> cur_rot{};
    void* actor = detail::ptrOf(mActor);
    void* const as_ctrl_first = detail::readPtr(actor, 0x394);
    botw::abi::call<void>(0x02d5a5d8u, actor, cur_rot.ptr());

    const u32 ang_mask = detail::readGlobal<u32>(0x1031c9f4u);
    botw::GuestLocal<be<u32>> yaw_diff((target_yaw - static_cast<u32>((*cur_rot)[0])) & ang_mask);
    const s32 signed_ang = botw::abi::call<s32>(0x037cd5acu, yaw_diff.ptr());
    const f32 deg_scale = detail::readGlobal<f32>(0x1058039cu);
    const f32 turn_deg = static_cast<f32>(static_cast<f64>(signed_ang)) * deg_scale;
    botw::abi::call<void>(0x03713060u, as_ctrl_first, 6u, 0u, turn_deg);

    actor = detail::ptrOf(mActor);
    botw::abi::call<void>(0x037130a8u, detail::readPtr(actor, 0x394), 0u, 1u, 0u,
                          static_cast<f32>(mStickClampMin));

    actor = detail::ptrOf(mActor);
    botw::abi::call<void>(0x02d5a5d8u, actor, cur_rot.ptr());
    *yaw_diff = (target_yaw - static_cast<u32>((*cur_rot)[0])) & ang_mask;
    const s32 signed_ang2 = botw::abi::call<s32>(0x037cd5acu, yaw_diff.ptr());
    const f32 turn_deg2 = static_cast<f32>(static_cast<f64>(signed_ang2)) * deg_scale;
    botw::abi::call<void>(0x0370f05cu, detail::readPtr(actor, 0x394), 6u, 0u, 0u, turn_deg2);

    actor = detail::ptrOf(mActor);
    f32 front_x = detail::readField<f32>(actor, 0x1570);
    f32 front_y = detail::readField<f32>(actor, 0x1580);
    f32 front_z = detail::readField<f32>(actor, 0x1590);
    const f32 front_sq =
        std::fmaf(front_z, front_z, std::fmaf(front_x, front_x, front_y * front_y));
    if (front_sq > zero_f) {
        const f32 inv_front = invSqrtGuided(front_sq, 0x101ccda8u, 0x101ccdacu);
        front_x *= inv_front;
        front_y *= inv_front;
        front_z *= inv_front;
    }

    const f32 sq_xz = std::fmaf(dir_x, dir_x, dir_z * dir_z);
    const f32 inv_xz = (sq_xz > zero_f) ? invSqrtGuided(sq_xz, 0x101ccda8u, 0x101ccdacu) : zero_f;
    const f32 dist = inv_xz * sq_xz;
    const f32 force_turn_dist = detail::readField<f32>(detail::ptrOf(mForceTurnDist_s), 0);

    if (dist < force_turn_dist ||
        std::fmaf(dir_z, front_z, dir_x * front_x + dir_y * front_y) < zero_f) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x25c, detail::readGlobal<u32>(0x10549dd0u));
        detail::writeField<u32>(actor, 0x260, detail::readGlobal<u32>(0x10549dd4u));
        detail::writeField<u32>(actor, 0x264, detail::readGlobal<u32>(0x10549dd8u));
    }

    detail::writeField<u32>(this, 0x28, detail::readGlobal<u32>(0x101ccd94u));
    mField2c = 0u;
    actor = detail::ptrOf(mActor);
    detail::writeField<u8>(actor, 0x12a8, 0u);

    const u32 c_db0_bits = detail::readGlobal<u32>(0x101ccdb0u);
    const u32 c_db4_bits = detail::readGlobal<u32>(0x101ccdb4u);
    const u32 zero_bits = detail::readGlobal<u32>(0x101ccd9cu);
    const f32 c_db0 = detail::readGlobal<f32>(0x101ccdb0u);
    const f32 c_db4 = detail::readGlobal<f32>(0x101ccdb4u);

    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x12fc, c_db0_bits);
    detail::writeField<u32>(actor, 0x1300, c_db0_bits);
    detail::writeField<u32>(actor, 0x1304, c_db4_bits);

    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x130c, zero_bits);
    detail::writeField<u32>(actor, 0x1308, zero_bits);
    detail::writeField<u32>(actor, 0x1310, c_db4_bits);

    actor = detail::ptrOf(mActor);
    const f32 target_len = botw::abi::call<f32>(0x03c6fcf0u, &mTargetDir);
    const f32 val_1314 = (target_len / detail::readGlobal<f32>(0x101ccdb8u)) + c_db0;
    detail::writeField<f32>(actor, 0x1314, val_1314);
    detail::writeField<f32>(actor, 0x1318, val_1314);
    detail::writeField<u32>(actor, 0x131c, c_db4_bits);

    if (detail::vcallAt<bool>(detail::ptrOf(mActor), 0xe8, 0x58c)) {
        actor = detail::ptrOf(mActor);
        botw::abi::call<void>(0x03713060u, detail::readPtr(actor, 0x394), 10u, 0u, zero_f);
        actor = detail::ptrOf(mActor);
        botw::abi::call<void>(0x03713060u, detail::readPtr(actor, 0x394), 9u, 0u,
                              detail::readGlobal<f32>(0x101ccdbcu));
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                              botw::global_ptr_at<u8, 0x101ccdc0u>(), 1u, c_db4);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x00400000u);
        void* const phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        if (phys != nullptr) {
            botw::GuestLocal<be<u32>> p1(4u);
            botw::abi::call<void>(0x0344ba94u, phys, p1.ptr());
            botw::GuestLocal<be<u32>> p2(3u);
            botw::abi::call<void>(0x0344a898u, phys, p2.ptr());
        }
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 1u);
    } else {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                              botw::global_ptr_at<u8, 0x101ccdd0u>(), 1u, c_db4);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 0u);
    }
}

void PlayerGuidedMove::loadParams_() {
    getStaticParam(&mDecSpdDist_s, "DecSpdDist");
    getDynamicParam(&mStickValue_d, "StickValue");
    getStaticParam(&mForceTurnDist_s, "ForceTurnDist");
}

bool PlayerGuidedMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe44u, 0x10490eb8u, 0x101ccd80u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ccd70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ccd60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ccd50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ccd40u>>(type);
}

bool PlayerGuidedMove::isChangeable() const { return false; }

void PlayerGuidedMove::leave_() {}

BOTW_EXPORT(0x02c7f47c, &PlayerGuidedMove::enter_);
BOTW_EXPORT(0x02c81090, &PlayerGuidedMove::loadParams_);

BOTW_EXPORT(0x02c816b4, &PlayerGuidedMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c817f4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c81848, &PlayerGuidedMove::isChangeable);
BOTW_EXPORT(0x02c81850, &PlayerGuidedMove::leave_);

} // namespace uking::action
