// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolfBallRoot.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

f32 invSqrtConst(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    return static_cast<f32>(-std::fma(static_cast<f64>(static_cast<f32>(est * est)),
                                      static_cast<f64>(x), -static_cast<f64>(three))) *
           (static_cast<f32>(est) * half);
}

void initIdentityMtx34(std::array<be<u32>, 12>& mtx) {
    const auto pair_a = botw::global_at<std::array<be<u32>, 2>, 0x101042a0u>();
    const auto pair_b = botw::global_at<std::array<be<u32>, 2>, 0x10104298u>();
    const auto pair_c = botw::global_at<std::array<be<u32>, 2>, 0x101042a8u>();
    mtx[0] = pair_a[0];
    mtx[1] = pair_a[1];
    mtx[2] = pair_b[0];
    mtx[3] = pair_b[1];
    mtx[4] = pair_c[0];
    mtx[5] = pair_c[1];
    mtx[6] = pair_b[0];
    mtx[7] = pair_b[1];
    mtx[8] = pair_b[0];
    mtx[9] = pair_b[1];
    mtx[10] = pair_a[0];
    mtx[11] = pair_a[1];
}

void copyActorPosRaw(sead::Vector3f& out, const void* actor) {
    fieldAt<be<u32>>(&out, 0x0u) = fieldAt<be<u32>>(actor, 0x204u);
    fieldAt<be<u32>>(&out, 0x4u) = fieldAt<be<u32>>(actor, 0x214u);
    fieldAt<be<u32>>(&out, 0x8u) = fieldAt<be<u32>>(actor, 0x224u);
}

void normalizeVec3Const(sead::Vector3f& vec, f32 zero, f32 half, f32 three) {
    const f32 vx = static_cast<f32>(vec.x);
    const f32 vy = static_cast<f32>(vec.y);
    const f32 vz = static_cast<f32>(vec.z);
    const f32 sq = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
    if (sq > zero) {
        const f32 inv = invSqrtConst(sq, half, three);
        vec.x = vx * inv;
        vec.y = vy * inv;
        vec.z = vz * inv;
    }
}

f32 signedIntToF32(u32 bits, f64 bias) {
    const u64 packed = (0x43300000ull << 32) | static_cast<u64>(bits ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(packed) - bias);
}

} // namespace

void GolfBallRoot::loadParams_() {
    getStaticParam(&mIntSmashJudgeFrame_s, "IntSmashJudgeFrame");
    getStaticParam(&mIntSmashContinueFrame_s, "IntSmashContinueFrame");
    getStaticParam(&mFloatJudgeSmash_s, "FloatJudgeSmash");
    getStaticParam(&mFloatJudgeStop_s, "FloatJudgeStop");
}

bool GolfBallRoot::init_(sead::Heap* heap) { return true; }

void GolfBallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    struct ActorHandle {
        u8 mFlag0{};
        u8 mPad1[3]{};
        be<u32> mPtr4{};
        u8 mFlag8{};
        u8 mPad9[3]{};
    };
    BOTW_CHECK_SIZE(ActorHandle, 0xc);
    struct GoalView {
        BOTW_PAD(0x00, 0x38);
        be<f32> mX{};
        be<f32> mY{};
        be<f32> mZ{};
    };
    BOTW_CHECK_OFFSET(GoalView, mX, 0x38);

    const auto& zero_vec = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    mField30 = static_cast<f32>(zero_vec.x);
    mField34 = static_cast<f32>(zero_vec.y);
    mField38 = static_cast<f32>(zero_vec.z);
    mField3c = 0u;
    mFieldA0 = 0u;
    mField48 = 0u;
    mField44 = 0u;
    mField40 = 0u;
    mField3d = 0u;

    auto* actor = rawPtr(mActor);
    if (!actor)
        return;
    botw::GuestLocal<ActorHandle> handle;
    handle->mFlag8 = 0u;
    handle->mFlag0 = 0u;
    handle->mPtr4 = 0u;
    botw::GuestLocal<sead::SafeString> goal_name(
        rodataStr<0x101042e4u>("FldObj_FlagChallengeGoal_A"));
    botw::GuestLocal<sead::SafeString> empty_name(rodataStr<0x101042e0u>(""));
    if (auto* goal = botw::abi::call<const GoalView*>(0x0339a630u, actor, goal_name.ptr(),
                                                      empty_name.ptr(), 0u)) {
        mField54 = goal->mZ;
        mField50 = goal->mY;
        mField4c = goal->mX;
    }
    auto* p = botw::abi::call<void*>(0x033aafe8u, rawPtr(mActor), 0u);
    botw::abi::call<void>(0x033a613cu, mField58, p, 0.0f);
    botw::abi::call<void>(0x033a6174u, mField58, 1u);
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
}

void GolfBallRoot::calc_() {
    if (mFieldA0 != 0u) {
        botw::abi::call<void>(0x026675d0u, this);
        return;
    }

    const f32 half = static_cast<f32>(botw::global_at<be<f32>, 0x10104290u>());
    const f32 three = static_cast<f32>(botw::global_at<be<f32>, 0x10104294u>());
    const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x10104288u>());

    if (mField44 != 0u) {
        void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1046d5b0u>());
        if (mgr == nullptr)
            return;

        botw::GuestLocal<be<s32>> mode(0);
        botw::GuestLocal<sead::SafeString> mode_key(botw::global_ptr_at<const char, 0x10104494u>());
        botw::abi::call<void>(
            0x0320fadcu,
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(mgr, 0x710u)), 0x0u)), mode.ptr(),
            mode_key.ptr(), fieldAt<u8>(mgr, 0x714u), 1u);

        sead::Vector3f actor_pos{};
        copyActorPosRaw(actor_pos, rawPtr(mActor));
        const auto* base_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
        botw::GuestLocal<sead::Vector3f> diff{};
        diff->x = static_cast<f32>(actor_pos.x) - static_cast<f32>(base_pos->x);
        diff->y = static_cast<f32>(actor_pos.y) - static_cast<f32>(base_pos->y);
        diff->z = static_cast<f32>(actor_pos.z) - static_cast<f32>(base_pos->z);

        const s32 mode_val = static_cast<s32>(*mode.ptr());
        if (mode_val == 2) {
            botw::GuestLocal<be<s32>> count(0);
            botw::GuestLocal<sead::SafeString> count_key(
                botw::global_ptr_at<const char, 0x101044bcu>());
            botw::abi::call<void>(
                0x0320fadcu,
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(mgr, 0x710u)), 0x0u)),
                count.ptr(), count_key.ptr(), fieldAt<u8>(mgr, 0x714u), 1u);

            const f64 bias = static_cast<f64>(botw::global_at<be<f64>, 0x10104478u>());
            const u32 global_n = static_cast<u32>(botw::global_at<be<u32>, 0x10463260u>());
            const f32 half_n = signedIntToF32(global_n, bias) * half;
            const u32 count_u = static_cast<u32>(static_cast<s32>(*count.ptr()));
            f32 t = signedIntToF32(count_u, bias) - half_n;
            if (t != zero)
                t = t / half_n;

            botw::GuestLocal<sead::Vector3f> dir_a{};
            fieldAt<be<u32>>(dir_a.ptr(), 0x0u) = fieldAt<be<u32>>(this, 0xb4u);
            fieldAt<be<u32>>(dir_a.ptr(), 0x4u) = fieldAt<be<u32>>(this, 0xb8u);
            fieldAt<be<u32>>(dir_a.ptr(), 0x8u) = fieldAt<be<u32>>(this, 0xbcu);

            botw::GuestLocal<sead::Vector3f> dir_b{};
            dir_b->x = static_cast<f32>(fieldAt<be<f32>>(this, 0xc0u)) * t +
                       static_cast<f32>(fieldAt<be<f32>>(this, 0xb4u));
            dir_b->y = static_cast<f32>(fieldAt<be<f32>>(this, 0xc4u)) * t +
                       static_cast<f32>(fieldAt<be<f32>>(this, 0xb8u));
            dir_b->z = static_cast<f32>(fieldAt<be<f32>>(this, 0xc8u)) * t +
                       static_cast<f32>(fieldAt<be<f32>>(this, 0xbcu));

            normalizeVec3Const(*dir_a.ptr(), zero, half, three);
            normalizeVec3Const(*dir_b.ptr(), zero, half, three);

            botw::GuestLocal<std::array<be<u32>, 12>> rot_mtx{};
            initIdentityMtx34(*rot_mtx.ptr());
            botw::abi::call<void>(0x02435580u, rot_mtx.ptr(), dir_a.ptr(), dir_b.ptr());
            botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(),
                                  reinterpret_cast<const u8*>(this) + 0xb4u, dir_a.ptr());

            botw::GuestLocal<sead::Vector3f> out_pos{};
            out_pos->x =
                static_cast<f32>(fieldAt<be<f32>>(this, 0xa8u)) + static_cast<f32>(dir_a->x);
            out_pos->y =
                static_cast<f32>(fieldAt<be<f32>>(this, 0xacu)) + static_cast<f32>(dir_a->y);
            out_pos->z =
                static_cast<f32>(fieldAt<be<f32>>(this, 0xb0u)) + static_cast<f32>(dir_a->z);

            botw::GuestLocal<sead::SafeString> dst_key(
                botw::global_ptr_at<const char, 0x101044e4u>());
            botw::abi::call<void>(0x032043b4u, mgr, out_pos.ptr(), dst_key.ptr());
        } else if (mode_val == 0) {
            const f32 scale = static_cast<f32>(botw::global_at<be<f32>, 0x10104480u>());
            diff->x = static_cast<f32>(diff->x) * scale;
            diff->y = static_cast<f32>(diff->y) * scale;
            diff->z = static_cast<f32>(diff->z) * scale;
            const auto* base_pos2 = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
            botw::GuestLocal<sead::Vector3f> out_pos{};
            out_pos->x = static_cast<f32>(diff->x) + static_cast<f32>(base_pos2->x);
            out_pos->y = static_cast<f32>(diff->y) + static_cast<f32>(base_pos2->y);
            out_pos->z = static_cast<f32>(diff->z) + static_cast<f32>(base_pos2->z);
            botw::GuestLocal<sead::SafeString> dst_key(
                botw::global_ptr_at<const char, 0x10104504u>());
            botw::abi::call<void>(0x032043b4u, mgr, out_pos.ptr(), dst_key.ptr());
        }

        const f32 speed =
            botw::abi::call<f32>(0x03c6fcf0u, reinterpret_cast<const u8*>(rawPtr(mActor)) + 0x25cu);
        if (speed > static_cast<f32>(*rawPtr(mFloatJudgeStop_s))) {
            mField48 = 0u;
            return;
        }

        const s32 limit = static_cast<s32>(*rawPtr(mIntSmashContinueFrame_s));
        const s32 cur_frame = static_cast<s32>(mField48);
        if (cur_frame < limit) {
            mField48 = static_cast<u32>(cur_frame + 1);
            return;
        }

        const f32 dx = static_cast<f32>(diff->x);
        const f32 dz = static_cast<f32>(diff->z);
        const f32 sq_xz = std::fmaf(dx, dx, dz * dz);
        diff->y = zero;
        if (sq_xz > zero) {
            const f32 inv = invSqrtConst(sq_xz, half, three);
            diff->x = dx * inv;
            diff->y = zero * inv;
            diff->z = dz * inv;
        }

        botw::GuestLocal<sead::Vector3f> offset{};
        offset->x = fieldAt<be<f32>>(this, 0xa4u);
        offset->y = botw::global_at<be<f32>, 0x10104484u>();
        offset->z = botw::global_at<be<f32>, 0x10104488u>();

        botw::GuestLocal<std::array<be<u32>, 12>> rot_mtx{};
        initIdentityMtx34(*rot_mtx.ptr());
        botw::abi::call<void>(0x02022aa8u, rot_mtx.ptr(), rot_mtx.ptr(), diff.ptr());
        botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(), offset.ptr(), offset.ptr());

        const auto* base_pos3 = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
        botw::GuestLocal<sead::Vector3f> final_pos{};
        final_pos->x = static_cast<f32>(offset->x) + static_cast<f32>(base_pos3->x);
        final_pos->y = static_cast<f32>(offset->y) + static_cast<f32>(base_pos3->y);
        final_pos->z = static_cast<f32>(offset->z) + static_cast<f32>(base_pos3->z);

        botw::GuestLocal<sead::SafeString> dst_key(botw::global_ptr_at<const char, 0x10104524u>());
        botw::abi::call<void>(0x032043b4u, mgr, final_pos.ptr(), dst_key.ptr());

        mField3d = 0u;
        mField44 = 0u;
        botw::abi::call<void>(0x0339a0c4u, rawPtr(mActor));
        mField48 = 0u;

        botw::GuestLocal<sead::SafeString> flag_key(botw::global_ptr_at<const char, 0x10104548u>());
        botw::abi::call<void>(
            0x0320fa14u,
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(mgr, 0x710u)), 0x0u)), &mFieldA0,
            flag_key.ptr(), fieldAt<u8>(mgr, 0x714u), 1u);
        return;
    }

    bool skip_signal_check = false;
    if (mField3d != 0u) {
        const f32 speed =
            botw::abi::call<f32>(0x03c6fcf0u, reinterpret_cast<const u8*>(rawPtr(mActor)) + 0x25cu);
        if (mField3c != 0u || !(speed < static_cast<f32>(*rawPtr(mFloatJudgeSmash_s)))) {
            mField3c = 0u;
            mField3d = 0u;
            mField44 = 1u;
            mField48 = 0u;
            botw::abi::call<void>(0x0339a080u, rawPtr(mActor));
            botw::abi::call<void>(0x0266799cu, this);
        } else {
            const s32 next_frame = static_cast<s32>(mField40) + 1;
            mField40 = static_cast<u32>(next_frame);
            if (next_frame >= static_cast<s32>(*rawPtr(mIntSmashJudgeFrame_s))) {
                mField40 = 0u;
                mField3d = 0u;
            }
        }
        skip_signal_check = (mField3d != 0u);
    }

    if (!skip_signal_check) {
        if (botw::abi::call<u32>(0x0339a0d0u, rawPtr(mActor)) != 0u) {
            mField40 = 0u;
            mField3d = 1u;
        } else if (botw::abi::call<u32>(0x02c1b44cu, rawPtr(mActor)) != 0u &&
                   botw::abi::call<u32>(0x02c1b38cu, rawPtr(mActor), 0u) != 0u) {
            const s32 item_count =
                static_cast<s32>(botw::abi::call<u32>(0x02c1b418u, rawPtr(mActor)));
            if (item_count > 0) {
                const f32 angle_limit = static_cast<f32>(botw::global_at<be<f32>, 0x1010448cu>());
                const f32 min_vel = static_cast<f32>(botw::global_at<be<f32>, 0x10104284u>());
                const f32 angle_scale = static_cast<f32>(botw::global_at<be<f32>, 0x10104490u>());
                for (s32 i = 0; i < item_count; ++i) {
                    void* item =
                        botw::abi::call<void*>(0x02c1b350u, rawPtr(mActor), static_cast<u32>(i));
                    void* other = botw::abi::call<void*>(0x02c1b74cu, rawPtr(mActor), 0u);
                    if (botw::abi::call<u32>(0x0378daccu, reinterpret_cast<u8*>(item) + 0x34u,
                                             reinterpret_cast<u8*>(other) + 0x18u) != 0u) {
                        continue;
                    }
                    botw::GuestLocal<sead::Vector3f> dir{};
                    const f32 ix = static_cast<f32>(fieldAt<be<f32>>(item, 0x4cu));
                    const f32 iy = static_cast<f32>(fieldAt<be<f32>>(item, 0x5cu));
                    const f32 iz = static_cast<f32>(fieldAt<be<f32>>(item, 0x6cu));
                    const void* actor = rawPtr(mActor);
                    dir->x = static_cast<f32>(fieldAt<be<f32>>(actor, 0x204u)) - ix;
                    dir->y = static_cast<f32>(fieldAt<be<f32>>(actor, 0x214u)) - iy;
                    dir->z = static_cast<f32>(fieldAt<be<f32>>(actor, 0x224u)) - iz;
                    normalizeVec3Const(*dir.ptr(), zero, half, three);

                    const f32 dot_xy =
                        static_cast<f32>(dir->x) * static_cast<f32>(fieldAt<be<f32>>(item, 0x70u)) +
                        static_cast<f32>(dir->y) * static_cast<f32>(fieldAt<be<f32>>(item, 0x74u));
                    const f32 dot_val =
                        std::fmaf(static_cast<f32>(dir->z),
                                  static_cast<f32>(fieldAt<be<f32>>(item, 0x78u)), dot_xy);
                    botw::GuestLocal<sead::Vector3f> cross{};
                    botw::abi::call<void>(0x03c6fc8cu, dir.ptr(),
                                          reinterpret_cast<const u8*>(item) + 0x70u, cross.ptr());
                    const f32 sine = botw::abi::call<f32>(0x03c6fcf0u, cross.ptr());
                    const f32 ang = botw::abi::call<f32>(0x04210e90u, sine, dot_val);
                    if (ang * angle_scale > angle_limit)
                        continue;

                    const f32 item_speed = botw::abi::call<f32>(
                        0x03c6fcf0u, reinterpret_cast<const u8*>(item) + 0x70u);
                    if (item_speed > min_vel) {
                        mField40 = 0u;
                        mField3d = 1u;
                        break;
                    }
                }
            }
        }
    }

    void* obj_a = botw::abi::call<void*>(0x02b62bc8u, rawPtr(mActor));
    void* obj_b = virtualCall<void*>(rawPtr(mActor), 0xe8u, 96u);
    if (obj_a != nullptr && obj_b != nullptr) {
        const u32 val = virtualCall<u32>(obj_a, 0x1cu, 6u);
        if (val < 9u || (static_cast<u16>(fieldAt<be<u16>>(obj_b, 0x84u)) & 0x2000u) != 0u) {
            mField40 = 0u;
            mField3c = 1u;
            mField3d = 1u;
        }
    }

    if (mField3d == 0u) {
        const void* actor = rawPtr(mActor);
        fieldAt<be<u32>>(this, 0x30u) = fieldAt<be<u32>>(actor, 0x204u);
        fieldAt<be<u32>>(this, 0x34u) = fieldAt<be<u32>>(actor, 0x214u);
        fieldAt<be<u32>>(this, 0x38u) = fieldAt<be<u32>>(actor, 0x224u);
    }
}

void GolfBallRoot::leave_() {}

bool GolfBallRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c2e8u, 0x1048c2e4u, 0x101042d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101042c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101042b0u>>(type);
}

BOTW_EXPORT(0x02669564, &GolfBallRoot::loadParams_);

BOTW_EXPORT(0x026673a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026673fc, &GolfBallRoot::init_);
BOTW_EXPORT(0x02667404, &GolfBallRoot::enter_);
BOTW_EXPORT(0x02668984, &GolfBallRoot::calc_);
BOTW_EXPORT(0x02669560, &GolfBallRoot::leave_);
BOTW_EXPORT(0x0266988c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026698d4, &GolfBallRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
