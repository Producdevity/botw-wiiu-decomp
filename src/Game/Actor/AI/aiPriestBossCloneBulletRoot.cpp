#include <atomic>
#include <bit>

#include "Game/Actor/AI/aiPriestBossCloneBulletRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

constexpr f32 kEpsilon = 1.1920928955078125e-07f;
constexpr f32 kDampBase = 0.949999988079071f;
constexpr u32 kParamPackEntryCount = 32u;
constexpr u32 kParamPackEntrySize = 52u;
constexpr u32 kCloneParamPackCtor = 0x02814700u;
constexpr u32 kCloneParamPackDtor = 0x0281479cu;
constexpr u32 kSetVectorParamCallback = 0x02814698u;
constexpr u32 kApplyParamRecursive = 0x02814850u;
constexpr u32 kBuildLookAtMtx = 0x02813718u;
constexpr u32 kGetCurrentCoreId = 0x04005070u;
constexpr u32 kMemoryBarrier = 0x04005140u;

using CloneActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1013cd54u>;
using MetaUnitTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486fbcu, 0x1048712cu, 0x1013cdc4u>;

struct CloneBulletActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mPhysics{};
    BOTW_PAD(0xf8, 0x10c);
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ{};
    BOTW_PAD(0x228, 0x34);
    sead::Vector3f mForwardOrAnchor{};
    BOTW_PAD(0x268, 0xfc);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0x2c);
    gptr<void> mSub394{};
};
BOTW_CHECK_OFFSET(CloneBulletActorView, mPhysics, 0xf4);
BOTW_CHECK_OFFSET(CloneBulletActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(CloneBulletActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(CloneBulletActorView, mPosZ, 0x224);
BOTW_CHECK_OFFSET(CloneBulletActorView, mForwardOrAnchor, 0x25c);
BOTW_CHECK_OFFSET(CloneBulletActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(CloneBulletActorView, mSub394, 0x394);

struct CloneActorRefLocal {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(CloneActorRefLocal, 0x0c);

struct CloneParamPackLocal {
    u8 entries[kParamPackEntryCount * kParamPackEntrySize]{};
    be<u32> count{};
};
BOTW_CHECK_SIZE(CloneParamPackLocal, 0x684);

struct CloneParamCallback {
    be<s16> delta{};
    be<s16> vtableIdx{};
    be<u32> fn{};
};
BOTW_CHECK_SIZE(CloneParamCallback, 0x08);

struct CloneMtx34f {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(CloneMtx34f, 0x30);

struct CloneActorLinkView {
    gptr<void> mgr{};
    be<s32> id{};
    u8 flag{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(CloneActorLinkView, 0x0c);

struct CloneDeltaMgrView {
    BOTW_PAD(0x00, 0xc0);
    gptr<const be<f32>> deltaTimes[3]{};
};
BOTW_CHECK_OFFSET(CloneDeltaMgrView, deltaTimes, 0xc0);

f32 getCoreDeltaTime() {
    auto* mgr =
        reinterpret_cast<CloneDeltaMgrView*>(rawPtr(botw::global_at<gptr<void>, 0x1047c258u>()));
    const u32 core_id = botw::abi::call<u32>(kGetCurrentCoreId);
#if BOTW_GUEST_LAYOUT
    const u32 slot = static_cast<u32>(*botw::guest_to_host<be<u32>>(0x1054aba0u + (core_id << 2)));
#else
    const u32 slot =
        (core_id < 3u) ? static_cast<u32>(botw::global_at<be<u32>[3], 0x1054aba0u>()[core_id]) : 0u;
#endif
    const u32 idx = (slot < 3u) ? slot : 0u;
    return static_cast<f32>(*rawPtr(mgr->deltaTimes[idx]));
}

void acquireCloneActorRef(const void* link_ptr, CloneActorRefLocal* out_ref) {
    out_ref->flag0 = 0u;
    out_ref->ptr4 = 0u;
    out_ref->flag8 = 0u;
    const auto* link = static_cast<const CloneActorLinkView*>(link_ptr);
    if (static_cast<s32>(link->id) == -1) {
        botw::abi::call<void>(0x031f9dc0u, out_ref, nullptr);
        return;
    }
    void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
    void* obj = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr), static_cast<s32>(link->id),
                                       link->flag);
    if (obj != nullptr) {
        void* cast_actor = dynamicCast<CloneActorTypeNode>(obj, 0xe8u);
        botw::abi::call<void>(0x031f9dc0u, out_ref, cast_actor);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);
}

void resetPhysicsVelocity(void* actor) {
    if (void* body = botw::abi::call<void*>(0x03798e3cu, actor)) {
        const void* vec = &botw::global_at<u8, 0x10549dd0u>();
        botw::abi::call<void>(0x03489708u, body, vec, kEpsilon);
        botw::abi::call<void>(0x03489868u, body, vec, kEpsilon);
    }
}

void applyCloneLookAt(void* self, void* actor, const void* from, const void* to) {
    botw::GuestLocal<CloneMtx34f> out_mtx;
    botw::abi::call<void>(kBuildLookAtMtx, self, out_mtx.ptr(), from, to);
    virtualCall<void>(actor, 0xe8u, 84u, out_mtx.ptr(), 1u);
    botw::abi::call<void>(0x037b4ddcu, actor);
}

sead::Vector3f readActorPos(const CloneBulletActorView* actor) {
    sead::Vector3f pos;
    pos.x = actor->mPosX;
    pos.y = actor->mPosY;
    pos.z = actor->mPosZ;
    return pos;
}

sead::Vector3f stepPositionToward(const sead::Vector3f& cur_pos, const sead::Vector3f& target_pos) {
    const f32 damp_dt = getCoreDeltaTime();
    const f32 damp = 1.0f - botw::abi::call<f32>(0x0421067cu, kDampBase, damp_dt);
    const f32 max_speed = getCoreDeltaTime();
    const f32 min_dist = getCoreDeltaTime() * 0.0f;

    sead::Vector3f diff;
    diff.x = target_pos.x - cur_pos.x;
    diff.y = target_pos.y - cur_pos.y;
    diff.z = target_pos.z - cur_pos.z;

    botw::GuestLocal<sead::Vector3f> diff_local(diff);
    const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, diff_local.ptr());
    if (!(dist > min_dist))
        return target_pos;

    const f32 scaled = botw::abi::call<f32>(0x03c6fcf0u, diff_local.ptr()) * damp;
    if (scaled > max_speed) {
        const f32 sq_len = std::fma(diff.z, diff.z, std::fma(diff.x, diff.x, diff.y * diff.y));
        if (sq_len > 0.0f) {
            const f32 inv_len = invSqrt(sq_len) * max_speed;
            diff.x = diff.x * inv_len;
            diff.y = diff.y * inv_len;
            diff.z = diff.z * inv_len;
        }
    } else if (scaled < min_dist) {
        const f32 sq_len = std::fma(diff.z, diff.z, std::fma(diff.x, diff.x, diff.y * diff.y));
        if (sq_len > 0.0f) {
            const f32 inv_len = invSqrt(sq_len) * min_dist;
            diff.x = diff.x * inv_len;
            diff.y = diff.y * inv_len;
            diff.z = diff.z * inv_len;
        }
    } else {
        diff.x = diff.x * damp;
        diff.y = diff.y * damp;
        diff.z = diff.z * damp;
    }

    sead::Vector3f next_pos;
    next_pos.x = cur_pos.x + diff.x;
    next_pos.y = cur_pos.y + diff.y;
    next_pos.z = cur_pos.z + diff.z;
    return next_pos;
}

void setTargetPosRecursive(void* node, const sead::Vector3f* target_pos,
                           const sead::SafeString* key_name, const CloneParamCallback& cb) {
    while (node != nullptr) {
        const u8 flags = fieldAt<u8>(node, 0x0bu);
        if ((flags & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(node, 0x0cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                void* child = virtualCall<void*>(node, 0x0cu, 29u, i);
                botw::GuestLocal<CloneParamCallback> cb_local(cb);
                botw::abi::call<void>(kApplyParamRecursive, child, target_pos, key_name,
                                      cb_local.ptr());
            }
            return;
        }
        botw::abi::call<void>(kSetVectorParamCallback, static_cast<u8*>(node) + 0x04u, target_pos,
                              key_name);
        if ((fieldAt<u8>(node, 0x0bu) & 0x10u) == 0u)
            return;
        node = virtualCall<void*>(node, 0x0cu, 25u);
    }
}

} // namespace

PriestBossCloneBulletRoot* PriestBossCloneBulletRoot::construct(PriestBossCloneBulletRoot* self,
                                                                const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PriestBossCloneBulletRoot*>(kOperatorNew, 0xc0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fe7bcu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1013ce38u);

    fieldAt<be<u32>>(self, 0x24u) = 0u;
    const u32 val_cdd4 = static_cast<u32>(botw::global_at<be<u32>, 0x1013cdd4u>());
    fieldAt<be<u32>>(self, 0x28u) = val_cdd4;
    fieldAt<be<u32>>(self, 0x2cu) = val_cdd4;
    fieldAt<be<u32>>(self, 0x30u) = val_cdd4;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x34u);

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x40u);
    fieldAt<be<u32>>(self, 0x4cu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x50u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x54u) = 0u;
    fieldAt<be<u32>>(self, 0x58u) = 0u;
    fieldAt<u8>(self, 0x5cu) = 0u;
    fieldAt<be<u32>>(self, 0x60u) = 0x101ad590u;

    fieldAt<be<u32>>(self, 0x64u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x68u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x74u);
    fieldAt<be<u32>>(self, 0x8cu) = 0u;
    fieldAt<be<u32>>(self, 0x90u) = 0u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x94u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x98u) = 0x080000d5u;
    fieldAt<u8>(self, 0x9cu) = 0u;
    fieldAt<be<u32>>(self, 0xa0u) = 0x1013cd9cu;
    fieldAt<be<u32>>(self, 0xa4u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xa8u);
    fieldAt<u8>(self, 0xb4u) = 0u;
    fieldAt<be<u32>>(self, 0xb8u) = 0u;

    fieldAt<u8>(self, 0xbcu) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool PriestBossCloneBulletRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

void PriestBossCloneBulletRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027fea30u, this, params);
    botw::abi::call<void>(0x02c1a75cu, rawPtr(mActor));
    aiChangeChildRaw(this, rodataStr<0x1013cde4u>("\345\276\205\346\251\237"));
    mLifeTimer = 360.0f;
    mField30 = -1.0f;
    mMaxLifeTimer = 360.0f;
    mHasPendingTarget = 0u;
    botw::abi::call<void>(0x0378da14u, mSubobject40);
    virtualCallThis<void>(this, 0x60u, 2u, mSubobject40);
    mIsActive = 0u;
    auto* actor = reinterpret_cast<CloneBulletActorView*>(rawPtr(mActor));
    if (void* phys = rawPtr(actor->mPhysics)) {
        botw::GuestLocal<be<u32>> layer(14u);
        const u32 mask = botw::abi::call<u32>(0x034b9fb0u, 0u, layer.ptr());
        const u32 handle = botw::abi::call<u32>(0x03487148u, phys);
        botw::GuestLocal<be<u32>> handle_local(handle);
        botw::abi::call<void>(0x034877bcu, phys, handle_local.ptr(), mask);
        botw::abi::call<void>(0x03489294u, phys, 0u);
    }
    resetPhysicsVelocity(rawPtr(mActor));
    auto* actor2 = reinterpret_cast<CloneBulletActorView*>(rawPtr(mActor));
    actor2->mFlags364 = static_cast<u32>(actor2->mFlags364) & ~0x20u;
}

void PriestBossCloneBulletRoot::clearPendingTarget_() {
    mHasPendingTarget = 0u;
    botw::abi::call<void>(0x0378da14u, mSubobject40);
    virtualCallThis<void>(this, 0x60u, 2u, mSubobject40);
}

void PriestBossCloneBulletRoot::updateLifeTimer_() {
    botw::abi::call<void>(0x037924b4u, &mLifeTimer);
    if (!(static_cast<f32>(mLifeTimer) > kEpsilon))
        botw::abi::call<void>(0x0378a24cu, rawPtr(mActor), 0u);
}

void PriestBossCloneBulletRoot::updateWaitingTarget_() {
    resetPhysicsVelocity(rawPtr(mActor));

    botw::GuestLocal<CloneActorRefLocal> target_ref;
    botw::abi::call<void>(0x0378dc60u, mTargetLink, mPendingLink);
    acquireCloneActorRef(mTargetLink, target_ref.ptr());
    const auto* resolved = botw::abi::call<const sead::Vector3f*>(0x030e3fb0u, target_ref.ptr());
    botw::GuestLocal<sead::Vector3f> target_pos(*resolved);

    auto* actor = reinterpret_cast<CloneBulletActorView*>(rawPtr(mActor));
    botw::GuestLocal<sead::Vector3f> actor_pos(readActorPos(actor));

    botw::GuestLocal<CloneActorRefLocal> unit_ref;
    unit_ref->flag0 = 0u;
    unit_ref->ptr4 = 0u;
    unit_ref->flag8 = 0u;
    void* unit = dynamicCast<MetaUnitTypeNode>(rawPtr(*rawPtr(mMetaUnitPtr)), 0x0u);
    if (unit != nullptr && botw::abi::call<u32>(0x02b481a0u, unit, 1u, unit_ref.ptr()) != 0u) {
        const auto* mtx = botw::abi::call<const CloneMtx34f*>(0x030e3a9cu, unit_ref.ptr());
        botw::GuestLocal<sead::Vector3f> facing;
        facing->x = mtx->m[0][2];
        facing->y = mtx->m[1][2];
        facing->z = mtx->m[2][2];
        applyCloneLookAt(this, rawPtr(mActor), facing.ptr(), actor_pos.ptr());
    }

    botw::GuestLocal<CloneParamPackLocal> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), kParamPackEntryCount, kParamPackEntrySize,
                          kCloneParamPackCtor);
    pack->count = 0u;
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013ce0cu>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), target_pos.ptr(), key.ptr(), -1);
    clearPendingTarget_();
    aiChangeChildRaw(this, rodataStr<0x1013ce04u>("\345\217\227\344\277\241"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), kParamPackEntryCount, kParamPackEntrySize,
                          kCloneParamPackDtor, 0u, 0u);
    botw::abi::call<void>(0x031f9d70u, unit_ref.ptr(), 2u);
    botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
}

void PriestBossCloneBulletRoot::stepTowardTarget_() {
    const sead::Vector3f target_pos = mPendingPos;
    auto* actor = reinterpret_cast<CloneBulletActorView*>(rawPtr(mActor));
    const sead::Vector3f cur_pos = readActorPos(actor);
    botw::GuestLocal<sead::Vector3f> next_pos(stepPositionToward(cur_pos, target_pos));
    if (void* phys = rawPtr(actor->mPhysics))
        botw::abi::call<void>(0x0348a4bcu, phys, next_pos.ptr(), 1u, kEpsilon);
}

void PriestBossCloneBulletRoot::updateReceivedTarget_() {
    botw::GuestLocal<CloneActorRefLocal> target_ref;
    acquireCloneActorRef(mTargetLink, target_ref.ptr());
    const auto* resolved = botw::abi::call<const sead::Vector3f*>(0x030e3fb0u, target_ref.ptr());
    botw::GuestLocal<sead::Vector3f> target_pos(*resolved);

    void* root_child = virtualCall<void*>(this, 0x0cu, 25u);
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1013ce0cu>("TargetPos"));
    CloneParamCallback cb{};
    cb.delta = 0;
    cb.vtableIdx = -1;
    cb.fn = kSetVectorParamCallback;
    setTargetPosRecursive(root_child, target_pos.ptr(), key.ptr(), cb);

    auto* actor = reinterpret_cast<CloneBulletActorView*>(rawPtr(mActor));
    botw::GuestLocal<sead::Vector3f> actor_pos(readActorPos(actor));
    applyCloneLookAt(this, actor, &actor->mForwardOrAnchor, actor_pos.ptr());
    botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
}

void PriestBossCloneBulletRoot::lockMsg_() {
    static_assert(sizeof(mMsgLock) == sizeof(u32));
    static_assert(alignof(decltype(mMsgLock)) >= std::atomic_ref<u32>::required_alignment);
    const u32 unlocked = std::bit_cast<u32>(be<u32>(0u));
    const u32 locked = std::bit_cast<u32>(be<u32>(1u));
    std::atomic_ref<u32> lock_word(*reinterpret_cast<u32*>(&mMsgLock));
    while (lock_word.load(std::memory_order_acquire) == locked) {
    }
    u32 expected = unlocked;
    while (!lock_word.compare_exchange_weak(expected, locked, std::memory_order_acquire,
                                            std::memory_order_relaxed)) {
        expected = unlocked;
    }
}

void PriestBossCloneBulletRoot::unlockMsg_() {
    const u32 unlocked = std::bit_cast<u32>(be<u32>(0u));
    const u32 locked = std::bit_cast<u32>(be<u32>(1u));
    std::atomic_ref<u32> lock_word(*reinterpret_cast<u32*>(&mMsgLock));
    u32 expected = locked;
    while (!lock_word.compare_exchange_weak(expected, unlocked, std::memory_order_release,
                                            std::memory_order_relaxed)) {
        expected = locked;
    }
}

void PriestBossCloneBulletRoot::updateActivationState_() {
    auto* actor = reinterpret_cast<CloneBulletActorView*>(rawPtr(mActor));
    if (static_cast<u8>(mIsActive) == 0u) {
        if (botw::abi::call<u32>(0x02c1b6c0u, actor, 0u) == 0u)
            return;
        mIsActive = 1u;
        if (void* target_dir = botw::abi::call<void*>(0x02c1b74cu, actor, 0u)) {
            auto* cur_actor = reinterpret_cast<CloneBulletActorView*>(rawPtr(mActor));
            applyCloneLookAt(this, cur_actor, &cur_actor->mForwardOrAnchor, target_dir);
        }
        if (void* body = botw::abi::call<void*>(0x03798e3cu, rawPtr(mActor))) {
            const void* vec = &botw::global_at<u8, 0x10549dd0u>();
            botw::abi::call<void>(0x03489708u, body, vec, kEpsilon);
            botw::abi::call<void>(0x03489868u, body, vec, kEpsilon);
            botw::abi::call<void>(0x03489294u, body, 1u);
        }
        void* unit = dynamicCast<MetaUnitTypeNode>(rawPtr(*rawPtr(mMetaUnitPtr)), 0x0u);
        if (unit == nullptr)
            return;
        lockMsg_();
        mMsgType = 3u;
        mMsgFlag = 1u;
        botw::abi::call<void>(0x0378dce8u, mMsgLink, rawPtr(mActor), 0u);
        botw::abi::call<void>(kMemoryBarrier);
        unlockMsg_();

        botw::GuestLocal<CloneActorRefLocal> ref;
        ref->flag0 = 0u;
        ref->ptr4 = 0u;
        ref->flag8 = 0u;
        if (botw::abi::call<u32>(0x02b480a8u, unit, ref.ptr()) != 0u) {
            void* msg_target = botw::abi::call<void*>(0x030e0414u, ref.ptr());
            botw::abi::call<void>(0x02b38984u, mMsgReceiver, msg_target, 1u);
        }
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        return;
    }

    if (void* sub = rawPtr(actor->mSub394))
        botw::abi::call<void>(0x0370e628u, sub, 0u, 0u, 0.0f);
    void* unit = dynamicCast<MetaUnitTypeNode>(rawPtr(*rawPtr(mMetaUnitPtr)), 0x0u);
    if (unit != nullptr && botw::abi::call<u32>(0x02b49000u, unit, rawPtr(mActor)) != 0u) {
        auto* cur_actor = reinterpret_cast<CloneBulletActorView*>(rawPtr(mActor));
        cur_actor->mFlags364 = static_cast<u32>(cur_actor->mFlags364) | 0x20u;
        botw::abi::call<void>(0x0378a24cu, cur_actor, 0u);
    }
}

void PriestBossCloneBulletRoot::calc_() {
    botw::abi::call<void>(0x027fea34u, this);
    if (aiIsCurrentChildRaw(this, rodataStr<0x1013cdfcu>("\345\276\205\346\251\237"))) {
        if (static_cast<u8>(mHasPendingTarget) != 0u) {
            const s32 pending_mode = static_cast<s32>(mPendingMode);
            if (pending_mode == 1)
                updateWaitingTarget_();
            else if (pending_mode == 0)
                stepTowardTarget_();
        }
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1013ce04u>("\345\217\227\344\277\241"))) {
        updateReceivedTarget_();
    }

    updateLifeTimer_();
    updateActivationState_();
    if (static_cast<u8>(mHasPendingTarget) != 0u)
        clearPendingTarget_();
}

void PriestBossCloneBulletRoot::leave_() { botw::abi::call<void>(0x027fea38u, this); }

bool PriestBossCloneBulletRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d31cu, 0x1048d318u, 0x1013cdb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013cd44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013cd34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013cd24u>>(type);
}

BOTW_EXPORT(0x0281326c, &PriestBossCloneBulletRoot::construct);
BOTW_EXPORT(0x028135bc, &PriestBossCloneBulletRoot::init_);
BOTW_EXPORT(0x028135c0, &PriestBossCloneBulletRoot::enter_);
BOTW_EXPORT(0x0281392c, &PriestBossCloneBulletRoot::calc_);
BOTW_EXPORT(0x028145a4, &PriestBossCloneBulletRoot::leave_);
BOTW_EXPORT(0x0281499c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028149d8, &aiPostLeave);
BOTW_EXPORT(0x02814a40, &PriestBossCloneBulletRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
