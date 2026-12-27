// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossAvoid.h"

#include <array>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

void SiteBossAvoid::loadParams_() {
    getStaticParam(&mAvoidEndTime_s, "AvoidEndTime");
    getStaticParam(&mAvoidMoveSpeed_s, "AvoidMoveSpeed");
    getDynamicParam(&mAvoidDist_d, "AvoidDist");
    getDynamicParam(&mIsAvoidHorizon_d, "IsAvoidHorizon");
    getDynamicParam(&mIsSlerp_d, "IsSlerp");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAvoidVec_d, "AvoidVec");
    getDynamicParam(&mPlayerPos_d, "PlayerPos");
}

bool SiteBossAvoid::init_(sead::Heap* heap) { return true; }

bool SiteBossAvoid::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6b0u, 0x1048a6acu, 0x100a0080u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a0070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a0060u>>(type);
}

void SiteBossAvoid::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02b7f998u, &mTurnMtx, detail::ptrOf(mActor));

    void* cur_actor = detail::ptrOf(mActor);
    const be<f32> end_time = *detail::ptrOf(mAvoidEndTime_s);
    const be<f32> elapsed_init = botw::global_at<be<f32>, 0x100a0094u>();
    mTimerElapsed = elapsed_init;
    mTimerEnd = end_time;
    mTimer = end_time;

    botw::GuestLocal<sead::Vector3f> front{};
    detail::writeField<u32>(front.ptr(), 0x0, detail::readField<u32>(cur_actor, 0x200));
    detail::writeField<u32>(front.ptr(), 0x4, detail::readField<u32>(cur_actor, 0x210));
    detail::writeField<u32>(front.ptr(), 0x8, detail::readField<u32>(cur_actor, 0x220));

    if (void* body = botw::abi::call<void*>(0x037966a8u, cur_actor))
        botw::abi::call<void>(0x0344afc8u, body, botw::global_ptr_at<u8, 0x10549dd0u>());

    const f32 zero_f = static_cast<f32>(botw::global_at<be<f32>, 0x100a0090u>());
    if (detail::readBool(*detail::ptrOf(mIsAvoidHorizon_d))) {
        botw::GuestLocal<sead::Vector3f> cross_vec{};
        botw::abi::call<void>(0x03c6fc8cu, front.ptr(), detail::ptrOf(mAvoidVec_d),
                              cross_vec.ptr());
        const f32 as_val = static_cast<f32>(cross_vec->y) < zero_f
                               ? static_cast<f32>(botw::global_at<be<f32>, 0x100a009cu>())
                               : static_cast<f32>(botw::global_at<be<f32>, 0x100a0098u>());
        botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394), 9u, 0u,
                              as_val);
        botw::abi::call<void>(0x037946f0u, this, botw::global_ptr_at<const char, 0x100a00a0u>(), 0u,
                              0u, 0u, static_cast<f32>(elapsed_init));
    }

    cur_actor = detail::ptrOf(mActor);
    const f32 start_x = detail::readField<f32>(cur_actor, 0x204);
    const f32 start_y = detail::readField<f32>(cur_actor, 0x214);
    const f32 start_z = detail::readField<f32>(cur_actor, 0x224);
    const f32 avoid_dist = static_cast<f32>(*detail::ptrOf(mAvoidDist_d));
    const auto* avoid_vec = detail::ptrOf(mAvoidVec_d);
    mGoalPos.x = start_x + static_cast<f32>(avoid_vec->x) * avoid_dist;
    mGoalPos.y = start_y + static_cast<f32>(avoid_vec->y) * avoid_dist;
    mGoalPos.z = start_z + static_cast<f32>(avoid_vec->z) * avoid_dist;

    mTotalDist = botw::abi::call<f32>(0x03c6fd44u, &mGoalPos, detail::ptrOf(mTargetPos_d));
    mCurrentDist = zero_f;
}

void SiteBossAvoid::calc_() {
    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr) {
        setFailed();
        return;
    }

    botw::GuestLocal<sead::Vector3f> up_axis{};
    *up_axis = botw::global_at<sead::Vector3f, 0x10549de8u>();
    botw::abi::call<void>(0x02b7f8a0u, &mTurnMtx, detail::ptrOf(mActor));

    void* cur_actor = detail::ptrOf(mActor);
    const f32 actor_x = detail::readField<f32>(cur_actor, 0x204);
    const f32 actor_y = detail::readField<f32>(cur_actor, 0x214);
    const f32 actor_z = detail::readField<f32>(cur_actor, 0x224);
    const auto* target_pos = detail::ptrOf(mTargetPos_d);

    botw::GuestLocal<sead::Vector3f> dir{};
    dir->x = static_cast<f32>(target_pos->x) - actor_x;
    dir->y = static_cast<f32>(target_pos->y) - actor_y;
    dir->z = static_cast<f32>(target_pos->z) - actor_z;
    botw::abi::call<void>(0x037cfcc4u, dir.ptr(), dir.ptr(), up_axis.ptr());

    const f32 zero_f = static_cast<f32>(botw::global_at<be<f32>, 0x100a0090u>());
    const f32 dir_x = static_cast<f32>(dir->x);
    const f32 dir_y = static_cast<f32>(dir->y);
    const f32 dir_z = static_cast<f32>(dir->z);
    const f32 sq_len = std::fmaf(dir_z, dir_z, std::fmaf(dir_x, dir_x, dir_y * dir_y));
    if (sq_len > zero_f) {
        const f32 inv_len = detail::invSqrt(sq_len);
        dir->x = dir_x * inv_len;
        dir->y = dir_y * inv_len;
        dir->z = dir_z * inv_len;
    }

    botw::abi::call<void>(0x02b7fe28u, &mTurnMtx, dir.ptr(), up_axis.ptr(), 1u,
                          static_cast<f32>(botw::global_at<be<f32>, 0x100a00b0u>()),
                          static_cast<f32>(botw::global_at<be<f32>, 0x100a00b4u>()),
                          static_cast<f32>(botw::global_at<be<f32>, 0x100a00b8u>()));

    auto read_world_dt = []() -> f32 {
        void* world_mgr = detail::readGlobalPtr(0x1047c258u);
        const u32 core_id = botw::abi::call<u32>(0x04005070u);
        const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
        const s32 dt_off = 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
        return detail::readField<f32>(detail::readPtr(world_mgr, dt_off), 0);
    };

    const f32 blend_base = static_cast<f32>(botw::global_at<be<f32>, 0x100a00bcu>());
    const f32 blend_one = static_cast<f32>(botw::global_at<be<f32>, 0x100a00c0u>());
    const f32 pow_val = botw::abi::call<f32>(0x0421067cu, blend_base, read_world_dt());
    const f32 cur_dist = static_cast<f32>(mCurrentDist);
    const f32 target_speed = static_cast<f32>(*detail::ptrOf(mAvoidMoveSpeed_s));
    const f32 next_dist = std::fmaf(target_speed - cur_dist, blend_one - pow_val, cur_dist);
    mCurrentDist = next_dist;

    f32 pos_x = actor_x + (static_cast<f32>(mGoalPos.x) - actor_x) * next_dist;
    f32 pos_y = actor_y + (static_cast<f32>(mGoalPos.y) - actor_y) * next_dist;
    f32 pos_z = actor_z + (static_cast<f32>(mGoalPos.z) - actor_z) * next_dist;

    if (detail::readBool(*detail::ptrOf(mIsSlerp_d))) {
        const auto* player_pos = detail::ptrOf(mPlayerPos_d);
        f32 rel_x = pos_x - static_cast<f32>(player_pos->x);
        f32 rel_y = pos_y - static_cast<f32>(player_pos->y);
        f32 rel_z = pos_z - static_cast<f32>(player_pos->z);
        f32 slerp_dist = std::fmaf(rel_z, rel_z, std::fmaf(rel_x, rel_x, rel_y * rel_y));
        if (slerp_dist > zero_f) {
            const f32 inv_dist = detail::invSqrt(slerp_dist);
            rel_x *= inv_dist;
            rel_y *= inv_dist;
            rel_z *= inv_dist;
            slerp_dist *= inv_dist;
        }
        const f32 pow_val2 = botw::abi::call<f32>(0x0421067cu, blend_base, read_world_dt());
        const f32 final_dist =
            std::fmaf(static_cast<f32>(mTotalDist) - slerp_dist, blend_one - pow_val2, slerp_dist);
        pos_x = static_cast<f32>(player_pos->x) + rel_x * final_dist;
        pos_y = static_cast<f32>(player_pos->y) + rel_y * final_dist;
        pos_z = static_cast<f32>(player_pos->z) + rel_z * final_dist;
    }

    botw::GuestLocal<std::array<std::array<be<f32>, 4>, 3>> mtx{};
    for (u32 r = 0; r < 3; ++r) {
        (*mtx)[r][0] = mTurnMtx[r][0];
        (*mtx)[r][1] = mTurnMtx[r][1];
        (*mtx)[r][2] = mTurnMtx[r][2];
    }
    (*mtx)[0][3] = pos_x;
    (*mtx)[1][3] = pos_y;
    (*mtx)[2][3] = pos_z;

    botw::abi::call<void>(0x0344b07cu, body, mtx.ptr());
    botw::abi::call<void>(0x037924b4u, &mTimer);
    if (!(static_cast<f32>(mTimer) > static_cast<f32>(botw::global_at<be<f32>, 0x100a00c4u>())))
        setFinished();
}

void SiteBossAvoid::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344ae90u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x023bcaec, &SiteBossAvoid::leave_);
BOTW_EXPORT(0x023bcb24, &SiteBossAvoid::loadParams_);

BOTW_EXPORT(0x023bc3e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023bc434, &SiteBossAvoid::init_);
BOTW_EXPORT(0x023bc43c, &SiteBossAvoid::enter_);
BOTW_EXPORT(0x023bc5ec, &SiteBossAvoid::calc_);
BOTW_EXPORT(0x023bd8b4, &SiteBossAvoid::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
