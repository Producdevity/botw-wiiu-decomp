// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabPut.h"

#include <array>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "math/seadVector.h"

namespace uking::action {

void PlayerGrabPut::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    void* player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 1u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x20u);

    const u32 zero_bits = detail::readGlobal<u32>(0x101cf0c4u);
    const f32 zero_val = detail::readGlobal<f32>(0x101cf0c4u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8e4, detail::readField<u32>(player, 0x8e4) | 0x80000000u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x1ae4, zero_bits);
    detail::writeField<u32>(player, 0x1ae8, zero_bits);

    player = detail::ptrOf(mActor);
    detail::writeField<u8>(player, 0x12a8, static_cast<u8>(0u));

    botw::GuestLocal<be<u32>> default_state;
    botw::abi::call<void>(0x02e65d74u, default_state.ptr());
    detail::writeField<u32>(player, 0x12ec, static_cast<u32>(*default_state));

    u8* carry_mgr = detail::readGlobalPtr<u8>(0x104636b0u);
    const u32 lift_state = botw::abi::call<u32>(0x02d6b8f4u);
    const f32 default_put_frame = detail::readGlobal<f32>(0x101cf0c8u);
    const u32 default_put_frame_bits = detail::readGlobal<u32>(0x101cf0c8u);
    const bool is_cancelled = (lift_state == 0x01800027u);
    mIsLiftCancelled = is_cancelled ? 1u : 0u;

    bool skip_ground_check = false;
    if (is_cancelled) {
        botw::abi::call<void>(0x03713060u, detail::readPtr<u8>(detail::ptrOf(mActor), 0x394), 16u,
                              0u, detail::readGlobal<f32>(0x101cf0ccu));
        if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x65c) != 0u)
            skip_ground_check = true;
    } else {
        if (carry_mgr != nullptr) {
            u32 check_res = 0u;
            if ((detail::readField<u32>(carry_mgr, 0x7e4) & 8u) == 0u) {
                botw::abi::call<void>(0x03713060u,
                                      detail::readPtr<u8>(detail::ptrOf(mActor), 0x394), 16u, 0u,
                                      default_put_frame);
                check_res = botw::abi::call<u32>(0x02a10218u, carry_mgr);
            } else {
                botw::abi::call<void>(0x03713060u,
                                      detail::readPtr<u8>(detail::ptrOf(mActor), 0x394), 16u, 0u,
                                      detail::readGlobal<f32>(0x101cf0d0u));
                check_res = botw::abi::call<u32>(0x02a10218u, carry_mgr);
            }
            if (check_res != 0u) {
                detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
                botw::abi::call<void>(0x02eb6e94u, detail::readGlobalPtr<u8>(0x10469978u));
            }
        }
        if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x65c) != 0u)
            skip_ground_check = true;
    }

    if (!skip_ground_check) {
        player = detail::ptrOf(mActor);
        const f32 fx = detail::readField<f32>(player, 0x1570);
        const f32 fy = detail::readField<f32>(player, 0x1580);
        const f32 fz = detail::readField<f32>(player, 0x1590);
        const f32 sq_len = std::fmaf(fz, fz, std::fmaf(fx, fx, fy * fy));
        const f32 half_const = detail::readGlobal<f32>(0x101cf0d4u);
        const f32 offset_y = detail::readGlobal<f32>(0x101cf0dcu);

        f32 dir_x{};
        f32 dir_y{};
        f32 dir_z{};
        if (sq_len > zero_val) {
            const f32 three_const = detail::readGlobal<f32>(0x101cf0d8u);
            const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(sq_len)));
            const f32 inv_len = -std::fmaf(est * est, sq_len, -three_const) * (est * half_const);
            dir_x = (fx * inv_len) * default_put_frame;
            dir_y = (fy * inv_len) * default_put_frame;
            dir_z = fz * inv_len;
        } else {
            dir_x = fx * default_put_frame;
            dir_y = fy * default_put_frame;
            dir_z = fz;
        }

        const f32 base_x = detail::readField<f32>(player, 0x1238) + dir_x;
        const f32 base_y = detail::readField<f32>(player, 0x123c) + dir_y;
        const f32 base_z = detail::readField<f32>(player, 0x1240) + dir_z;

        botw::GuestLocal<sead::Vector3f> trace_start;
        trace_start->x = base_x;
        trace_start->y = base_y + offset_y;
        trace_start->z = base_z;

        botw::GuestLocal<sead::Vector3f> trace_end;
        trace_end->x = base_x;
        trace_end->y = base_y - offset_y;
        trace_end->z = base_z;

        botw::GuestLocal<sead::Vector3f> hit_pos;
        botw::GuestLocal<sead::Vector3f> hit_normal;
        const u32 hit = botw::abi::call<u32>(0x02d85374u, player, trace_start.ptr(),
                                             trace_end.ptr(), hit_pos.ptr(), hit_normal.ptr());
        f32 height_param = zero_val;
        if (hit != 0u && static_cast<f32>(hit_normal->y) > half_const) {
            height_param = static_cast<f32>(hit_pos->y) - detail::readField<f32>(player, 0x123c);
        }
        botw::abi::call<void>(0x03713060u, detail::readPtr<u8>(detail::ptrOf(mActor), 0x394), 16u,
                              0u, height_param);
    }

    const f32 anim_blend = detail::readGlobal<f32>(0x101cf0e0u);
    const u32 anim_blend_bits = detail::readGlobal<u32>(0x101cf0e0u);
    player = detail::ptrOf(mActor);
    if (detail::readField<u8>(player, 0x12a8) != 0u) {
        botw::abi::call<void>(0x02d4b4f8u, player, detail::globalPtr<u8>(0x101cf0ecu), 0u,
                              anim_blend);
        player = detail::ptrOf(mActor);
    }
    botw::abi::call<void>(0x02d4ad40u, player, detail::globalPtr<u8>(0x101cf0e4u), 1u, anim_blend);

    player = detail::ptrOf(mActor);
    if (((detail::readField<u32>(player, 0x840) >> 21u) & 1u) != 0u) {
        const u32 start_frame_bits = detail::readField<u32>(detail::ptrOf(mPutStartFrmae_s), 0);
        detail::writeField<u32>(player, 0x12fc, start_frame_bits);
        detail::writeField<u32>(player, 0x1300, start_frame_bits);
        detail::writeField<u32>(player, 0x1304, anim_blend_bits);
    } else {
        detail::writeField<u32>(player, 0x1300, default_put_frame_bits);
        detail::writeField<u32>(player, 0x12fc, default_put_frame_bits);
        detail::writeField<u32>(player, 0x1304, anim_blend_bits);
    }
}

void PlayerGrabPut::calc_() {
    const u32 zero_bits = detail::readGlobal<u32>(0x101cf0c4u);
    void* player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x1ae4, zero_bits);
    detail::writeField<u32>(player, 0x1ae8, zero_bits);

    if (static_cast<u8>(mIsLiftCancelled) == 0u) {
        const f32 threshold = detail::readGlobal<f32>(0x101cf0fcu);
        if (detail::readField<f32>(player, 0x12fc) > threshold) {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr<u8>(player, 0x12fc));
            player = detail::ptrOf(mActor);
            if (!(detail::readField<f32>(player, 0x12fc) > threshold)) {
                u8* held_actor = botw::abi::call<u8*>(0x0378af4cu, player);
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cdcu, 0x101cf094u);
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                }
                if (held_actor != nullptr &&
                    detail::vcallAt<u32>(held_actor, 0xe8, 0x0c,
                                         detail::globalPtr<u8>(0x10485cdcu)) != 0u) {
                    botw::abi::call<void>(0x02951a18u, held_actor);
                }
            }
        }
    }

    player = detail::ptrOf(mActor);
    if (detail::readField<u8>(player, 0x12a8) != 0u) {
        const f32 anim_blend = detail::readGlobal<f32>(0x101cf0e0u);
        if (botw::abi::call<u32>(0x02d4db2cu, player, detail::fieldPtr<u8>(player, 0x12ec),
                                 0xffffffffu, 0xffffffffu, anim_blend) != 0u) {
            botw::abi::call<void>(0x02d4b63cu, detail::ptrOf(mActor), anim_blend);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
        }
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));

    if (static_cast<u8>(mIsLiftCancelled) == 0u) {
        botw::GuestLocal<std::array<be<u32>, 2>> anim_msg;
        (*anim_msg)[0] = detail::readGlobal<u32>(0x101cf05cu);
        (*anim_msg)[1] = detail::readGlobal<u32>(0x101cf060u);
        if (botw::abi::call<u32>(0x0370f4fcu, detail::readPtr<u8>(detail::ptrOf(mActor), 0x394),
                                 70u, 0u, anim_msg.ptr(), 1u) != 0u) {
            u8* held_actor = botw::abi::call<u8*>(0x0378af4cu, detail::ptrOf(mActor));
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cdcu, 0x101cf094u);
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
            }
            if (held_actor != nullptr &&
                detail::vcallAt<u32>(held_actor, 0xe8, 0x0c, detail::globalPtr<u8>(0x10485cdcu)) !=
                    0u) {
                botw::abi::call<void>(0x029519d0u, held_actor);
            }
        }
    }

    if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr<u8>(detail::ptrOf(mActor), 0x394), 0u,
                             0u) != 0u) {
        detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x724, 0u);
        setFinished();
    }
}

void PlayerGrabPut::loadParams_() { getStaticParam(&mPutStartFrmae_s, "PutStartFrmae"); }

bool PlayerGrabPut::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff0cu, 0x10490facu, 0x101cf0b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cf0a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cf084u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cf074u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cf064u>>(type);
}

bool PlayerGrabPut::isChangeable() const { return false; }

void PlayerGrabPut::leave_() {
    detail::writeField<u8>(detail::ptrOf(mActor), 0xfc4, static_cast<u8>(0u));
    botw::abi::tail_call<void>(0x02d4b63cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02c8fe74, &PlayerGrabPut::enter_);
BOTW_EXPORT(0x02c902cc, &PlayerGrabPut::calc_);
BOTW_EXPORT(0x02c904f0, &PlayerGrabPut::leave_);
BOTW_EXPORT(0x02c9050c, &PlayerGrabPut::loadParams_);

BOTW_EXPORT(0x02c90810, &PlayerGrabPut::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c90950, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c909a4, &PlayerGrabPut::isChangeable);

} // namespace uking::action
