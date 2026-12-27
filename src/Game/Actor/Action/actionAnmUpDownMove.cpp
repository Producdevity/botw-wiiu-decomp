// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmUpDownMove.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct AnmUpDownMoveEventParam {
    gptr<const char> str{};
    gptr<const void> vtbl{};
    be<f32> duration{};
};
BOTW_CHECK_SIZE(AnmUpDownMoveEventParam, 0x0c);

} // namespace

void AnmUpDownMove::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* body = botw::abi::call<void*>(0x037966a8u, actor);
    if (!body) {
        detail::setFailed(this);
        return;
    }

    void* as_mgr = detail::readPtr(actor, 0x394);
    botw::GuestLocal<AnmUpDownMoveEventParam> ev_param;
    detail::writeGuestPtr(ev_param.ptr(), 0x0, 0x10263a00u);
    detail::writeGuestPtr(ev_param.ptr(), 0x4, 0x10263910u);
    if (botw::abi::call<u32>(0x02953354u, actor, 0x2fu, ev_param.ptr(), 0u, 0u) != 0u) {
        const f32 height_offset = botw::abi::call<f32>(0x030b3e30u, ev_param.ptr());
        const f32 vel_y = height_offset / static_cast<f32>(ev_param->duration);
        mVelY = vel_y;
        void* cur_actor = detail::ptrOf(mActor);
        mAccelY = std::fabs(vel_y - detail::readField<f32>(cur_actor, 0x260)) *
                  static_cast<f32>(*mAccRatio_s);
        mTargetY = detail::readField<f32>(cur_actor, 0x214) + height_offset;
    }

    const f32 pos_reduce = static_cast<f32>(*mPosReduceRatio_s);
    const f32 rot_reduce = static_cast<f32>(*mRotReduceRatio_s);
    botw::GuestLocal<sead::SafeString> pred(sead::SafeString::NoInitTag{});
    detail::writeField<u32>(pred.ptr(), 0x0, detail::readGlobal<u32>(0x10019f7cu));
    detail::writeField<u32>(pred.ptr(), 0x4, detail::readGlobal<u32>(0x10019f80u));

    if (botw::abi::call<u32>(0x0370f324u, as_mgr, 0x2fu, 0u, 0u, 0u, pred.ptr(), 1u) == 0u) {
        botw::abi::call<void>(0x02b73a54u, body, pos_reduce);
        botw::abi::call<void>(0x02b744a0u, body, rot_reduce);
    } else {
        const f32 vel_y = static_cast<f32>(mVelY);
        const f32 zero = detail::readGlobal<f32>(0x10019fb4u);
        const f32 cur_pos_y = detail::readField<f32>(detail::ptrOf(mActor), 0x214);
        const f32 target_y = static_cast<f32>(mTargetY);
        const bool should_move = (vel_y < zero) ? (cur_pos_y > target_y) : (cur_pos_y < target_y);
        if (should_move) {
            botw::GuestLocal<sead::Vector3f> vel;
            botw::abi::call<void>(0x0344a890u, body, vel.ptr());
            const f32 scale = detail::readGlobal<f32>(0x10019fbcu);
            botw::GuestLocal<sead::Vector3f> scaled_vel;
            scaled_vel->x = static_cast<f32>(vel->x) * scale;
            scaled_vel->y = static_cast<f32>(vel->y) * scale;
            scaled_vel->z = static_cast<f32>(vel->z) * scale;

            const f32 dt_y = detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
            botw::abi::call<void>(0x02034490u, &scaled_vel->y, static_cast<f32>(mVelY),
                                  static_cast<f32>(mAccelY) * dt_y);

            const f32 dt_clamp = detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
            const f32 max_vel_y = (static_cast<f32>(mTargetY) - cur_pos_y) * dt_clamp;
            if (static_cast<f32>(mVelY) < zero) {
                if (static_cast<f32>(scaled_vel->y) < max_vel_y)
                    scaled_vel->y = max_vel_y;
            } else {
                if (static_cast<f32>(scaled_vel->y) > max_vel_y)
                    scaled_vel->y = max_vel_y;
            }

            if (pos_reduce < zero) {
                const f32 dt_x = detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
                const f32 factor_x = -botw::abi::call<f32>(0x0202356cu, -pos_reduce, dt_x);
                scaled_vel->x = static_cast<f32>(scaled_vel->x) * factor_x;
            } else {
                const f32 dt_x = detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
                const f32 factor_x = botw::abi::call<f32>(0x0202356cu, pos_reduce, dt_x);
                scaled_vel->x = static_cast<f32>(scaled_vel->x) * factor_x;
            }

            if (pos_reduce < zero) {
                const f32 dt_z = detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
                const f32 factor_z = -botw::abi::call<f32>(0x0202356cu, -pos_reduce, dt_z);
                scaled_vel->z = static_cast<f32>(scaled_vel->z) * factor_z;
            } else {
                const f32 dt_z = detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
                const f32 factor_z = botw::abi::call<f32>(0x0202356cu, pos_reduce, dt_z);
                scaled_vel->z = static_cast<f32>(scaled_vel->z) * factor_z;
            }

            botw::abi::call<void>(0x02b738c8u, body, scaled_vel.ptr());
            botw::abi::call<void>(0x02b744a0u, body, rot_reduce);
        }
    }

    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u)
        detail::setFinished(this);
}

void AnmUpDownMove::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mASName_s, "ASName");
}

bool AnmUpDownMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875a0u, 0x104875a4u, 0x10019fa4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10019f94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10019f84u>>(type);
}

void AnmUpDownMove::leave_() {
    u32 res_1 =
        botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x30), detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x30), res_1);
}

bool AnmUpDownMove::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x020d3914, &AnmUpDownMove::calc_);
BOTW_EXPORT(0x020d3e14, &AnmUpDownMove::leave_);
BOTW_EXPORT(0x020d40ac, &AnmUpDownMove::isFinished);
BOTW_EXPORT(0x020d3e54, &AnmUpDownMove::loadParams_);
BOTW_EXPORT(0x020d3ff0, &AnmUpDownMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
