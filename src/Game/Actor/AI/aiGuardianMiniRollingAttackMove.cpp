// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniRollingAttackMove.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

constexpr f32 kRollingTimerEps = 1.1920928955078125e-07f;

struct RollingSafeStringView {
    gptr<const char> mTop{};
    be<u32> mVtable{};
};
BOTW_CHECK_SIZE(RollingSafeStringView, 0x8);

struct PackedBoneIndex {
    be<s16> first{};
    be<s16> second{};
};
BOTW_CHECK_SIZE(PackedBoneIndex, 0x4);

void acquireRollingSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = 0u;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, kBeOne, false, __ATOMIC_ACQUIRE,
                                        __ATOMIC_RELAXED)) {
        expected = 0u;
    }
#else
    (void)lock_addr;
#endif
}

void releaseRollingSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = kBeOne;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, 0u, false, __ATOMIC_RELEASE,
                                        __ATOMIC_RELAXED)) {
        expected = kBeOne;
    }
#else
    (void)lock_addr;
#endif
}

f32 getCoreDeltaTime() {
    void* world_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
#if BOTW_GUEST_LAYOUT
    const u32 slot = static_cast<u32>(*botw::guest_to_host<be<u32>>(0x1054aba0u + (core_id << 2)));
#else
    const u32 slot =
        (core_id < 3u) ? static_cast<u32>(botw::global_at<be<u32>[3], 0x1054aba0u>()[core_id]) : 0u;
#endif
    const u32 idx = (slot < 3u) ? slot : 0u;
    const auto* dt_ptr = rawPtr(fieldAt<gptr<const be<f32>>>(world_mgr, 0xc0u + idx * 4u));
    return static_cast<f32>(*dt_ptr);
}

bool isAsSlot0Name(void* as_list, const char* expected_name) {
    const auto* cur = botw::abi::call<const RollingSafeStringView*>(0x0370e458u, as_list, 0u, 0u);
    botw::GuestLocal<RollingSafeStringView> target;
    target->mTop = expected_name;
    target->mVtable = 0x10263910u;

    virtualCall<void>(cur, 0x4u, 2u);
    virtualCall<void>(cur, 0x4u, 2u);
    const char* s1 = rawPtr(cur->mTop);
    virtualCall<void>(target.ptr(), 0x4u, 2u);
    const char* s2 = rawPtr(target->mTop);
    if (s1 == s2)
        return true;

    const char* p1 = rawPtr(cur->mTop);
    const char* p2 = rawPtr(target->mTop);
    const char nul = *rodataStr<0x10263a00u>("");
    for (u32 n = 0; n <= 0x80000u; ++n) {
        const char c1 = p1[n];
        const char c2 = p2[n];
        if (c1 != c2)
            return false;
        if (c1 == nul)
            return true;
    }
    return false;
}

template <u32 SetterAddr, u32 RecurseAddr>
void setRollingChildDynamicParam(const ksys::act::ai::ActionBase* target, void* value,
                                 const char* key_str) {
    botw::GuestLocal<sead::SafeString> key(key_str);
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = SetterAddr;
    target->setDynamicParamImpl<RecurseAddr>(value, key.ptr(), setter.ptr());
}

void* asListSlot1(void* as_list) {
    u8* base = rawPtr(fieldAt<gptr<u8>>(as_list, 0x98u));
    return static_cast<u32>(fieldAt<be<u32>>(as_list, 0x94u)) > 1u ? base + 0x34u : base;
}

void lookAheadAlongFront(ksys::act::Actor* actor) {
    const sead::Vector3f pos = actorPosition(actor);
    sead::Vector3f front = actorFront(actor);
    const f32 sq_len = std::fma(static_cast<f32>(front.z), static_cast<f32>(front.z),
                                std::fma(static_cast<f32>(front.x), static_cast<f32>(front.x),
                                         static_cast<f32>(front.y) * static_cast<f32>(front.y)));
    if (sq_len > 0.0f) {
        const f32 inv_len = invSqrt(sq_len);
        front.x = static_cast<f32>(front.x) * inv_len;
        front.y = static_cast<f32>(front.y) * inv_len;
        front.z = static_cast<f32>(front.z) * inv_len;
    }
    botw::GuestLocal<sead::Vector3f> look_pos;
    look_pos->x = static_cast<f32>(pos.x) + static_cast<f32>(front.x) * 5.0f;
    look_pos->y = static_cast<f32>(pos.y) + static_cast<f32>(front.y) * 5.0f;
    look_pos->z = static_cast<f32>(pos.z) + static_cast<f32>(front.z) * 5.0f;
    botw::abi::call<void>(0x029505e4u, actor, look_pos.ptr());
}

#if BOTW_GUEST_LAYOUT
void initSafeString(void* base, u32 offset) {
    fieldAt<gptr<const void>>(base, offset) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(base, offset + 4u) = gptr<const void>::from_raw(0x10263910u);
}

void initVec3(void* base, u32 offset, f32 x, f32 y, f32 z) {
    fieldAt<be<f32>>(base, offset) = x;
    fieldAt<be<f32>>(base, offset + 4u) = y;
    fieldAt<be<f32>>(base, offset + 8u) = z;
}

void initCallback24(void* base, u32 offset, u32 vtable) {
    for (u32 off = 0u; off <= 0x0cu; off += 4u)
        fieldAt<be<u32>>(base, offset + off) = 0u;
    fieldAt<be<u32>>(base, offset + 0x10u) = vtable;
}
#endif

} // namespace

GuardianMiniRollingAttackMove*
GuardianMiniRollingAttackMove::construct(GuardianMiniRollingAttackMove* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<GuardianMiniRollingAttackMove*>(kOperatorNew, 0x21cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025d7af0u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1010ba20u);

    initSafeString(self, 0xa4u);
    initSafeString(self, 0xacu);
    initSafeString(self, 0xb4u);
    for (u32 off = 0xbcu; off <= 0x108u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    for (u32 off = 0x10cu; off <= 0x148u; off += 12u)
        initVec3(self, off, 0.0f, 0.0f, -1.0f);

    fieldAt<u8>(self, 0x154u) = 0u;
    fieldAt<u8>(self, 0x155u) = 0u;
    fieldAt<u8>(self, 0x156u) = 0u;
    initVec3(self, 0x158u, 0.0f, 0.0f, 0.0f);
    initVec3(self, 0x164u, 0.0f, 0.0f, 0.0f);
    initVec3(self, 0x170u, 0.0f, 0.0f, 0.0f);
    fieldAt<be<u32>>(self, 0x17cu) = 0u;

    fieldAt<be<u32>>(self, 0x1a0u) = 0x1010b3a0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x180u);
    fieldAt<be<u32>>(self, 0x18cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x190u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x194u) = 0u;
    fieldAt<be<u32>>(self, 0x198u) = 0u;
    fieldAt<u8>(self, 0x19cu) = 0u;
    fieldAt<be<u32>>(self, 0x1a0u) = 0x101ace58u;
    fieldAt<sead::Vector3f>(self, 0x1a4u) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<be<f32>>(self, 0x1b0u) = 0.0f;
    fieldAt<u8>(self, 0x1b4u) = 0u;
    fieldAt<be<u32>>(self, 0x1b8u) = 0u;

    botw::abi::call<void>(0x04211384u, reinterpret_cast<u8*>(self) + 0x1bcu, 0x10u);
    for (u32 off = 0x1bcu; off <= 0x1c8u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    fieldAt<u8>(self, 0x1ccu) = 0u;
    fieldAt<u8>(self, 0x1cdu) = 0u;

    initCallback24(self, 0x1d0u, 0x101b21bcu);
    fieldAt<u8>(self, 0x1e4u) = 0u;

    initCallback24(self, 0x1e8u, 0x1010b9d0u);
    fieldAt<gptr<void>>(self, 0x1fcu) = self;

    initCallback24(self, 0x200u, 0x1010b9f8u);
    fieldAt<gptr<void>>(self, 0x214u) = self;

    fieldAt<u8>(self, 0x218u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void GuardianMiniRollingAttackMove::calc_() {
    auto is_child_finished_or_failed = [&](const char* child_name) -> bool {
        ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
        if (aiIsChildFinished(child) || aiIsChildFailed(child))
            return aiIsCurrentChildRaw(this, child_name);
        return false;
    };

    auto start_rolling_attack = [&]() {
        mRollTarget = 0u;
        const s32 interval_time = static_cast<s32>(*rawPtr(mRollingIntervalTime_s));
        if (interval_time > 0) {
            const s32 roll_min = static_cast<s32>(*rawPtr(mRollingNumMin_s));
            const s32 roll_max = static_cast<s32>(*rawPtr(mRollingNumMax_s));
            mRollCount =
                static_cast<u8>(static_cast<u32>(roll_min) +
                                globalRandom()->getU32(static_cast<u32>(roll_max - roll_min)));
            const f32 interval =
                static_cast<f32>(static_cast<s32>(*rawPtr(mRollingIntervalTime_s)));
            mRollTimerCur = interval;
            mRollTimerPrev = interval;
            mRollTimerStep = -1.0f;
            botw::abi::call<void>(0x02694738u, this);
        } else {
            mRollCount = 0u;
            botw::abi::call<void>(0x02694450u, this, 1.0f);
            botw::abi::call<void>(0x02694738u, this);
        }
    };

    auto send_rotator_velocity = [&](const sead::Vector3f& axis, f32 speed) {
        void* rot_obj = rawPtr(mRotatorMsg);
        void* lock_addr = reinterpret_cast<u8*>(rot_obj) + 0x24u;
        acquireRollingSpinLock(lock_addr);
        fieldAt<be<f32>>(rot_obj, 0x10u) = static_cast<f32>(axis.x);
        fieldAt<be<f32>>(rot_obj, 0x14u) = static_cast<f32>(axis.y);
        fieldAt<u8>(rot_obj, 0x20u) = 0u;
        fieldAt<be<f32>>(rot_obj, 0x18u) = static_cast<f32>(axis.z);
        fieldAt<be<f32>>(rot_obj, 0x1cu) = speed;
        botw::abi::call<void>(0x04005140u);
        releaseRollingSpinLock(lock_addr);
        botw::abi::call<void>(0x02b38984u, rawPtr(mRotatorMsg),
                              rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3d8u)), 1u);
    };

    auto chase_back_walk_rot_speed = [&]() {
        const f32 accel = static_cast<f32>(mBackWalkRotSpeedRatioAccel);
        const f32 dt = getCoreDeltaTime();
        const f32 target_ratio = static_cast<f32>(*rawPtr(mBackWalkRotSpeedRatio_s));
        botw::abi::call<void>(0x02034490u, &mBackWalkRotSpeedRatioCur, target_ratio, accel * dt);
        botw::abi::call<void>(0x02694450u, this, static_cast<f32>(mBackWalkRotSpeedRatioCur));
    };

    // Pre-roll omen ("回転予兆"): manage AS bone setup and LargeDamage transition.
    if (aiIsCurrentChildRaw(this, rodataStr<0x1010b63cu>("回転予兆"))) {
        ksys::act::Actor* actor = rawPtr(mActor);
        if (!actor)
            return;
        void* model = rawPtr(fieldAt<gptr<void>>(actor, 0x330u));
        if (!model)
            return;
        void* as_list = rawPtr(fieldAt<gptr<void>>(actor, 0x394u));
        if (!as_list)
            return;

        if (isAsSlot0Name(as_list, rodataStr<0x1010b60cu>("LargeDamage"))) {
            if (botw::abi::call<u32>(0x0370e3bcu, as_list, 0u, 0u) != 0u) {
                if (static_cast<s32>(*rawPtr(mAttackType_s)) == 1) {
                    botw::abi::call<void>(0x02694068u, this);
                    return;
                }
                botw::abi::call<void>(0x02693e50u, this);
                start_rolling_attack();
            }
        } else if (mFlag218 != 0u) {
            mFlag218 = 0u;
            virtualCallThis<void>(this, 0xa8u, 2u, &mRootNodeName_s);
            botw::GuestLocal<RollingSafeStringView> bone_str;
            bone_str->mTop = mRootNodeName_s.cstr();
            bone_str->mVtable = 0x10263910u;
            const u32 root_raw = botw::abi::call<u32>(
                0x03985f28u, rawPtr(fieldAt<gptr<void>>(actor, 0x330u)), bone_str.ptr());
            botw::GuestLocal<PackedBoneIndex> root_bone;
            root_bone->first = static_cast<s16>(root_raw >> 16);
            root_bone->second = static_cast<s16>(root_raw & 0xffffu);

            virtualCallThis<void>(this, 0xb0u, 2u, &mAttackNodeName_s);
            bone_str->mTop = mAttackNodeName_s.cstr();
            bone_str->mVtable = 0x10263910u;
            const u32 atk_raw = botw::abi::call<u32>(
                0x03985f28u, rawPtr(fieldAt<gptr<void>>(actor, 0x330u)), bone_str.ptr());
            botw::GuestLocal<PackedBoneIndex> atk_bone;
            atk_bone->first = static_cast<s16>(atk_raw >> 16);
            atk_bone->second = static_cast<s16>(atk_raw & 0xffffu);

            if (static_cast<s16>(root_bone->first) == -1 ||
                static_cast<s16>(root_bone->second) == -1 ||
                static_cast<s16>(atk_bone->first) == -1 ||
                static_cast<s16>(atk_bone->second) == -1) {
                return;
            }

            botw::abi::call<void>(0x037114d0u, as_list, 0u);
            botw::abi::call<void>(0x03718858u, rawPtr(fieldAt<gptr<void>>(as_list, 0x98u)),
                                  root_bone.ptr(), 0u, 1u);
            botw::abi::call<void>(0x03718858u, rawPtr(fieldAt<gptr<void>>(as_list, 0x98u)),
                                  atk_bone.ptr(), 3u, 1u);
            botw::abi::call<void>(0x03717e4cu, rawPtr(fieldAt<gptr<void>>(as_list, 0x98u)), 0u);

            botw::abi::call<void>(0x037114d0u, as_list, 1u);
            botw::abi::call<void>(0x03718858u, asListSlot1(as_list), root_bone.ptr(), 3u, 1u);
            botw::abi::call<void>(0x03718858u, asListSlot1(as_list), atk_bone.ptr(), 0u, 1u);
            botw::abi::call<void>(0x03717e4cu, asListSlot1(as_list), 0u);

            bone_str->mTop = rodataStr<0x1010b60cu>("LargeDamage");
            bone_str->mVtable = 0x10263910u;
            botw::abi::call<void>(0x0370dcf8u, as_list, bone_str.ptr(), 0u, 0u, 1u, -1.0f, -1.0f);

            virtualCallThis<void>(this, 0xb8u, 2u, &mAttackASName_s);
            bone_str->mTop = mAttackASName_s.cstr();
            bone_str->mVtable = 0x10263910u;
            botw::abi::call<void>(0x0370dcf8u, as_list, bone_str.ptr(), 1u, 0u, 1u, -1.0f, -1.0f);
        }
    }

    if (is_child_finished_or_failed(rodataStr<0x1010b63cu>("回転予兆"))) {
        if (static_cast<s32>(*rawPtr(mAttackType_s)) == 1) {
            botw::abi::call<void>(0x02694068u, this);
            return;
        }
        void* as_list = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
        if (!isAsSlot0Name(as_list, rodataStr<0x1010b5fcu>("EndSpin"))) {
            botw::abi::call<void>(0x02693e50u, this);
            botw::GuestLocal<RollingSafeStringView> end_spin;
            end_spin->mTop = rodataStr<0x1010b5fcu>("EndSpin");
            end_spin->mVtable = 0x10263910u;
            botw::abi::call<void>(0x0370dcf8u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)),
                                  end_spin.ptr(), 0u, 0u, 1u, -1.0f, -1.0f);
            return;
        }
        void* as_list2 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
        if (isAsSlot0Name(as_list2, rodataStr<0x1010b5fcu>("EndSpin")) &&
            botw::abi::call<u32>(0x0370e3bcu, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)),
                                 0u, 0u) == 0u) {
            return;
        }
        start_rolling_attack();
        return;
    }

    if (is_child_finished_or_failed(rodataStr<0x1010b618u>("バックステップ"))) {
        botw::abi::call<void>(0x02693e50u, this);
        botw::abi::call<void>(0x02694928u, this);
        return;
    }

    if (is_child_finished_or_failed(rodataStr<0x1010b64cu>("回転終了"))) {
        setFinished();
        return;
    }

    if (is_child_finished_or_failed(rodataStr<0x1010b65cu>("回転後退"))) {
        if (aiIsChildFailed(vcallGetCurrentChild()))
            botw::abi::call<void>(0x02694aa8u, this);
        return;
    }

    if (is_child_finished_or_failed(rodataStr<0x1010b66cu>("回転後退終了"))) {
        botw::abi::call<void>(0x02694be0u, this);
        return;
    }

    if (is_child_finished_or_failed(rodataStr<0x1010b680u>("突進前ターン"))) {
        if (static_cast<s32>(*rawPtr(mAttackType_s)) == 1) {
            const auto* target_ptr =
                botw::abi::call<const sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
            botw::GuestLocal<sead::Vector3f> target_pos(*target_ptr);
            const sead::Vector3f actor_pos = actorPosition(rawPtr(mActor));
            f32 dir_x = static_cast<f32>(target_pos->x) - static_cast<f32>(actor_pos.x);
            f32 dir_y = 0.0f;
            f32 dir_z = static_cast<f32>(target_pos->z) - static_cast<f32>(actor_pos.z);
            const f32 sq_len = std::fma(dir_x, dir_x, dir_z * dir_z);
            if (sq_len > 0.0f) {
                const f32 inv_len = invSqrt(sq_len);
                dir_x *= inv_len;
                dir_y *= inv_len;
                dir_z *= inv_len;
            }
            mRushTargetPos.x = static_cast<f32>(target_pos->x) + dir_x * 10.0f;
            mRushTargetPos.y = static_cast<f32>(target_pos->y) + dir_y * 10.0f;
            mRushTargetPos.z = static_cast<f32>(target_pos->z) + dir_z * 10.0f;
            botw::GuestLocal<sead::Vector3f> hit_pos;
            if (botw::abi::call<u32>(0x02b67e64u, rawPtr(mActor), target_pos.ptr(), &mRushTargetPos,
                                     hit_pos.ptr()) == 0u) {
                mRushTargetPos = *hit_pos;
            }
        }
        botw::abi::call<void>(0x02694450u, this, static_cast<f32>(*rawPtr(mRushRotSpeedRatio_s)));
        mRushRotSpeedRatioCur = static_cast<f32>(*rawPtr(mRushRotSpeedRatio_s));
        botw::abi::call<void>(0x0383e968u, rawPtr(mActor), rodataStr<0x1010b604u>("Dash"), 2u,
                              mSub1BC);
        botw::abi::call<void>(0x02693e50u, this);
        botw::abi::call<void>(0x025d8e80u, this);
        ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
        setRollingChildDynamicParam<0x026997b8u, 0x02699970u>(child, &mRushTargetPos,
                                                              rodataStr<0x1010b630u>("TargetPos"));
        return;
    }

    {
        ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
        if ((aiIsChildFinished(child) || aiIsChildFailed(child)) &&
            (aiIsCurrentChildRaw(this, rodataStr<0x1010b694u>("追加攻撃")) ||
             aiIsCurrentChildRaw(this, rodataStr<0x1010b6a4u>("チャンス")))) {
            setFinished();
            return;
        }
    }

    if (aiIsChildChangeable(vcallGetCurrentChild()) &&
        aiIsCurrentChildRaw(this, rodataStr<0x1010b6b4u>("回転待機"))) {
        botw::abi::call<void>(0x02694c90u, this, rawPtr(mActor), 1u);
        const bool has_cond = botw::abi::call<u32>(0x02694ee4u, this) != 0u;
        if (mHasRollingChance != 0u)
            return;
        if (has_cond) {
            mHasRollingChance = 1u;
            botw::abi::call<void>(0x02694f84u, this);
            mRollTarget = mRollCount;
            return;
        }

        if (static_cast<s32>(*rawPtr(mAttackType_s)) == 0) {
            bool skip_event_check = false;
            if (static_cast<s32>(*rawPtr(mRollingIntervalTime_s)) > 0 &&
                static_cast<f32>(mRollTimerCur) > kRollingTimerEps) {
                botw::abi::call<void>(0x037924b4u, &mRollTimerCur);
                if (!(static_cast<f32>(mRollTimerCur) > kRollingTimerEps)) {
                    mRollTarget = static_cast<u8>(mRollTarget + 1u);
                    botw::abi::call<void>(0x0269513cu, this);
                    botw::abi::call<void>(0x02694664u, this);
                    return;
                }
                skip_event_check = true;
            }
            if (!skip_event_check) {
                botw::GuestLocal<ksys::act::ai::GhsPmf> ev_pmf(
                    botw::global_at<ksys::act::ai::GhsPmf, 0x1010b2f0u>());
                void* as_list = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
                if (botw::abi::call<u32>(0x0370f324u, as_list, 3u, 0u, 1u, 0u, ev_pmf.ptr(), 1u) !=
                    0u) {
                    botw::abi::call<void>(0x02694664u, this);
                }
                if (!(static_cast<f32>(mWeaponCheckTimerCur) > kRollingTimerEps)) {
                    botw::abi::call<void>(0x0294f828u, rawPtr(mActor), mSub1D0);
                    void* target = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
                    if (target != nullptr && fieldAt<be<u32>>(this, 0x208u) != 0u)
                        virtualCall<void>(target, 0x1cu, 11u, mSub200);
                }
            }
        }

        if (!(static_cast<f32>(mWaitTimerCur) > kRollingTimerEps))
            return;
        botw::abi::call<void>(0x037924b4u, &mWaitTimerCur);
        const f32 wait_cur = static_cast<f32>(mWaitTimerCur);
        const s32 atk_type = static_cast<s32>(*rawPtr(mAttackType_s));
        if (!(wait_cur > kRollingTimerEps)) {
            if (atk_type != 1) {
                botw::abi::call<void>(0x025d940cu, this);
                return;
            }
            const f32 rot_speed = static_cast<f32>(*rawPtr(mRotSpeed_s)) * (-0.5f);
            send_rotator_velocity(botw::global_at<sead::Vector3f, 0x10549dd0u>(), rot_speed);
            mFlag1CD = 1u;
            return;
        }
        if (atk_type != 1)
            return;
        if (static_cast<f32>(mBackWalkRollStartTimerCur) > kRollingTimerEps) {
            botw::abi::call<void>(0x037924b4u, &mBackWalkRollStartTimerCur);
            if (static_cast<f32>(mBackWalkRollStartTimerCur) > kRollingTimerEps)
                return;
            botw::abi::call<void>(0x02695230u, this);
        }
        chase_back_walk_rot_speed();
        return;
    }

    if (aiIsChildChangeable(vcallGetCurrentChild()) &&
        aiIsCurrentChildRaw(this, rodataStr<0x1010b65cu>("回転後退"))) {
        bool should_chase = true;
        if (static_cast<f32>(mBackWalkRollStartTimerCur) > kRollingTimerEps) {
            botw::abi::call<void>(0x037924b4u, &mBackWalkRollStartTimerCur);
            if (static_cast<f32>(mBackWalkRollStartTimerCur) > kRollingTimerEps) {
                should_chase = false;
            } else {
                botw::abi::call<void>(0x02695230u, this);
            }
        }
        if (should_chase)
            chase_back_walk_rot_speed();
        ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
        void* target_pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
        setRollingChildDynamicParam<0x026997b8u, 0x02699970u>(child, target_pos,
                                                              rodataStr<0x1010b630u>("TargetPos"));
        botw::abi::call<void>(0x02694c90u, this, rawPtr(mActor), 1u);
        if (mHasRollingChance != 0u)
            return;
        if (botw::abi::call<u32>(0x026952e0u, this) != 0u)
            botw::abi::call<void>(0x02694aa8u, this);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x1010b66cu>("回転後退終了"))) {
        if (mFlag1CC != 0u) {
            const f32 rot_speed = static_cast<f32>(*rawPtr(mRotSpeed_s)) * (-0.5f);
            send_rotator_velocity(botw::global_at<sead::Vector3f, 0x10549dd0u>(), rot_speed);
            mFlag1CC = 0u;
        }
        botw::abi::call<void>(0x02694c90u, this, rawPtr(mActor), 1u);
        if (botw::abi::call<u32>(0x02694ee4u, this) == 0u || mHasRollingChance != 0u)
            return;
        mHasRollingChance = 1u;
        botw::abi::call<void>(0x02694f84u, this);
        botw::abi::call<void>(0x02694738u, this);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x1010b64cu>("回転終了"))) {
        if (mFlag1CC == 0u)
            return;
        botw::GuestLocal<be<f32>> scale_out(0.0f);
        botw::GuestLocal<sead::Vector3f> axis(botw::global_at<sead::Vector3f, 0x10549de8u>());
        botw::GuestLocal<be<u32>> slot_a{};
        botw::GuestLocal<be<u32>> slot_b{};
        botw::GuestLocal<be<s32>> slot_c(-1);
        botw::abi::call<void>(0x02b32b50u, rawPtr(mActor), slot_a.ptr(), slot_b.ptr(),
                              slot_c.ptr());
        botw::abi::call<void>(0x02694180u, this, scale_out.ptr(), static_cast<u32>(*slot_a),
                              static_cast<u32>(*slot_b),
                              static_cast<u32>(static_cast<s32>(*slot_c)), 0u);
        const f32 sc = static_cast<f32>(*scale_out);
        sead::Vector3f scaled_axis;
        scaled_axis.x = static_cast<f32>(axis->x) * sc;
        scaled_axis.y = static_cast<f32>(axis->y) * sc;
        scaled_axis.z = static_cast<f32>(axis->z) * sc;
        send_rotator_velocity(scaled_axis, static_cast<f32>(*rawPtr(mRotSpeed_s)));
        mFlag1CC = 0u;
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x1010b6a4u>("チャンス")) ||
        aiIsCurrentChildRaw(this, rodataStr<0x1010b680u>("突進前ターン"))) {
        ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
        void* target_pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
        setRollingChildDynamicParam<0x026997b8u, 0x02699970u>(child, target_pos,
                                                              rodataStr<0x1010b630u>("TargetPos"));
        return;
    }

    if (!aiIsCurrentChildRaw(this, rodataStr<0x1010b63cu>("回転予兆")) &&
        !aiIsCurrentChildRaw(this, rodataStr<0x1010b694u>("追加攻撃"))) {
        if (!aiIsCurrentChildRaw(this, rodataStr<0x1010b618u>("バックステップ")))
            botw::abi::call<void>(0x02694c90u, this, rawPtr(mActor), 1u);
        if (botw::abi::call<u32>(0x02694ee4u, this) != 0u && mHasRollingChance == 0u) {
            mHasRollingChance = 1u;
            botw::abi::call<void>(0x02694f84u, this);
            mRollTarget = mRollCount;
            return;
        }
    }

    if (static_cast<s32>(*rawPtr(mAttackType_s)) == 0 &&
        static_cast<f32>(mRollTimerCur) > kRollingTimerEps) {
        botw::abi::call<void>(0x037924b4u, &mRollTimerCur);
        if (!(static_cast<f32>(mRollTimerCur) > kRollingTimerEps)) {
            mRollTarget = static_cast<u8>(mRollTarget + 1u);
            botw::abi::call<void>(0x0269513cu, this);
            botw::abi::call<void>(0x02694664u, this);
            return;
        }
    }

    if (botw::abi::call<u32>(0x026953f0u, this) != 0u) {
        if (static_cast<f32>(mRushTimerCur) > kRollingTimerEps) {
            botw::abi::call<void>(0x037924b4u, &mRushTimerCur);
            if (!(static_cast<f32>(mRushTimerCur) > kRollingTimerEps))
                botw::abi::call<void>(0x02695460u, this);
        }
        ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
        setRollingChildDynamicParam<0x026997b8u, 0x02699970u>(child, &mRushTargetPos,
                                                              rodataStr<0x1010b630u>("TargetPos"));

        const sead::Vector3f pos = actorPosition(rawPtr(mActor));
        lookAheadAlongFront(rawPtr(mActor));

        const f32 dx = static_cast<f32>(pos.x) - static_cast<f32>(mRushTargetPos.x);
        const f32 dz = static_cast<f32>(pos.z) - static_cast<f32>(mRushTargetPos.z);
        const f32 dist_sq = std::fma(dx, dx, dz * dz);
        if (invSqrt(dist_sq) * dist_sq > 3.0f)
            return;

        botw::abi::call<void>(0x02695520u, this);
        if (mHasRollingChance != 0u)
            return;
        botw::abi::call<void>(0x0383f67cu, mSub1BC);
        if (static_cast<bool>(*rawPtr(mIsValidChanceTime_s))) {
            botw::GuestLocal<RollingSafeStringView> shader_name;
            shader_name->mTop = rodataStr<0x1010b6c4u>("ChanceWaitShader");
            shader_name->mVtable = 0x10263910u;
            botw::abi::call<void>(0x0370dcfcu, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)),
                                  shader_name.ptr(), 0u, 0u, 1u, 1u);
        }
        botw::abi::call<void>(0x02693d1cu, this);
        return;
    }

    if (static_cast<s32>(*rawPtr(mAttackType_s)) == 1 &&
        aiIsCurrentChildRaw(this, rodataStr<0x1010b6d8u>("突進停止"))) {
        const sead::Vector3f pos = actorPosition(rawPtr(mActor));
        botw::GuestLocal<sead::Vector3f> front(actorFront(rawPtr(mActor)));
        botw::abi::call<f32>(0x0269957cu, front.ptr());
        botw::GuestLocal<sead::Vector3f> look_pos;
        look_pos->x = static_cast<f32>(pos.x) + static_cast<f32>(front->x) * 5.0f;
        look_pos->y = static_cast<f32>(pos.y) + static_cast<f32>(front->y) * 5.0f;
        look_pos->z = static_cast<f32>(pos.z) + static_cast<f32>(front->z) * 5.0f;
        botw::abi::call<void>(0x029505e4u, rawPtr(mActor), look_pos.ptr());

        if (mHasRollingChance == 0u) {
            botw::GuestLocal<be<f32>> target_ratio(0.1f);
            const f32 step = static_cast<f32>(*rawPtr(mRushRotSpeedRatio_s)) /
                             static_cast<f32>(static_cast<s32>(*rawPtr(mRollingStopTime_s)));
            const u32 reached =
                botw::abi::call<u32>(0x02699cfcu, &mRushRotSpeedRatioCur, target_ratio.ptr(), step);
            const f32 cur_ratio = static_cast<f32>(mRushRotSpeedRatioCur);
            if (reached != 0u) {
                const f32 rot_speed = static_cast<f32>(*rawPtr(mRotSpeed_s)) * cur_ratio;
                botw::abi::call<void>(
                    0x02699b24u, reinterpret_cast<u8*>(rawPtr(mRotatorMsg)) + 0x10u,
                    botw::global_ptr_at<sead::Vector3f, 0x10549dd0u>(), 0u, rot_speed);
                botw::abi::call<void>(0x02b38984u, rawPtr(mRotatorMsg),
                                      rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3d8u)), 1u);
                return;
            }
            botw::abi::call<void>(0x02694450u, this, cur_ratio);
        }

        ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
        if (aiIsChildFinished(child) || aiIsChildFailed(child))
            botw::abi::call<void>(0x025d940cu, this);
        return;
    }

    if (static_cast<s32>(*rawPtr(mAttackType_s)) == 1 &&
        aiIsCurrentChildRaw(this, rodataStr<0x1010b6e8u>("戦闘待機"))) {
        lookAheadAlongFront(rawPtr(mActor));
        if (mHasRollingChance != 0u)
            return;

        const f32 rate = static_cast<f32>(*rawPtr(mRushRotSpeedRatio_s)) /
                         static_cast<f32>(static_cast<s32>(*rawPtr(mRollingStopTime_s)));
        const f32 dt = getCoreDeltaTime();
        const u32 reached =
            botw::abi::call<u32>(0x02034490u, &mRushRotSpeedRatioCur, 0.1f, rate * dt);
        const f32 cur_ratio = static_cast<f32>(mRushRotSpeedRatioCur);
        if (reached != 0u) {
            const f32 rot_speed = static_cast<f32>(*rawPtr(mRotSpeed_s)) * cur_ratio;
            botw::abi::call<void>(0x02699b24u, reinterpret_cast<u8*>(rawPtr(mRotatorMsg)) + 0x10u,
                                  botw::global_ptr_at<sead::Vector3f, 0x10549dd0u>(), 0u,
                                  rot_speed);
            botw::abi::call<void>(0x02b38984u, rawPtr(mRotatorMsg),
                                  rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3d8u)), 1u);
            return;
        }
        botw::abi::call<void>(0x02694450u, this, cur_ratio);
        return;
    }

    if (aiIsChildChangeable(vcallGetCurrentChild()) &&
        aiIsCurrentChildRaw(this, rodataStr<0x1010b6f8u>("戦闘歩行")) &&
        botw::abi::call<u32>(0x025db280u, this) != 0u) {
        botw::abi::call<void>(0x025d940cu, this);
        return;
    }

    EnemyRangeKeepMove::calc_();
}

void GuardianMiniRollingAttackMove::leave_() {
    struct RollingActorView {
        BOTW_PAD(0x0, 0x394);
        gptr<void> mAsList{};
    };
    BOTW_CHECK_OFFSET(RollingActorView, mAsList, 0x394);

    botw::abi::call<void>(0x0383f67cu, mSub1BC);
    botw::abi::call<void>(0x02693d1cu, this);
    botw::abi::call<void>(0x02697b10u, this);
    botw::abi::call<void>(0x0294f828u, rawPtr(mActor), mSub1D0);

    auto* as_list = rawPtr(reinterpret_cast<RollingActorView*>(rawPtr(mActor))->mAsList);
    auto* cur_ptr = botw::abi::call<const gptr<const char>*>(0x0370e458u, as_list, 0u, 1u);

    botw::GuestLocal<RollingSafeStringView> cur;
    botw::GuestLocal<RollingSafeStringView> target;
    cur->mTop = *cur_ptr;
    cur->mVtable = 0x10263910u;
    target->mTop = rodataStr<0x1010b708u>("");
    target->mVtable = 0x10263910u;

    virtualCall<void>(cur.ptr(), 0x4u, 2u);
    virtualCall<void>(cur.ptr(), 0x4u, 2u);
    virtualCall<void>(target.ptr(), 0x4u, 2u);

    const char* s1 = rawPtr(cur->mTop);
    const char* s2 = rawPtr(target->mTop);
    bool matched = false;
    if (s1 == s2) {
        matched = true;
    } else {
        const char nul = *rodataStr<0x10263a00u>("");
        for (u32 n = 0; n <= 0x80000u; ++n) {
            const char c1 = s1[n];
            const char c2 = s2[n];
            if (c1 != c2)
                break;
            if (c1 == nul) {
                matched = true;
                break;
            }
        }
    }

    if (matched) {
        botw::GuestLocal<RollingSafeStringView> as_name;
        as_name->mTop = rodataStr<0x1010b71cu>("");
        as_name->mVtable = 0x10263910u;
        auto* as_list2 = rawPtr(reinterpret_cast<RollingActorView*>(rawPtr(mActor))->mAsList);
        botw::abi::call<void>(0x0370dcfcu, as_list2, as_name.ptr(), 0u, 0u, 1u, 1u);
    }

    botw::abi::call<void>(0x025daec8u, this);
}

void GuardianMiniRollingAttackMove::loadParams_() {
    botw::abi::call<void>(0x025daeccu, this); // uking::ai::EnemyRangeKeepMove::loadParams_
    getStaticParam(&mRootNodeName_s, "RootNodeName");
    getStaticParam(&mAttackNodeName_s, "AttackNodeName");
    getStaticParam(&mAttackASName_s, "AttackASName");
    getStaticParam(&mRollingNumMin_s, "RollingNumMin");
    getStaticParam(&mRollingNumMax_s, "RollingNumMax");
    getStaticParam(&mRollingWaitTime_s, "RollingWaitTime");
    getStaticParam(&mRollingIntervalTime_s, "RollingIntervalTime");
    getStaticParam(&mStopRollingNum_s, "StopRollingNum");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mBackWalkRotSpeedRatio_s, "BackWalkRotSpeedRatio");
    getStaticParam(&mRushRotSpeedRatio_s, "RushRotSpeedRatio");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mBackWalkMinTime_s, "BackWalkMinTime");
    getStaticParam(&mBackWalkRollingStartTime_s, "BackWalkRollingStartTime");
    getStaticParam(&mBackWalkDist_s, "BackWalkDist");
    getStaticParam(&mRushAttackImpulse_s, "RushAttackImpulse");
    getStaticParam(&mRollingStopTime_s, "RollingStopTime");
    getStaticParam(&mIsValidChanceTime_s, "IsValidChanceTime");
    getStaticParam(&mCrashDamage_s, "CrashDamage");
    getStaticParam(&mBreakPillarTime_s, "BreakPillarTime");
}

bool GuardianMiniRollingAttackMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c4e4u, 0x1048c4e0u, 0x1010b418u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b3d8u, 0x1048b3dcu, 0x1010b318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010b308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010b2f8u>>(type);
}

bool GuardianMiniRollingAttackMove::handleMessage_(const ksys::Message& msg) {
    if (botw::abi::call<u32>(0x02b333e8u, mSub180, &msg) == 0u || mFlag1B4 == 0u)
        return false;

    mFlag19C = 0u;
    botw::abi::call<void>(0x0378da14u, mSub180);
    virtualCallThis<void>(this, 0x1a0u, 2u, mSub180);

    const bool is_other_child =
        !aiIsCurrentChildRaw(this, rodataStr<0x1010b910u>("回転終了")) &&
        !aiIsCurrentChildRaw(this, rodataStr<0x1010b920u>("回転後退終了")) &&
        !aiIsCurrentChildRaw(this, rodataStr<0x1010b934u>("チャンス"));
    if (!is_other_child)
        return true;

    if (aiIsCurrentChildRaw(this, rodataStr<0x1010b944u>("戦闘待機")) &&
        static_cast<s32>(*rawPtr(mAttackType_s)) == 1) {
        if (mHasRollingChance != 0u) {
            botw::abi::call<void>(0x02698290u, this);
            return true;
        }
        if (static_cast<bool>(*rawPtr(mIsValidChanceTime_s)))
            botw::abi::call<void>(0x0269830cu, this);
        else
            botw::abi::call<void>(0x02698290u, this);
        return true;
    }

    if (mFlag1CD != 0u) {
        mFlag1CD = 0u;
        botw::abi::call<void>(0x026983e8u, this);
        return true;
    }
    if (mRollTarget < mRollCount) {
        const f32 interval = static_cast<f32>(static_cast<s32>(*rawPtr(mRollingIntervalTime_s)));
        mRollTimerCur = interval;
        mRollTimerPrev = interval;
        mRollTimerStep = -1.0f;
        botw::abi::call<void>(0x02693d1cu, this);
        return true;
    }
    botw::abi::call<void>(0x02698290u, this);
    return true;
}

BOTW_EXPORT(0x026931ac, &GuardianMiniRollingAttackMove::construct);
BOTW_EXPORT(0x02695530, &GuardianMiniRollingAttackMove::calc_);
BOTW_EXPORT(0x02697bb0, &GuardianMiniRollingAttackMove::leave_);
BOTW_EXPORT(0x02697d08, &GuardianMiniRollingAttackMove::loadParams_);
BOTW_EXPORT(0x0269847c, &GuardianMiniRollingAttackMove::handleMessage_);

BOTW_EXPORT(0x02699abc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02699c00, &GuardianMiniRollingAttackMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
