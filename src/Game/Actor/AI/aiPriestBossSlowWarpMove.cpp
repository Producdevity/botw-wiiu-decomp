// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossSlowWarpMove.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct PriestBossSlowWarpParamPackStorage {
    u8 params[32 * 52]{};
    be<s32> count{};
};
BOTW_CHECK_SIZE(PriestBossSlowWarpParamPackStorage, 0x684);

void copyVec3Words(void* dst, const void* src) {
    fieldAt<be<u32>>(dst, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x0u));
    fieldAt<be<u32>>(dst, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x4u));
    fieldAt<be<u32>>(dst, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x8u));
}

void copyMtxColToVec3(void* dst, const void* mtx, u32 col_byte_offset) {
    fieldAt<be<u32>>(dst, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(mtx, col_byte_offset + 0x00u));
    fieldAt<be<u32>>(dst, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(mtx, col_byte_offset + 0x10u));
    fieldAt<be<u32>>(dst, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(mtx, col_byte_offset + 0x20u));
}

} // namespace

void PriestBossSlowWarpMove::loadParams_() {
    getStaticParam(&mAfterImage0AppearFrame_s, "AfterImage0AppearFrame");
    getStaticParam(&mAfterImage1AppearFrame_s, "AfterImage1AppearFrame");
    getStaticParam(&mAppearFrame_s, "AppearFrame");
    getStaticParam(&mTurnFirst_s, "TurnFirst");
    getDynamicParam(&mCurrentFrame_d, "CurrentFrame");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveDstPos_d, "MoveDstPos");
    getDynamicParam(&mAfterImage0Pos_d, "AfterImage0Pos");
    getDynamicParam(&mAfterImage1Pos_d, "AfterImage1Pos");
}

bool PriestBossSlowWarpMove::init_(sead::Heap* heap) { return true; }

void PriestBossSlowWarpMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlag6C = 0u;
    void* const actor = rawPtr(mActor);
    void* const phys = botw::abi::call<void*>(0x037966a8u, actor);
    if (phys == nullptr) {
        setFailed();
        return;
    }

    auto& actor_flags = fieldAt<be<u32>>(actor, 0x364u);
    actor_flags = static_cast<u32>(actor_flags) & ~0x20u;

    botw::GuestLocal<LocalStorage<0x30>> actor_mtx{};
    for (u32 i = 0u; i < 12u; ++i) {
        fieldAt<be<u32>>(actor_mtx.ptr(), i * 4u) =
            static_cast<u32>(fieldAt<be<u32>>(actor, 0x1f8u + i * 4u));
    }

    sead::Vector3f start_pos{};
    copyMtxColToVec3(&start_pos, actor_mtx.ptr(), 0x0cu);

    sead::Vector3f after0_pos{};
    copyVec3Words(&after0_pos, rawPtr(mAfterImage0Pos_d));

    const f32 cur_frame = static_cast<f32>(*rawPtr(mCurrentFrame_d));
    const f32 after0_frame = static_cast<f32>(*rawPtr(mAfterImage0AppearFrame_s));

    sead::Vector3f end_pos{};
    f32 ratio{};
    if (cur_frame < after0_frame) {
        copyVec3Words(&end_pos, &after0_pos);
        ratio = cur_frame / after0_frame;
        mStage = 0;
    } else {
        const f32 after1_frame = static_cast<f32>(*rawPtr(mAfterImage1AppearFrame_s));
        if (cur_frame < after1_frame) {
            copyVec3Words(&start_pos, &after0_pos);
            copyVec3Words(&end_pos, rawPtr(mAfterImage1Pos_d));
            ratio = (cur_frame - after0_frame) / (after1_frame - after0_frame);
            mStage = 1;
        } else {
            copyVec3Words(&start_pos, rawPtr(mAfterImage1Pos_d));
            const f32 appear_frame = static_cast<f32>(*rawPtr(mAppearFrame_s));
            copyVec3Words(&end_pos, rawPtr(mMoveDstPos_d));
            ratio = (cur_frame - after1_frame) / (appear_frame - after1_frame);
            mStage = 2;
        }
    }

    sead::Vector3f dir{};
    dir.x = static_cast<f32>(end_pos.x) - static_cast<f32>(start_pos.x);
    dir.y = static_cast<f32>(end_pos.y) - static_cast<f32>(start_pos.y);
    dir.z = static_cast<f32>(end_pos.z) - static_cast<f32>(start_pos.z);
    const f32 zero_f = botw::global_at<be<f32>, 0x10143304u>();
    const f32 sq_len = std::fmaf(static_cast<f32>(dir.z), static_cast<f32>(dir.z),
                                 std::fmaf(static_cast<f32>(dir.x), static_cast<f32>(dir.x),
                                           static_cast<f32>(dir.y) * static_cast<f32>(dir.y)));
    f32 len = sq_len;
    if (sq_len > zero_f) {
        const f32 inv = invSqrt(sq_len);
        dir.x = static_cast<f32>(dir.x) * inv;
        dir.y = static_cast<f32>(dir.y) * inv;
        dir.z = static_cast<f32>(dir.z) * inv;
        len = sq_len * inv;
    }

    const f32 one = botw::global_at<be<f32>, 0x10143310u>();
    const f32 clamped_ratio = (one - ratio >= 0.0f) ? ratio : one;
    const f32 dist = len * clamped_ratio;
    sead::Vector3f cur_pos{};
    cur_pos.x = std::fmaf(static_cast<f32>(dir.x), dist, static_cast<f32>(start_pos.x));
    cur_pos.y = std::fmaf(static_cast<f32>(dir.y), dist, static_cast<f32>(start_pos.y));
    cur_pos.z = std::fmaf(static_cast<f32>(dir.z), dist, static_cast<f32>(start_pos.z));

    botw::GuestLocal<sead::Vector3f> front_vec{};
    front_vec->x = static_cast<f32>(end_pos.x) - static_cast<f32>(cur_pos.x);
    fieldAt<be<u32>>(front_vec.ptr(), 0x4u) = botw::global_at<be<u32>, 0x10143304u>();
    front_vec->z = static_cast<f32>(end_pos.z) - static_cast<f32>(cur_pos.z);
    const f32 horiz_sq = std::fmaf(static_cast<f32>(front_vec->x), static_cast<f32>(front_vec->x),
                                   static_cast<f32>(front_vec->z) * static_cast<f32>(front_vec->z));
    if (horiz_sq > zero_f) {
        const f32 inv_h = invSqrt(horiz_sq);
        front_vec->x = static_cast<f32>(front_vec->x) * inv_h;
        front_vec->y = static_cast<f32>(front_vec->y) * inv_h;
        front_vec->z = static_cast<f32>(front_vec->z) * inv_h;
    }

    if (std::isnan(static_cast<f32>(front_vec->y)) || std::isnan(static_cast<f32>(front_vec->z)) ||
        std::isnan(static_cast<f32>(front_vec->x)) ||
        (static_cast<f32>(front_vec->y) == zero_f && static_cast<f32>(front_vec->z) == zero_f &&
         static_cast<f32>(front_vec->x) == zero_f)) {
        copyMtxColToVec3(front_vec.ptr(), actor_mtx.ptr(), 0x08u);
    }

    botw::GuestLocal<sead::Vector3f> right_vec{};
    botw::abi::call<void>(0x03c6fc8cu, botw::global_ptr_at<sead::Vector3f, 0x10549de8u>(),
                          front_vec.ptr(), right_vec.ptr());
    const f32 right_sq =
        std::fmaf(static_cast<f32>(right_vec->z), static_cast<f32>(right_vec->z),
                  std::fmaf(static_cast<f32>(right_vec->x), static_cast<f32>(right_vec->x),
                            static_cast<f32>(right_vec->y) * static_cast<f32>(right_vec->y)));
    if (right_sq > zero_f) {
        const f32 inv_r = invSqrt(right_sq);
        right_vec->x = static_cast<f32>(right_vec->x) * inv_r;
        right_vec->y = static_cast<f32>(right_vec->y) * inv_r;
        right_vec->z = static_cast<f32>(right_vec->z) * inv_r;
    }

    botw::GuestLocal<LocalStorage<0x30>> out_mtx{};
    fieldAt<be<u32>>(out_mtx.ptr(), 0x00u) =
        static_cast<u32>(fieldAt<be<u32>>(right_vec.ptr(), 0x0u));
    fieldAt<be<u32>>(out_mtx.ptr(), 0x04u) =
        static_cast<u32>(fieldAt<be<u32>>(actor_mtx.ptr(), 0x04u));
    fieldAt<be<u32>>(out_mtx.ptr(), 0x08u) =
        static_cast<u32>(fieldAt<be<u32>>(front_vec.ptr(), 0x0u));
    fieldAt<be<f32>>(out_mtx.ptr(), 0x0cu) = cur_pos.x;
    fieldAt<be<u32>>(out_mtx.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(right_vec.ptr(), 0x4u));
    fieldAt<be<u32>>(out_mtx.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(actor_mtx.ptr(), 0x14u));
    fieldAt<be<u32>>(out_mtx.ptr(), 0x18u) =
        static_cast<u32>(fieldAt<be<u32>>(front_vec.ptr(), 0x4u));
    fieldAt<be<f32>>(out_mtx.ptr(), 0x1cu) = cur_pos.y;
    fieldAt<be<u32>>(out_mtx.ptr(), 0x20u) =
        static_cast<u32>(fieldAt<be<u32>>(right_vec.ptr(), 0x8u));
    fieldAt<be<u32>>(out_mtx.ptr(), 0x24u) =
        static_cast<u32>(fieldAt<be<u32>>(actor_mtx.ptr(), 0x24u));
    fieldAt<be<u32>>(out_mtx.ptr(), 0x28u) =
        static_cast<u32>(fieldAt<be<u32>>(front_vec.ptr(), 0x8u));
    fieldAt<be<f32>>(out_mtx.ptr(), 0x2cu) = cur_pos.z;
    botw::abi::call<void>(0x0344b964u, phys, out_mtx.ptr());

    copyVec3Words(&mPositions[0], rawPtr(mAfterImage0Pos_d));
    copyVec3Words(&mPositions[1], rawPtr(mAfterImage1Pos_d));
    copyVec3Words(&mPositions[2], rawPtr(mMoveDstPos_d));

    botw::GuestLocal<PriestBossSlowWarpParamPackStorage> pack{};
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x0284013cu);
    pack->count = 0;

    const u32 stage = static_cast<u32>(static_cast<s32>(mStage));
    const sead::Vector3f* const dst_pos = (stage < 3u) ? &mPositions[stage] : &mPositions[0];
    botw::GuestLocal<sead::SafeString> param_key(rodataStr<0x10143324u>(""));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), dst_pos, param_key.ptr(), 0xffffffffu);

    if (fieldAt<u8>(rawPtr(mTurnFirst_s), 0x0u) != 0u) {
        mFlag6C = 1u;
        aiChangeChildRaw(this, rodataStr<0x10143314u>(""),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    } else {
        aiChangeChildRaw(this, rodataStr<0x1014331cu>(""),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    }
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x028401d8u, 0u, 0u);
}

void PriestBossSlowWarpMove::leave_() {}

bool PriestBossSlowWarpMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d53cu, 0x1048d538u, 0x101432f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101432e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101432d4u>>(type);
}

BOTW_EXPORT(0x0283f9a8, &PriestBossSlowWarpMove::loadParams_);

BOTW_EXPORT(0x0283ee6c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0283eec0, &PriestBossSlowWarpMove::init_);
BOTW_EXPORT(0x0283eec8, &PriestBossSlowWarpMove::enter_);
BOTW_EXPORT(0x0283f9a4, &PriestBossSlowWarpMove::leave_);
BOTW_EXPORT(0x02840748, &PriestBossSlowWarpMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
