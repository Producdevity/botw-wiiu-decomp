// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLumberjackFallenTree.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initTimerHelper(void* self, s32 offset, u32 vtable) {
    void* helper = detail::addOffset(self, offset);
    for (s32 off = 0; off < 0x10; off += 4)
        detail::writeField<u32>(helper, off, 0u);
    detail::writeGuestPtr(helper, 0x10, vtable);
    detail::writeField<u32>(helper, 0x14, detail::guestAddrOf(self));
}

void initFallenTreeSub(void* self, s32 offset, u32 actor_addr) {
    void* sub = detail::addOffset(self, offset);
    detail::writeField<u32>(sub, 0x0, 0u);
    detail::writeGuestPtr(sub, 0x4, 0x10120368u);
    detail::writeField<u32>(sub, 0x8, actor_addr);
    detail::writeField<u8>(sub, 0xc, 0u);
    botw::abi::call<void>(0x031764d8u, detail::addOffset(sub, 0x10), actor_addr);
    detail::writeField<u32>(sub, 0x5c, 0u);
    for (s32 base : {0x60, 0x6c}) {
        detail::writeField<u32>(sub, base + 0x0, detail::readGlobal<u32>(0x10549dd0u));
        detail::writeField<u32>(sub, base + 0x4, detail::readGlobal<u32>(0x10549dd4u));
        detail::writeField<u32>(sub, base + 0x8, detail::readGlobal<u32>(0x10549dd8u));
    }
    detail::writeField<u32>(sub, 0x78, 0u);
    detail::writeField<u32>(sub, 0x7c, 0u);
    detail::writeField<u8>(sub, 0x80, 0u);
    detail::writeGuestPtr(sub, 0x84, 0x10120310u);
}

struct FallenTreeActorConstDataAccess {
    u8 mValid{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(FallenTreeActorConstDataAccess, 0x0c);

using FallenTreeActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10120300u>;
using FallenTreeSubActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10486348u, 0x104864bcu, 0x10120340u>;

void acquireFallenTreeActorAccess(FallenTreeActorConstDataAccess* access, const void* link_ptr) {
    const s32 id = static_cast<s32>(fieldAt<be<s32>>(link_ptr, 0x04u));
    if (id != -1) {
        void* const mgr = rawPtr(fieldAt<gptr<void>>(link_ptr, 0x00u));
        void* const lock = botw::abi::call<void*>(0x0378d87cu, mgr);
        const u32 flag = static_cast<u32>(fieldAt<u8>(link_ptr, 0x08u));
        void* const proc =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(fieldAt<gptr<void>>(link_ptr, 0x00u)),
                                   static_cast<u32>(fieldAt<be<s32>>(link_ptr, 0x04u)), flag);
        if (proc != nullptr) {
            const auto* type = FallenTreeActorTypeNode::get();
            void* const actor = virtualCall<bool>(proc, 0xe8u, 0u, type) ? proc : nullptr;
            botw::abi::call<void>(0x031f9dc0u, access, actor);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    } else {
        botw::abi::call<void>(0x031f9dc0u, access, nullptr);
    }
}

void scanCollisionHits(void* actor, u32 has_fn, u32 count_fn, u32 get_fn,
                       const gptr<const be<f32>>& check_dis_param, sead::Vector3f* hit_pos,
                       bool* is_hit) {
    if (!botw::abi::call<bool>(has_fn, actor, 0u))
        return;
    const s32 count = botw::abi::call<s32>(count_fn, actor);
    for (s32 i = 0; i < count; ++i) {
        void* const hit = botw::abi::call<void*>(get_fn, actor, i);
        if (hit == nullptr)
            continue;
        fieldAt<be<u32>>(hit_pos, 0x0u) = fieldAt<be<u32>>(hit, 0x0u);
        fieldAt<be<u32>>(hit_pos, 0x4u) = fieldAt<be<u32>>(hit, 0x4u);
        fieldAt<be<u32>>(hit_pos, 0x8u) = fieldAt<be<u32>>(hit, 0x8u);
        void* const link = reinterpret_cast<u8*>(hit) + 0x18u;
        if (botw::abi::call<bool>(0x0378da88u, link)) {
            botw::GuestLocal<FallenTreeActorConstDataAccess> access;
            access->mValid = 0u;
            access->mActor = nullptr;
            access->mFlag8 = 0u;
            acquireFallenTreeActorAccess(access.ptr(), link);

            const void* const other_mtx = botw::abi::call<const void*>(0x030e3a9cu, access.ptr());
            botw::GuestLocal<sead::Vector3f> other_pos;
            other_pos->x = fieldAt<be<f32>>(other_mtx, 0x0cu);
            other_pos->y = fieldAt<be<f32>>(other_mtx, 0x1cu);
            other_pos->z = fieldAt<be<f32>>(other_mtx, 0x2cu);

            botw::GuestLocal<LocalStorage<0x30u>> self_mtx;
            botw::abi::call<void>(0x037985e0u, actor, self_mtx.ptr());
            botw::GuestLocal<sead::Vector3f> self_pos;
            self_pos->x = fieldAt<be<f32>>(self_mtx.ptr(), 0x0cu);
            self_pos->y = fieldAt<be<f32>>(self_mtx.ptr(), 0x1cu);
            self_pos->z = fieldAt<be<f32>>(self_mtx.ptr(), 0x2cu);

            const f32 dist = botw::abi::call<f32>(0x03c6fd44u, self_pos.ptr(), other_pos.ptr());
            if (dist > static_cast<f32>(*rawPtr(check_dis_param)))
                *is_hit = true;
            botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
        } else {
            const u32 mat = static_cast<u32>(fieldAt<be<u32>>(hit, 0x30u)) & 0x3fu;
            if (mat != 7u)
                *is_hit = true;
        }
    }
}

f32 getWorldDeltaTime(const void* world_mgr, u32 tid) {
#if BOTW_GUEST_LAYOUT
    const u32 slot = static_cast<u32>(*botw::guest_to_host<be<u32>>(0x1054aba0u + tid * 4u));
#else
    const u32 slot =
        (tid < 3u) ? static_cast<u32>(botw::global_at<be<u32>[3], 0x1054aba0u>()[tid]) : 0u;
#endif
    const u32 idx = slot < 3u ? slot : 0u;
    const auto* dt_ptr = rawPtr(fieldAt<gptr<const be<f32>>>(world_mgr, 0xc0u + idx * 4u));
    return static_cast<f32>(*dt_ptr);
}

bool isNotCurrentChildRaw(const ksys::act::ai::Ai* self, const char* guest_name) {
    botw::GuestLocal<sead::SafeString> key(guest_name);
    return (botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) ^ 1u) != 0u;
}

} // namespace

LumberjackFallenTree* LumberjackFallenTree::construct(LumberjackFallenTree* self,
                                                      const InitArg* arg) {
    if (!self) {
        self = static_cast<LumberjackFallenTree*>(detail::allocObject(0x1c8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10120544u);

    initTimerHelper(self, 0x20, 0x101204f4u);
    initTimerHelper(self, 0x38, 0x1012051cu);
    for (s32 off = 0x50; off < 0x84; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    initFallenTreeSub(self, 0x84, actor_addr);
    initFallenTreeSub(self, 0x10c, actor_addr);

    const u32 val_3c0 = detail::readGlobal<u32>(0x101203c0u);
    detail::writeField<u32>(self, 0x194, val_3c0);
    detail::writeField<u32>(self, 0x198, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x19c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x1a0, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x1a4, detail::readGlobal<u32>(0x10549de8u));
    detail::writeField<u32>(self, 0x1a8, detail::readGlobal<u32>(0x10549decu));
    detail::writeField<u32>(self, 0x1ac, detail::readGlobal<u32>(0x10549df0u));
    detail::writeField<u32>(self, 0x1b0, val_3c0);
    detail::writeField<u32>(self, 0x1b4, val_3c0);
    detail::writeField<u8>(self, 0x1b8, 0u);
    detail::writeField<u8>(self, 0x1b9, 0u);
    detail::writeField<u8>(self, 0x1ba, 0u);
    detail::writeField<u32>(self, 0x1bc, 0u);
    detail::writeField<u32>(self, 0x1c0, 0u);
    detail::writeField<u32>(self, 0x1c4, 0u);
    return self;
}

bool LumberjackFallenTree::init_(sead::Heap* heap) {
    u32 ok = 1u;
    if (static_cast<s32>(*rawPtr(mLumberjackType_a)) == 1) {
        void* mem = botw::abi::call<void*>(0x0308e5a0u, 0x14u, heap, 4u);
        void* helper = mem ? botw::abi::call<void*>(0x02afbd18u, mem) : nullptr;
        mTerrorHelper = helper;
        if (helper != nullptr) {
            ok = virtualCall<u32>(helper, 0x10u, 1u, heap, rawPtr(mActor)) & 1u;
        }
    }
    const u32 base_ok = botw::abi::call<u32>(0x027327b8u, this, heap);
    return (ok & base_ok) != 0u;
}

void LumberjackFallenTree::calc_() {
    void* const actor = rawPtr(mActor);
    void* const rigid_body = rawPtr(fieldAt<gptr<void>>(actor, 0xf4u));

    s32 ground_mat = -1;
    if (void* const ground_obj = botw::abi::call<void*>(0x02b62bc8u, actor))
        ground_mat = virtualCall<s32>(ground_obj, 0x1cu, 7u);

    const bool has_actor_flag = fieldAt<u8>(actor, 0x437u) != 0u;
    bool should_to_log = false;

    const f32 up_x = static_cast<f32>(fieldAt<be<f32>>(actor, 0x1fcu));
    const f32 up_y = static_cast<f32>(fieldAt<be<f32>>(actor, 0x20cu));
    const f32 up_z = static_cast<f32>(fieldAt<be<f32>>(actor, 0x21cu));
    const f32 xy_dot = static_cast<f32>(static_cast<f32>(mBaseUp.x) * up_x) +
                       static_cast<f32>(static_cast<f32>(mBaseUp.y) * up_y);
    f32 cos_dot = std::fmaf(static_cast<f32>(mBaseUp.z), up_z, xy_dot);
    bool is_hit_something = false;

    const f32 max_cos =
        botw::abi::call<f32>(0x04210d48u, static_cast<f32>(*rawPtr(mMaxCheckAng_s)));
    if (!(cos_dot > max_cos))
        cos_dot = botw::abi::call<f32>(0x04210d48u, static_cast<f32>(*rawPtr(mMaxCheckAng_s)));

    const char* const to_log_name = rodataStr<0x10120414u>("丸太化");
    if (isNotCurrentChildRaw(this, to_log_name) && rigid_body != nullptr) {
        botw::GuestLocal<sead::Vector3f> hit_pos;
        *hit_pos = botw::global_at<sead::Vector3f, 0x10549dd0u>();
        botw::GuestLocal<sead::Vector3f> ang_vel;
        botw::abi::call<void>(0x03488be0u, ang_vel.ptr(), rigid_body);
        const f32 ang_speed = botw::abi::call<f32>(0x03c6fcf0u, ang_vel.ptr());

        if (mHasBonePair != 0u) {
            void* const bone_ptr = rawPtr(mBonePairPtr);
            if (bone_ptr == nullptr || static_cast<u32>(fieldAt<be<u32>>(bone_ptr, 0x0cu)) !=
                                           static_cast<u32>(mBonePairToken)) {
                botw::abi::call<void>(0x02732c60u, this);
            }
            if (ang_speed < 0.001f) {
                const s32 prev_count = static_cast<s32>(mStopCount);
                mStopCount = prev_count + 1;
                if (prev_count > 3)
                    botw::abi::call<void>(0x02732f34u, this);
            }
        }

        scanCollisionHits(actor, 0x02c1b6c0u, 0x02c1b788u, 0x02c1b74cu, mCheckDis_s, hit_pos.ptr(),
                          &is_hit_something);
        if (!is_hit_something) {
            scanCollisionHits(actor, 0x02c1b5c4u, 0x02c1b68cu, 0x02c1b650u, mCheckDis_s,
                              hit_pos.ptr(), &is_hit_something);
        }

        if (is_hit_something && static_cast<bool>(*rawPtr(mIsCheckHeight_s))) {
            botw::GuestLocal<sead::Vector3f> actor_pos;
            actor_pos->x = fieldAt<be<f32>>(actor, 0x204u);
            actor_pos->y = fieldAt<be<f32>>(actor, 0x214u);
            actor_pos->z = fieldAt<be<f32>>(actor, 0x224u);

            botw::GuestLocal<LocalStorage<0x30u>> inv_mtx;
            botw::abi::call<void>(0x03c6ff74u, reinterpret_cast<const u8*>(actor) + 0x1f8u,
                                  inv_mtx.ptr());
            botw::abi::call<void>(0x03c6fe08u, inv_mtx.ptr(), hit_pos.ptr(), hit_pos.ptr());
            botw::abi::call<void>(0x03c6fe08u, inv_mtx.ptr(), actor_pos.ptr(), actor_pos.ptr());
            if (static_cast<f32>(hit_pos->y) - static_cast<f32>(actor_pos->y) <
                static_cast<f32>(mCheckHeight)) {
                is_hit_something = false;
            }
        }

        if (is_hit_something || has_actor_flag) {
            mHasLanded = 1u;
            const f32 threshold = cos_dot * static_cast<f32>(*rawPtr(mToLogAngVel_s));
            if (!(ang_speed < threshold))
                should_to_log = true;
            botw::abi::call<void>(0x02732f34u, this);
        }

        bool check_lin_vel = is_hit_something;
        if (!is_hit_something) {
            botw::GuestLocal<LocalStorage<0x30u>> body_mtx;
            botw::abi::call<void>(0x03488a84u, body_mtx.ptr(), rigid_body);
            check_lin_vel = static_cast<f32>(fieldAt<be<f32>>(body_mtx.ptr(), 0x14u)) < 0.9f;
        }
        if (check_lin_vel) {
            botw::GuestLocal<sead::Vector3f> lin_vel;
            botw::abi::call<void>(0x03488b40u, lin_vel.ptr(), rigid_body);
            if (botw::abi::call<f32>(0x03c6fcf0u, lin_vel.ptr()) < 0.01f)
                should_to_log = true;
        }

        if (void* const sub_450 = rawPtr(fieldAt<gptr<void>>(actor, 0x450u)))
            fieldAt<u8>(sub_450, 0x63u) = is_hit_something ? 0u : 2u;
    }

    bool is_special_ground = false;
    if (mHasLanded != 0u) {
        if (static_cast<u32>(ground_mat - 29) <= 2u) {
            is_special_ground = true;
            should_to_log = true;
        }
    }

    bool keep_terror = false;
    if (isNotCurrentChildRaw(this, to_log_name)) {
        keep_terror = true;
    } else if (mIsTerrorRegistered != 0u && mHasLanded != 0u) {
        const be<f32>* const time_limit_ptr = rawPtr(mTerrorUnregistTimelimit_s);
        const void* const world_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
        const u32 tid = botw::abi::call<u32>(0x04005070u);
        const f32 dt = getWorldDeltaTime(world_mgr, tid);
        if (botw::abi::call<bool>(0x02034490u, &mTerrorTimer, static_cast<f32>(*time_limit_ptr),
                                  dt)) {
            botw::abi::call<void>(0x02732934u, this, 0u);
            mIsTerrorRegistered = 0u;
        }
    }

    if (void* const terror = rawPtr(mTerrorHelper))
        virtualCall<void>(terror, 0x10u, 5u, static_cast<u32>(keep_terror));

    if (keep_terror) {
        botw::abi::call<void>(0x02732fe4u, this);
    } else {
        botw::abi::call<void>(0x0273305cu, this);
    }

    if (isNotCurrentChildRaw(this, to_log_name)) {
        const auto* const sub_type = FallenTreeSubActorTypeNode::get();
        const bool is_sub_type = virtualCall<bool>(actor, 0xe8u, 0u, sub_type);
        const bool is_ready =
            is_sub_type && actor != nullptr && virtualCall<bool>(actor, 0xe8u, 184u);
        if (is_ready || should_to_log)
            botw::abi::call<void>(0x02732c08u, this);
        return;
    }

    const void* const life_ptr = virtualCall<const void*>(actor, 0xe8u, 86u);
    const bool is_life_depleted =
        life_ptr != nullptr && static_cast<s32>(fieldAt<be<s32>>(life_ptr, 0x0u)) <= 0;
    if (!is_life_depleted && !is_special_ground)
        return;

    botw::abi::call<void>(0x03c6fdb4u, reinterpret_cast<const u8*>(actor) + 0x1f8u, &mDropPos,
                          &mDropPos);
    botw::abi::call<void>(0x02b70518u, actor, rawPtr(mForceSetDropPos_a), &mDropPos);
    if (void* const sub_43c = virtualCall<void*>(actor, 0xe8u, 134u))
        fieldAt<be<u32>>(sub_43c, 0x4u) = 1u;
    botw::abi::call<void>(0x0294ba9cu, actor, 0u);
}

bool LumberjackFallenTree::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca7cu, 0x1048ca78u, 0x101202f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101202a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10120298u>>(type);
}

void LumberjackFallenTree::loadParams_() {
    getStaticParam(&mToLogAngVel_s, "ToLogAngVel");
    getStaticParam(&mMaxCheckAng_s, "MaxCheckAng");
    getStaticParam(&mCheckDis_s, "CheckDis");
    getStaticParam(&mCheckHeightRate_s, "CheckHeightRate");
    getStaticParam(&mTerrorRegistAng_s, "TerrorRegistAng");
    getStaticParam(&mTerrorUnregistTimelimit_s, "TerrorUnregistTimelimit");
    getStaticParam(&mNoiseLevel_s, "NoiseLevel");
    getStaticParam(&mIsCheckHeight_s, "IsCheckHeight");
    getStaticParam(&mTerrorOffsetPos4Falling_s, "TerrorOffsetPos4Falling");
    getAITreeVariable(&mLumberjackType_a, "LumberjackType");
    getAITreeVariable(&mForceSetDropPos_a, "ForceSetDropPos");
    getAITreeVariable(&mMoveDirection_a, "MoveDirection");
}

bool LumberjackFallenTree::hasUpdateForPreDeleteCb() { return true; }

BOTW_EXPORT(0x027322d4, &LumberjackFallenTree::construct);
BOTW_EXPORT(0x02732810, &LumberjackFallenTree::init_);
BOTW_EXPORT(0x027330b4, &LumberjackFallenTree::calc_);
BOTW_EXPORT(0x0273457c, &LumberjackFallenTree::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02733ae4, &LumberjackFallenTree::loadParams_);

BOTW_EXPORT(0x02734638, &LumberjackFallenTree::hasUpdateForPreDeleteCb);

} // namespace uking::ai
