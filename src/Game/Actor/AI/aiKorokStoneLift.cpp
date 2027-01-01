#include "Game/Actor/AI/aiKorokStoneLift.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

u32 safeAxisIndex(u32 idx) { return idx < 3u ? idx : 0u; }

void copyRawBytes(void* dst, const void* src, std::size_t size) { std::memcpy(dst, src, size); }

void copyVec3Words(sead::Vector3f& dst, const std::array<be<u32>, 3>& words) {
    copyRawBytes(&dst, words.data(), sizeof(words));
}

void copyVec3Bits(sead::Vector3f& dst, const sead::Vector3f& src) {
    copyRawBytes(&dst, &src, sizeof(sead::Vector3f));
}

void copyFloatBits(be<f32>& dst, const void* src_obj, u32 offset) {
    const be<u32> bits = fieldAt<be<u32>>(src_obj, offset);
    copyRawBytes(&dst, &bits, sizeof(dst));
}

void copyActorColumnBits(sead::Vector3f& dst, const void* actor, u32 col_offset) {
    copyFloatBits(dst.x, actor, col_offset);
    copyFloatBits(dst.y, actor, col_offset + 0x10u);
    copyFloatBits(dst.z, actor, col_offset + 0x20u);
}

void negateFloatBits(be<f32>& val) {
    be<u32> bits{};
    copyRawBytes(&bits, &val, sizeof(bits));
    bits = static_cast<u32>(bits) ^ 0x80000000u;
    copyRawBytes(&val, &bits, sizeof(val));
}

void negateVec3Bits(sead::Vector3f& vec) {
    negateFloatBits(vec.x);
    negateFloatBits(vec.y);
    negateFloatBits(vec.z);
}

f32 dotVec3(const sead::Vector3f& a, const sead::Vector3f& b) {
    const f32 xy = static_cast<f32>(a.x) * static_cast<f32>(b.x) +
                   static_cast<f32>(a.y) * static_cast<f32>(b.y);
    return std::fmaf(static_cast<f32>(a.z), static_cast<f32>(b.z), xy);
}

void initIdentityMtx(std::array<be<u32>, 12>& mtx) {
    const auto pair_c = botw::global_at<std::array<be<u32>, 2>, 0x10118eccu>();
    const auto pair_a = botw::global_at<std::array<be<u32>, 2>, 0x10118ec4u>();
    const auto pair_d = botw::global_at<std::array<be<u32>, 2>, 0x10118ed4u>();
    mtx[0] = pair_c[0];
    mtx[1] = pair_c[1];
    mtx[2] = pair_a[0];
    mtx[3] = pair_a[1];
    mtx[4] = pair_d[0];
    mtx[5] = pair_d[1];
    mtx[6] = pair_a[0];
    mtx[7] = pair_a[1];
    mtx[8] = pair_a[0];
    mtx[9] = pair_a[1];
    mtx[10] = pair_c[0];
    mtx[11] = pair_c[1];
}

void setRigidBodyFlagBit9(void* rigid_body) {
    auto* raw_word = reinterpret_cast<u32*>(static_cast<u8*>(rigid_body) + 0x50u);
#if BOTW_GUEST_LAYOUT
    constexpr u32 kBit9 = std::endian::native == std::endian::little ? 0x00020000u : 0x00000200u;
#else
    constexpr u32 kBit9 = 0x00000200u;
#endif
    __atomic_fetch_or(raw_word, kBit9, __ATOMIC_SEQ_CST);
}

f32 readVfrDeltaTime() {
    void* vfr_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
    const u32 core = botw::abi::call<u32>(0x04005070u);
#if BOTW_GUEST_LAYOUT
    const u32 slot = static_cast<u32>(*botw::guest_to_host<be<u32>>(0x1054aba0u + core * 4u));
#else
    const u32 slot =
        (core < 3u) ? static_cast<u32>(botw::global_at<be<u32>[3], 0x1054aba0u>()[core]) : 0u;
#endif
    const u32 offset = 0xc0u + (slot < 3u ? slot * 4u : 0u);
    const void* dt_ptr = rawPtr(fieldAt<gptr<void>>(vfr_mgr, offset));
    return static_cast<f32>(fieldAt<be<f32>>(dt_ptr, 0x0u));
}

void setGrabAttentionEnabled(const void* actor, u32 enabled) {
    botw::GuestLocal<sead::SafeString> grab_key(sead::SafeString::fromGuestAddr(0x10118f5cu));
    void* grab_client = botw::abi::call<void*>(
        0x03171cd8u, rawPtr(fieldAt<gptr<void>>(actor, 0x3d0u)), grab_key.ptr());
    if (grab_client != nullptr)
        botw::abi::call<void>(0x031707e4u, grab_client, enabled);
}

f32 invSqrtWithConsts(f32 x, f32 half, f32 three) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 estimate = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 estimate_squared = static_cast<f32>(estimate * estimate);
    const f32 half_estimate = static_cast<f32>(estimate) * half;
    return -std::fmaf(estimate_squared, x, -three) * half_estimate;
}

void normalizeAxis(sead::Vector3f& vec, f32 zero, f32 half, f32 three) {
    const f32 x = vec.x;
    const f32 y = vec.y;
    const f32 z = vec.z;
    const f32 sq_len = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (sq_len > zero) {
        const f32 inv = invSqrtWithConsts(sq_len, half, three);
        vec.x = x * inv;
        vec.y = y * inv;
        vec.z = z * inv;
    }
}

} // namespace

void KorokStoneLift::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028a4cb0u, this, params);

    const auto zero_words = botw::global_at<std::array<be<u32>, 3>, 0x10549dd0u>();
    copyVec3Words(mOffsetPos, zero_words);
    for (auto& axis : mAxes)
        copyVec3Words(axis, zero_words);
    for (auto& saved : mSavedVecs)
        copyVec3Words(saved, zero_words);

    mFieldF9 = 0u;
    const be<u32> field_f4_bits = botw::global_at<be<u32>, 0x10118f20u>();
    copyRawBytes(&mFieldF4, &field_f4_bits, sizeof(mFieldF4));
    const be<u32> field_ec_bits = botw::global_at<be<u32>, 0x10118eb4u>();
    copyRawBytes(&mFieldEc, &field_ec_bits, sizeof(mFieldEc));
    mFieldF0 = 0u;
    mFieldF8 = 0u;
    mFieldFa = 0u;

    botw::GuestLocal<LocalStorage<0x0cu>> link_ref{};
    fieldAt<u8>(link_ref.ptr(), 0x0u) = 0u;
    fieldAt<be<u32>>(link_ref.ptr(), 0x4u) = 0u;
    fieldAt<u8>(link_ref.ptr(), 0x8u) = 0u;

    botw::GuestLocal<sead::SafeString> key_a(sead::SafeString::fromGuestAddr(0x10118f28u));
    botw::GuestLocal<sead::SafeString> key_b(sead::SafeString::fromGuestAddr(0x10118f24u));
    void* entry = botw::abi::call<void*>(0x0339a630u, rawPtr(mActor), key_a.ptr(), key_b.ptr(), 0u);
    if (entry != nullptr) {
        botw::GuestLocal<sead::Vector3f> rot_vec{};
        const auto& entry_pos = fieldAt<std::array<be<u32>, 3>>(entry, 0x38u);
        copyRawBytes(rot_vec.ptr(), entry_pos.data(), sizeof(entry_pos));
        copyVec3Words(mOffsetPos, entry_pos);

        botw::GuestLocal<std::array<be<u32>, 12>> mtx_buf{};
        initIdentityMtx(*mtx_buf);

        botw::abi::call<void>(0x031380f0u, rot_vec.ptr(), entry);
        botw::abi::call<void>(0x020225b4u, mtx_buf.ptr(), rot_vec.ptr());
        botw::abi::call<void>(0x03c6fdb4u, mtx_buf.ptr(), botw::global_ptr_at<u8, 0x10549ddcu>(),
                              &mAxes[0]);
        botw::abi::call<void>(0x03c6fdb4u, mtx_buf.ptr(), botw::global_ptr_at<u8, 0x10549de8u>(),
                              &mAxes[1]);
        botw::abi::call<void>(0x03c6fdb4u, mtx_buf.ptr(), botw::global_ptr_at<u8, 0x10549df4u>(),
                              &mAxes[2]);

        const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x10118eb4u>());
        const f32 half = static_cast<f32>(botw::global_at<be<f32>, 0x10118ebcu>());
        const f32 three = static_cast<f32>(botw::global_at<be<f32>, 0x10118ec0u>());
        normalizeAxis(mAxes[0], zero, half, three);
        normalizeAxis(mAxes[1], zero, half, three);
        normalizeAxis(mAxes[2], zero, half, three);

        const f32 sx = static_cast<f32>(mAxes[1].x) * half;
        const f32 sy = static_cast<f32>(mAxes[1].y) * half;
        const f32 sz = static_cast<f32>(mAxes[1].z) * half;
        mOffsetPos.x = static_cast<f32>(mOffsetPos.x) + sx;
        mOffsetPos.y = static_cast<f32>(mOffsetPos.y) + sy;
        mOffsetPos.z = static_cast<f32>(mOffsetPos.z) + sz;
    }

    botw::abi::call<void>(0x031f9d70u, link_ref.ptr(), 2u);
}

void KorokStoneLift::calc_() {
    const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x10118eb4u>());
    const f32 one = static_cast<f32>(botw::global_at<be<f32>, 0x10118eb8u>());

    if (mFieldF0 != 0u) {
        const f32 timer = static_cast<f32>(mFieldF4);
        if (timer == zero) {
            setGrabAttentionEnabled(rawPtr(mActor), 1u);
            mFieldF0 = 0u;
            const be<u32> reset_timer_bits = botw::global_at<be<u32>, 0x10118f20u>();
            copyRawBytes(&mFieldF4, &reset_timer_bits, sizeof(mFieldF4));
        } else if (timer > zero) {
            mFieldF4 = timer - one;
        }
    }

    {
        botw::GuestLocal<sead::SafeString> held_key(sead::SafeString::fromGuestAddr(0x10118f64u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, held_key.ptr()) != 0u) {
            mFieldF0 = 1u;
            const be<u32> held_timer_bits = botw::global_at<be<u32>, 0x10118f40u>();
            copyRawBytes(&mFieldF4, &held_timer_bits, sizeof(mFieldF4));
        }
    }

    const f32 half = static_cast<f32>(botw::global_at<be<f32>, 0x10118ebcu>());
    const f32 three = static_cast<f32>(botw::global_at<be<f32>, 0x10118ec0u>());

    {
        botw::GuestLocal<sead::SafeString> placed_key(sead::SafeString::fromGuestAddr(0x10118f6cu));
        if (botw::abi::call<u32>(0x037b83f0u, this, placed_key.ptr()) != 0u) {
            const void* actor = rawPtr(mActor);
            sead::Vector3f up{};
            copyActorColumnBits(up, actor, 0x1fcu);
            normalizeAxis(up, zero, half, three);
            const f32 up_x = static_cast<f32>(up.x) * half;
            const f32 up_y = static_cast<f32>(up.y) * half;
            const f32 up_z = static_cast<f32>(up.z) * half;

            const sead::Vector3f pos = actorPosition(actor);
            sead::Vector3f center{};
            center.x = up_x + static_cast<f32>(pos.x);
            center.y = up_y + static_cast<f32>(pos.y);
            center.z = up_z + static_cast<f32>(pos.z);

            botw::GuestLocal<sead::Vector3f> diff(offsetBetween(center, mOffsetPos));

            const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr());
            const f32 threshold = static_cast<f32>(botw::global_at<be<f32>, 0x104df6f0u>());
            if (!(dist > threshold))
                mFieldF8 = 1u;
        }
    }

    const u32 actor_sig = botw::abi::call<u32>(0x0339a0d0u, rawPtr(mActor));
    if ((actor_sig != 0u || mFieldF8 != 0u) && mFieldF9 == 0u) {
        bool should_snap = true;
        if (mFieldF8 == 0u) {
            const sead::Vector3f pos = actorPosition(rawPtr(mActor));
            botw::GuestLocal<sead::Vector3f> diff(offsetBetween(pos, mOffsetPos));

            const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr());
            if (dist > one)
                should_snap = false;
        }

        if (should_snap) {
            void* actor = rawPtr(mActor);
            void* rigid_body = rawPtr(fieldAt<gptr<void>>(actor, 0xf4u));
            void* sub_ctrl = virtualCall<void*>(actor, 0xe8u, 127u);
            virtualCall<void>(sub_ctrl, 0x0u, 3u, 0u);

            botw::GuestLocal<be<u32>> layer(0u);
            botw::abi::call<void>(0x034878b0u, rigid_body, layer.ptr());
            setRigidBodyFlagBit9(rigid_body);
            botw::abi::call<void>(0x03489294u, rigid_body, 2u);
            botw::abi::call<void>(0x0348cfa4u, rigid_body, zero);

            actor = rawPtr(mActor);
            copyActorColumnBits(mSavedVecs[0], actor, 0x204u);
            copyActorColumnBits(mSavedVecs[1], actor, 0x1f8u);
            copyActorColumnBits(mSavedVecs[2], actor, 0x1fcu);
            copyActorColumnBits(mSavedVecs[3], actor, 0x200u);

            normalizeAxis(mSavedVecs[1], zero, half, three);
            normalizeAxis(mSavedVecs[2], zero, half, three);
            normalizeAxis(mSavedVecs[3], zero, half, three);

            if (std::fabs(static_cast<f32>(mSavedVecs[2].y)) >
                std::fabs(static_cast<f32>(mSavedVecs[1].y))) {
                mPrimaryAxisIdx = 1u;
            }
            const u32 safe_idx = safeAxisIndex(static_cast<u32>(mPrimaryAxisIdx));
            if (std::fabs(static_cast<f32>(mSavedVecs[3].y)) >
                std::fabs(static_cast<f32>(mSavedVecs[1u + safe_idx].y))) {
                mPrimaryAxisIdx = 2u;
            }

            f32 best_angle = static_cast<f32>(botw::global_at<be<f32>, 0x10118f44u>());
            u32 best_idx = 0u;
            u32 best_negated = 0u;
            botw::GuestLocal<sead::Vector3f> cand{};
            botw::GuestLocal<sead::Vector3f> cross_pos{};
            botw::GuestLocal<sead::Vector3f> cross_neg{};

            for (u32 i = 0u; i < 3u; ++i) {
                copyVec3Bits(*cand, mAxes[i]);
                {
                    const sead::Vector3f& src =
                        mSavedVecs[1u + safeAxisIndex(static_cast<u32>(mPrimaryAxisIdx))];
                    const f32 dot = dotVec3(src, *cand);
                    botw::abi::call<void>(0x03c6fc8cu, &src, cand.ptr(), cross_pos.ptr());
                    const f32 cross_len = botw::abi::call<f32>(0x03c6fcf0u, cross_pos.ptr());
                    const f32 angle = botw::abi::call<f32>(0x04210e90u, cross_len, dot);
                    if (!(best_angle < angle)) {
                        best_angle = angle;
                        best_negated = 0u;
                        best_idx = i;
                    }
                }
                negateVec3Bits(*cand);
                {
                    const sead::Vector3f& src =
                        mSavedVecs[1u + safeAxisIndex(static_cast<u32>(mPrimaryAxisIdx))];
                    const f32 dot = dotVec3(src, *cand);
                    botw::abi::call<void>(0x03c6fc8cu, &src, cand.ptr(), cross_neg.ptr());
                    const f32 cross_len = botw::abi::call<f32>(0x03c6fcf0u, cross_neg.ptr());
                    const f32 angle = botw::abi::call<f32>(0x04210e90u, cross_len, dot);
                    if (!(best_angle < angle)) {
                        best_angle = angle;
                        best_negated = 1u;
                        best_idx = i;
                    }
                }
            }

            {
                const u32 dst_idx = safeAxisIndex(static_cast<u32>(mPrimaryAxisIdx));
                sead::Vector3f chosen{};
                copyVec3Bits(chosen, mAxes[best_idx]);
                copyVec3Bits(mAxes[dst_idx], chosen);
            }
            if (best_negated != 0u)
                negateVec3Bits(mAxes[safeAxisIndex(static_cast<u32>(mPrimaryAxisIdx))]);
            normalizeAxis(mAxes[safeAxisIndex(static_cast<u32>(mPrimaryAxisIdx))], zero, half,
                          three);

            mSavedVecs[0].x =
                static_cast<f32>(mSavedVecs[0].x) + static_cast<f32>(mSavedVecs[2].x) * half;
            mSavedVecs[0].y =
                static_cast<f32>(mSavedVecs[0].y) + static_cast<f32>(mSavedVecs[2].y) * half;
            mSavedVecs[0].z =
                static_cast<f32>(mSavedVecs[0].z) + static_cast<f32>(mSavedVecs[2].z) * half;
            mFieldF9 = 1u;
            const be<u32> init_rate_bits = botw::global_at<be<u32>, 0x104df6ecu>();
            copyRawBytes(&mFieldEc, &init_rate_bits, sizeof(mFieldEc));
        }
    }

    if (mFieldF9 != 0u && mFieldFa == 0u) {
        void* rigid_body = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0xf4u));

        botw::GuestLocal<sead::Vector3f> old_axis{};
        copyVec3Bits(*old_axis, mSavedVecs[1u + safeAxisIndex(static_cast<u32>(mPrimaryAxisIdx))]);

        {
            const f32 rate = static_cast<f32>(mFieldEc);
            const f32 pos_dt = readVfrDeltaTime();
            const f32 pos_alpha = one - botw::abi::call<f32>(0x0421067cu, one - rate, pos_dt);
            const f32 dx =
                (static_cast<f32>(mOffsetPos.x) - static_cast<f32>(mSavedVecs[0].x)) * pos_alpha;
            const f32 dy =
                (static_cast<f32>(mOffsetPos.y) - static_cast<f32>(mSavedVecs[0].y)) * pos_alpha;
            const f32 dz =
                (static_cast<f32>(mOffsetPos.z) - static_cast<f32>(mSavedVecs[0].z)) * pos_alpha;
            mSavedVecs[0].x = static_cast<f32>(mSavedVecs[0].x) + dx;
            mSavedVecs[0].y = static_cast<f32>(mSavedVecs[0].y) + dy;
            mSavedVecs[0].z = static_cast<f32>(mSavedVecs[0].z) + dz;
        }

        {
            const u32 safe_idx = safeAxisIndex(static_cast<u32>(mPrimaryAxisIdx));
            sead::Vector3f& cur_axis = mSavedVecs[1u + safe_idx];
            const sead::Vector3f& target_axis = mAxes[safe_idx];
            const f32 rate = static_cast<f32>(mFieldEc);

            const bool cur_zero =
                (static_cast<f32>(cur_axis.x) == zero && static_cast<f32>(cur_axis.y) == zero &&
                 static_cast<f32>(cur_axis.z) == zero);
            const bool target_zero = (static_cast<f32>(target_axis.x) == zero &&
                                      static_cast<f32>(target_axis.y) == zero &&
                                      static_cast<f32>(target_axis.z) == zero);

            if (cur_zero || target_zero) {
                const f32 axis_dt = readVfrDeltaTime();
                const f32 axis_alpha = one - botw::abi::call<f32>(0x0421067cu, one - rate, axis_dt);
                const f32 dx =
                    (static_cast<f32>(target_axis.x) - static_cast<f32>(cur_axis.x)) * axis_alpha;
                const f32 dy =
                    (static_cast<f32>(target_axis.y) - static_cast<f32>(cur_axis.y)) * axis_alpha;
                const f32 dz =
                    (static_cast<f32>(target_axis.z) - static_cast<f32>(cur_axis.z)) * axis_alpha;
                cur_axis.x = static_cast<f32>(cur_axis.x) + dx;
                cur_axis.y = static_cast<f32>(cur_axis.y) + dy;
                cur_axis.z = static_cast<f32>(cur_axis.z) + dz;
            } else {
                const f32 axis_dt = readVfrDeltaTime();
                const f32 axis_alpha = one - botw::abi::call<f32>(0x0421067cu, one - rate, axis_dt);
                botw::abi::call<void>(0x037ce150u, &cur_axis, &target_axis, axis_alpha);
            }
        }

        normalizeAxis(mSavedVecs[1u + safeAxisIndex(static_cast<u32>(mPrimaryAxisIdx))], zero, half,
                      three);

        botw::GuestLocal<std::array<be<u32>, 12>> rot_mtx{};
        initIdentityMtx(*rot_mtx);
        botw::abi::call<void>(0x02435580u, rot_mtx.ptr(), old_axis.ptr(),
                              &mSavedVecs[1u + safeAxisIndex(static_cast<u32>(mPrimaryAxisIdx))]);

        for (u32 i = 0u; i < 3u; ++i) {
            if (i == static_cast<u32>(mPrimaryAxisIdx))
                continue;
            sead::Vector3f& axis_i = mSavedVecs[1u + i];
            botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(), &axis_i, &axis_i);
            normalizeAxis(axis_i, zero, half, three);
        }

        {
            const f32 speed_mult = static_cast<f32>(botw::global_at<be<f32>, 0x10118f1cu>());
            const f32 max_speed = static_cast<f32>(botw::global_at<be<f32>, 0x10118f48u>());
            f32 rot_speed = static_cast<f32>(mRotSpeed) * speed_mult;
            mRotSpeed = rot_speed;
            if (static_cast<f32>(mRotAngle) > max_speed) {
                rot_speed = max_speed;
                mRotSpeed = rot_speed;
            }
            mRotAngle = static_cast<f32>(mRotAngle) + rot_speed;
        }

        {
            const f32 step = static_cast<f32>(botw::global_at<be<f32>, 0x104df6ecu>());
            const f32 progress = static_cast<f32>(mFieldEc);
            if (progress < one - step) {
                mFieldEc = progress + step;
            } else {
                void* actor = rawPtr(mActor);
                fieldAt<be<u32>>(actor, 0x364u) =
                    static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) | 0x20u;
                botw::abi::call<void>(0x03487920u, rigid_body);
                const f32 eps = static_cast<f32>(botw::global_at<be<f32>, 0x10118f4cu>());
                const void* zero_vec = botw::global_ptr_at<u8, 0x10549dd0u>();
                botw::abi::call<void>(0x03489868u, rigid_body, zero_vec, eps);
                botw::abi::call<void>(0x03489708u, rigid_body, zero_vec, eps);
                botw::abi::call<void>(0x0339a250u, rawPtr(mActor));
                mFieldFa = 1u;
            }
        }

        botw::GuestLocal<std::array<be<u32>, 12>> mtx_basis{};
        botw::GuestLocal<std::array<be<u32>, 12>> mtx_spin{};
        botw::GuestLocal<std::array<be<u32>, 12>> mtx_scale_offset{};
        botw::GuestLocal<std::array<be<u32>, 12>> mtx_pos{};
        botw::GuestLocal<std::array<be<u32>, 12>> mtx_pivot{};
        initIdentityMtx(*mtx_basis);
        initIdentityMtx(*mtx_spin);
        initIdentityMtx(*mtx_scale_offset);
        initIdentityMtx(*mtx_pos);
        initIdentityMtx(*mtx_pivot);

        f32 new_scale = static_cast<f32>(fieldAt<be<f32>>(rawPtr(mActor), 0x274u));
        {
            const f32 progress = static_cast<f32>(mFieldEc);
            const f32 step = static_cast<f32>(botw::global_at<be<f32>, 0x104df6ecu>());
            if (progress < one - (step + step)) {
                new_scale = new_scale * static_cast<f32>(botw::global_at<be<f32>, 0x10118f54u>());
            } else {
                const f32 scale_dt = readVfrDeltaTime();
                const f32 scale_base = static_cast<f32>(botw::global_at<be<f32>, 0x10118f50u>());
                const f32 scale_alpha =
                    one - botw::abi::call<f32>(0x0421067cu, scale_base, scale_dt);
                new_scale = std::fmaf(one - new_scale, scale_alpha, new_scale);
            }
        }

        const f32 spin_rad =
            static_cast<f32>(mRotAngle) * static_cast<f32>(botw::global_at<be<f32>, 0x10118f58u>());
        botw::GuestLocal<sead::Vector3f> spin_euler{};
        spin_euler->x = zero;
        spin_euler->y = spin_rad;
        spin_euler->z = zero;
        botw::abi::call<void>(0x020225b4u, mtx_spin.ptr(), spin_euler.ptr());

        const f32 old_scale_pivot = static_cast<f32>(fieldAt<be<f32>>(rawPtr(mActor), 0x274u));
        botw::abi::call<void>(0x03c7006cu, mtx_pivot.ptr(), zero, -(old_scale_pivot * half), zero);

        auto copyElemToMtx = [](std::array<be<u32>, 12>& mtx, std::size_t idx, const be<f32>& src) {
            copyRawBytes(&mtx[idx], &src, sizeof(be<u32>));
        };
        copyElemToMtx(*mtx_basis, 0, mSavedVecs[1].x);
        copyElemToMtx(*mtx_basis, 4, mSavedVecs[1].y);
        copyElemToMtx(*mtx_basis, 8, mSavedVecs[1].z);
        copyElemToMtx(*mtx_basis, 1, mSavedVecs[2].x);
        copyElemToMtx(*mtx_basis, 5, mSavedVecs[2].y);
        copyElemToMtx(*mtx_basis, 9, mSavedVecs[2].z);
        copyElemToMtx(*mtx_basis, 2, mSavedVecs[3].x);
        copyElemToMtx(*mtx_basis, 6, mSavedVecs[3].y);
        copyElemToMtx(*mtx_basis, 10, mSavedVecs[3].z);

        const f32 old_scale_shift = static_cast<f32>(fieldAt<be<f32>>(rawPtr(mActor), 0x274u));
        const f32 scale_shift = std::fmaf(old_scale_shift, half, -(new_scale * half));
        botw::abi::call<void>(0x03c7006cu, mtx_scale_offset.ptr(),
                              static_cast<f32>(mSavedVecs[2].x) * scale_shift,
                              static_cast<f32>(mSavedVecs[2].y) * scale_shift,
                              static_cast<f32>(mSavedVecs[2].z) * scale_shift);

        botw::abi::call<void>(0x03c7006cu, mtx_pos.ptr(), static_cast<f32>(mSavedVecs[0].x),
                              static_cast<f32>(mSavedVecs[0].y), static_cast<f32>(mSavedVecs[0].z));

        botw::abi::call<void>(0x03c6fe90u, mtx_spin.ptr(), mtx_pivot.ptr(), mtx_spin.ptr());
        botw::abi::call<void>(0x03c6fe90u, mtx_basis.ptr(), mtx_spin.ptr(), mtx_basis.ptr());
        botw::abi::call<void>(0x03c6fe90u, mtx_scale_offset.ptr(), mtx_basis.ptr(),
                              mtx_scale_offset.ptr());
        botw::abi::call<void>(0x03c6fe90u, mtx_pos.ptr(), mtx_scale_offset.ptr(), mtx_pos.ptr());

        void* actor = rawPtr(mActor);
        fieldAt<be<f32>>(actor, 0x27cu) = new_scale;
        fieldAt<be<f32>>(actor, 0x278u) = new_scale;
        fieldAt<be<f32>>(actor, 0x274u) = new_scale;
        botw::abi::call<void>(0x03486cd4u, rigid_body, mtx_pos.ptr(), 1u);
    } else {
        botw::abi::call<void>(0x028a4f60u, this);
    }

    if (mFieldF0 != 0u || mFieldF9 != 0u)
        setGrabAttentionEnabled(rawPtr(mActor), 0u);
}

bool KorokStoneLift::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c818u, 0x1048c814u, 0x10118f0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x10118efcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10118eecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10118edcu>>(type);
}

BOTW_EXPORT(0x026f03c4, &KorokStoneLift::enter_);
BOTW_EXPORT(0x026f0734, &KorokStoneLift::calc_);
BOTW_EXPORT(0x026f1ce4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026f1d20, &aiPostLeave);
BOTW_EXPORT(0x026f1d30, &KorokStoneLift::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
