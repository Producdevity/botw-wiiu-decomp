// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <cmath>

#include "Game/Actor/AI/aiGanonApproachOnFloorRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool GanonApproachOnFloorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0a8u, 0x1048c0a4u, 0x100fb4a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fb498u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fb488u>>(type);
}

void GanonApproachOnFloorRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    struct RawVec3 {
        be<u32> x;
        be<u32> y;
        be<u32> z;
    };
    struct Matrix33Raw {
        be<f32> m[3][3];
    };
    BOTW_CHECK_SIZE(Matrix33Raw, 0x24);

    if (botw::global_at<u8, 0x10463225u>() != 0u) {
        aiSetFinished(this);
        return;
    }

    fieldAt<u8>(this, 0x68u) = 0u;
    fieldAt<be<u32>>(this, 0x90u) = 0u;
    const f32 approach_time = static_cast<f32>(*rawPtr(mApproachTime_s));
    fieldAt<be<f32>>(this, 0x74u) = -1.0f;
    fieldAt<be<f32>>(this, 0x70u) = approach_time;
    fieldAt<be<f32>>(this, 0x88u) = 15.0f;
    fieldAt<be<f32>>(this, 0x6cu) = approach_time;
    fieldAt<be<f32>>(this, 0x84u) = 15.0f;
    fieldAt<be<f32>>(this, 0x8cu) = -1.0f;

    auto* handles = reinterpret_cast<gptr<void>*>(reinterpret_cast<u8*>(this) + 0x94u);
    for (u32 i = 0; i < 5u; ++i) {
        if (void* p = rawPtr(handles[i])) {
            if (botw::abi::call<u32>(0x034cc364u, p) == 0u)
                botw::abi::call<void>(0x034cc350u, p);
        }
        handles[i] = nullptr;
    }

    const auto& zero_vec = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    auto* check_pos = reinterpret_cast<sead::Vector3f*>(reinterpret_cast<u8*>(this) + 0xe4u);
    for (u32 i = 0; i < 15u; ++i) {
        check_pos[i].x = zero_vec.x;
        check_pos[i].y = zero_vec.y;
        check_pos[i].z = zero_vec.z;
    }
    auto* check_dist = reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(this) + 0x198u);
    for (u32 i = 0; i < 15u; ++i)
        check_dist[i] = -1.0f;

    auto* actor = rawPtr(mActor);
    botw::GuestLocal<sead::Vector3f> actor_pos;
    actor_pos->x = fieldAt<be<f32>>(actor, 0x204u);
    actor_pos->y = fieldAt<be<f32>>(actor, 0x214u);
    actor_pos->z = fieldAt<be<f32>>(actor, 0x224u);

    botw::GuestLocal<sead::Vector3f> dst_pos;
    *reinterpret_cast<RawVec3*>(dst_pos.ptr()) =
        *reinterpret_cast<const RawVec3*>(rawPtr(mMoveDstPos_d));

    f32 dx = static_cast<f32>(dst_pos->x) - static_cast<f32>(actor_pos->x);
    f32 dy = static_cast<f32>(dst_pos->y) - static_cast<f32>(actor_pos->y);
    f32 dz = static_cast<f32>(dst_pos->z) - static_cast<f32>(actor_pos->z);
    const f32 dy2 = static_cast<f32>(static_cast<f64>(dy) * static_cast<f64>(dy));
    const f32 dxy2 = static_cast<f32>(
        std::fma(static_cast<f64>(dx), static_cast<f64>(dx), static_cast<f64>(dy2)));
    f32 dist = static_cast<f32>(
        std::fma(static_cast<f64>(dz), static_cast<f64>(dz), static_cast<f64>(dxy2)));

    if (dist > 0.0f) {
        const f64 est = 1.0 / std::sqrt(static_cast<f64>(dist));
        const f32 sq = static_cast<f32>(est * est);
        const f32 half = static_cast<f32>(est * 0.5);
        const f32 corr =
            static_cast<f32>(-std::fma(static_cast<f64>(sq), static_cast<f64>(dist), -3.0));
        const f32 inv_len = static_cast<f32>(static_cast<f64>(corr) * static_cast<f64>(half));
        dx = static_cast<f32>(static_cast<f64>(dx) * static_cast<f64>(inv_len));
        dy = static_cast<f32>(static_cast<f64>(dy) * static_cast<f64>(inv_len));
        dz = static_cast<f32>(static_cast<f64>(dz) * static_cast<f64>(inv_len));
        dist = static_cast<f32>(static_cast<f64>(dist) * static_cast<f64>(inv_len));
    }

    u8 is_move_side = fieldAt<u8>(rawPtr(mIsMoveSide_d), 0u);
    botw::GuestLocal<u8> side_flag(0u);
    if (botw::abi::call<u32>(0x0295813cu, side_flag.ptr(), rawPtr(mActor),
                             reinterpret_cast<u8*>(this) + 0x1e0u, 0u, 0.3490658402442932f,
                             3.0f) != 0u) {
        is_move_side = 1u;
    }

    auto rotateAndAdd = [&](f32 angle) {
        botw::GuestLocal<Matrix33Raw> rot;
        botw::abi::call<void>(0x0203d528u, rot.ptr(),
                              &botw::global_at<sead::Vector3f, 0x10549de8u>(), angle);
        const f32 m01y = static_cast<f32>(static_cast<f64>(static_cast<f32>(rot->m[0][1])) *
                                          static_cast<f64>(dy));
        const f32 m11y = static_cast<f32>(static_cast<f64>(static_cast<f32>(rot->m[1][1])) *
                                          static_cast<f64>(dy));
        const f32 m21y = static_cast<f32>(static_cast<f64>(static_cast<f32>(rot->m[2][1])) *
                                          static_cast<f64>(dy));
        const f32 rx0 = static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(rot->m[0][0])),
                                                  static_cast<f64>(dx), static_cast<f64>(m01y)));
        const f32 ry0 = static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(rot->m[1][0])),
                                                  static_cast<f64>(dx), static_cast<f64>(m11y)));
        const f32 rz0 = static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(rot->m[2][0])),
                                                  static_cast<f64>(dx), static_cast<f64>(m21y)));
        dx = static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(rot->m[0][2])),
                                       static_cast<f64>(dz), static_cast<f64>(rx0)));
        dy = static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(rot->m[1][2])),
                                       static_cast<f64>(dz), static_cast<f64>(ry0)));
        dz = static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(rot->m[2][2])),
                                       static_cast<f64>(dz), static_cast<f64>(rz0)));
        dst_pos->x = static_cast<f32>(actor_pos->x) + dx;
        dst_pos->y = static_cast<f32>(actor_pos->y) + dy;
        dst_pos->z = static_cast<f32>(actor_pos->z) + dz;
    };

    const f32 fin_dist = static_cast<f32>(*rawPtr(mFinDist_s));
    bool use_global_timer = false;
    if (!(dist > fin_dist)) {
        const f32 scale = (dist - fin_dist) * 0.75f;
        dx *= scale;
        dy *= scale;
        dz *= scale;
        dst_pos->x = static_cast<f32>(actor_pos->x) + dx;
        dst_pos->y = static_cast<f32>(actor_pos->y) + dy;
        dst_pos->z = static_cast<f32>(actor_pos->z) + dz;

        if (botw::abi::call<u32>(0x02488020u) != 0u) {
            if (is_move_side == 0u) {
                if (botw::abi::call<u32>(0x02b67a70u, actor_pos.ptr(), dst_pos.ptr(), 0u,
                                         rawPtr(mActor), 0u, 0u, 0u, 0.0f) == 0u) {
                    aiSetFinished(this);
                }
            } else {
                use_global_timer = true;
                if (botw::abi::call<u32>(0x02b67a70u, dst_pos.ptr(), actor_pos.ptr(), 0u,
                                         rawPtr(mActor), 0u, 0u, 0u, 0.0f) != 0u) {
                    rotateAndAdd(0.6f);
                }
            }
        } else if (is_move_side != 0u) {
            use_global_timer = true;
            if (botw::abi::call<u32>(0x02b67a70u, dst_pos.ptr(), actor_pos.ptr(), 0u,
                                     rawPtr(mActor), 0u, 0u, 0u, 0.0f) != 0u) {
                rotateAndAdd(0.6f);
            }
        }
    } else if (is_move_side != 0u) {
        use_global_timer = true;
        if (*side_flag != 0u)
            rotateAndAdd(0.6f);
        else
            rotateAndAdd(-0.6f);
        if (botw::abi::call<u32>(0x02b67a70u, dst_pos.ptr(), actor_pos.ptr(), 0u, rawPtr(mActor),
                                 0u, 0u, 0u, 0.0f) != 0u) {
            rotateAndAdd((*side_flag != 0u) ? -0.6f : 0.6f);
        }
    }

    const f32 timer_val =
        use_global_timer ? static_cast<f32>(botw::global_at<be<f32>, 0x10463218u>()) : 0.0f;
    fieldAt<be<f32>>(this, 0x80u) = -1.0f;
    fieldAt<be<f32>>(this, 0x7cu) = timer_val;
    fieldAt<be<f32>>(this, 0x78u) = timer_val;
    botw::abi::call<void>(0x0262c4c8u, this, rawPtr(mTargetPos_d), dst_pos.ptr());
    fieldAt<be<f32>>(this, 0x1d4u) = dst_pos->x;
    fieldAt<be<f32>>(this, 0x1d8u) = dst_pos->y;
    fieldAt<be<f32>>(this, 0x1dcu) = dst_pos->z;
    fieldAt<be<s32>>(this, 0x200u) = 5;
}

void GanonApproachOnFloorRoot::loadParams_() {
    getStaticParam(&mFinDist_s, "FinDist");
    getStaticParam(&mApproachTime_s, "ApproachTime");
    getStaticParam(&mFinFarDist_s, "FinFarDist");
    getStaticParam(&mMoveFrontRate_s, "MoveFrontRate");
    getStaticParam(&mMoveFrontLRRate_s, "MoveFrontLRRate");
    getStaticParam(&mMoveBackLRRate_s, "MoveBackLRRate");
    getStaticParam(&mCloseDist_s, "CloseDist");
    getStaticParam(&mForbitAngMin_s, "ForbitAngMin");
    getStaticParam(&mForbitAngMax_s, "ForbitAngMax");
    getStaticParam(&mCheckPosAng0_s, "CheckPosAng0");
    getStaticParam(&mCheckPosAng1_s, "CheckPosAng1");
    getStaticParam(&mCheckPosAng2_s, "CheckPosAng2");
    getStaticParam(&mCheckPosAng3_s, "CheckPosAng3");
    getStaticParam(&mCheckPosAng4_s, "CheckPosAng4");
    getDynamicParam(&mIsMoveSide_d, "IsMoveSide");
    getDynamicParam(&mIsChangeable_d, "IsChangeable");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveDstPos_d, "MoveDstPos");
}

BOTW_EXPORT(0x0262f7c4, &GanonApproachOnFloorRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0262c5dc, &GanonApproachOnFloorRoot::enter_);
BOTW_EXPORT(0x0262e620, &GanonApproachOnFloorRoot::loadParams_);

} // namespace uking::ai
