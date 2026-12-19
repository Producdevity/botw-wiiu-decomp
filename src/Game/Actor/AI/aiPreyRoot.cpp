// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPreyRoot.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10139814u>;

struct PreySub3B0View {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mFlags0C{};
};
BOTW_CHECK_OFFSET(PreySub3B0View, mFlags0C, 0x0c);

struct PreyActorView {
    BOTW_PAD(0x00, 0x54);
    be<u8> mField54{};
    BOTW_PAD(0x55, 0x0f);
    be<u32> mFlags64{};
    BOTW_PAD(0x68, 0x348);
    gptr<const PreySub3B0View> mSub3B0{};
    BOTW_PAD(0x3b4, 0x88);
    be<u32> mField43C{};
};
BOTW_CHECK_OFFSET(PreyActorView, mField54, 0x54);
BOTW_CHECK_OFFSET(PreyActorView, mFlags64, 0x64);
BOTW_CHECK_OFFSET(PreyActorView, mSub3B0, 0x3b0);
BOTW_CHECK_OFFSET(PreyActorView, mField43C, 0x43c);

struct PreyRootSubView {
    BOTW_PAD(0x00, 0x100);
    be<u32> mField100{};
};
BOTW_CHECK_OFFSET(PreyRootSubView, mField100, 0x100);

#if BOTW_GUEST_LAYOUT
void initCallback20(void* base, u32 offset, u32 vtable) {
    for (u32 off = 0u; off <= 0x0cu; off += 4u)
        fieldAt<be<u32>>(base, offset + off) = 0u;
    fieldAt<be<u32>>(base, offset + 0x10u) = vtable;
}

void initVec3U32(void* base, u32 offset, u32 word) {
    fieldAt<be<u32>>(base, offset) = word;
    fieldAt<be<u32>>(base, offset + 4u) = word;
    fieldAt<be<u32>>(base, offset + 8u) = word;
}
#endif

} // namespace

PreyRoot* PreyRoot::construct(PreyRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PreyRoot*>(kOperatorNew, 0x14cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10139b60u);

    for (u32 off = 0x20u; off <= 0x4cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    initCallback20(self, 0x50u, 0x10139ae8u);
    fieldAt<be<u32>>(self, 0x64u) = actor_raw;

    initCallback20(self, 0x68u, 0x10139b10u);
    initCallback20(self, 0x7cu, 0x10139b38u);

    const u32 actor_raw2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    initCallback20(self, 0x90u, 0x10139ac0u);
    fieldAt<be<u32>>(self, 0xa4u) = actor_raw2;

    fieldAt<be<u32>>(self, 0xc8u) = 0x1013977cu;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xa8u);
    fieldAt<be<u32>>(self, 0xb4u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xb8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xbcu) = 0u;
    fieldAt<be<u32>>(self, 0xc0u) = 0u;
    fieldAt<u8>(self, 0xc4u) = 0u;
    fieldAt<be<u32>>(self, 0xccu) = 0x01800004u;
    fieldAt<u8>(self, 0xd0u) = 0u;
    fieldAt<be<u32>>(self, 0xc8u) = 0x101ad3d8u;

    fieldAt<be<u32>>(self, 0xd4u) = 0u;
    const u32 f_zero = static_cast<u32>(botw::global_at<be<u32>, 0x10139824u>());
    initVec3U32(self, 0xd8u, f_zero);
    initVec3U32(self, 0xe4u, f_zero);
    botw::abi::call<void>(0x03793f2cu, reinterpret_cast<u8*>(self) + 0xf0u);
    initVec3U32(self, 0xfcu, f_zero);
    botw::abi::call<void>(0x02b52600u, reinterpret_cast<u8*>(self) + 0x108u,
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    initVec3U32(self, 0x134u, f_zero);

    if (static_cast<s32>(botw::global_at<be<s32>, 0x10485d38u>()) == 0) {
        botw::global_at<be<s32>, 0x10485d38u>() = 1;
        botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
    }
    fieldAt<be<u32>>(self, 0x140u) = static_cast<u32>(botw::global_at<be<u32>, 0x10486b1cu>());
    fieldAt<be<u32>>(self, 0x144u) = f_zero;
    fieldAt<u8>(self, 0x148u) = 0u;
    fieldAt<u8>(self, 0x149u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool PreyRoot::init_(sead::Heap* heap) {
    (void)heap;
    void* enemy = dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xE8u);
    mEnemyD4 = enemy;
    return enemy != nullptr;
}

void PreyRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* enemy = rawPtr(mEnemyD4);
    if (enemy == nullptr) {
        aiSetFailed(this);
        return;
    }

    mCanGrab = botw::abi::call<u8>(0x03394870u, enemy, 0xff2ecb67u);
    if (void* sub38c = rawPtr(fieldAt<gptr<void>>(rawPtr(mEnemyD4), 0x38cu))) {
        botw::abi::call<void>(0x0317f638u, sub38c);
        const s32 type = fieldAt<be<s32>>(sub38c, 0x264u);
        fieldAt<be<u32>>(sub38c, 0x260u) = 0x00010201u;
        if (type == 32)
            fieldAt<be<u32>>(sub38c, 0x260u) = 0x00010211u;
    }

    void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mEnemyD4));
    void* nav = virtualCall<void*>(rawPtr(mEnemyD4), 0xe8u, 44u);
    if (phys != nullptr && nav != nullptr) {
        botw::GuestLocal<sead::Vector3f> offset;
        if (botw::abi::call<u32>(0x0330cb1cu, phys, 0u, 0u, offset.ptr()) != 0u) {
            const f32 ox = offset->x;
            const f32 oy = offset->y;
            const f32 oz = offset->z;
            if (ox == ox && oy == oy && oz == oz) {
                void* lock = static_cast<u8*>(nav) + 0x198u;
                botw::abi::call<void>(0x030bb668u, lock);
                fieldAt<be<f32>>(nav, 0x238u) = offset->x;
                fieldAt<be<f32>>(nav, 0x23cu) = offset->y;
                fieldAt<be<f32>>(nav, 0x240u) = offset->z;
                botw::abi::call<void>(0x030bb69cu, lock);
            }
        }
        botw::abi::call<void>(0x0344f14cu, phys, 1u);
        if (void* ctrl = rawPtr(fieldAt<gptr<void>>(rawPtr(mEnemyD4), 0xc28u))) {
            if (botw::abi::call<u32>(0x03394870u, rawPtr(mActor), 0xfa5c683eu) != 0u) {
                fieldAt<be<f32>>(ctrl, 0x24u) = 0.3490999937057495f;
                fieldAt<be<f32>>(ctrl, 0x28u) = -0.3490999937057495f;
                fieldAt<be<f32>>(ctrl, 0x2cu) = 0.06981000304222107f;
                fieldAt<be<f32>>(ctrl, 0x30u) = 0.06981000304222107f;
                botw::abi::call<void>(0x032e368cu, ctrl, 0.0f);
            } else {
                fieldAt<be<f32>>(ctrl, 0x24u) = 0.61080002784729f;
                fieldAt<be<f32>>(ctrl, 0x28u) = -0.61080002784729f;
                fieldAt<be<f32>>(ctrl, 0x2cu) = 0.10471999645233154f;
                fieldAt<be<f32>>(ctrl, 0x30u) = 0.10471999645233154f;
                botw::abi::call<void>(0x032e368cu, ctrl, 0.0f);
            }
        } else {
            botw::abi::call<void>(0x0344eb70u, phys, 0.0f);
        }
        if (static_cast<bool>(*rawPtr(mIsUseWeakForcePushOutside_s))) {
            auto& pflags = fieldAt<be<u32>>(phys, 0xe8u);
            pflags = static_cast<u32>(pflags) | 0x00080000u;
        }
    }

    botw::GuestLocal<sead::SafeString> grab_key(rodataStr<0x10139850u>("Grab"));
    if (mCanGrab != 0u) {
        botw::abi::call<void>(0x0339bd18u, rawPtr(mEnemyD4), grab_key.ptr());
    } else {
        botw::abi::call<void>(0x0339bd38u, rawPtr(mEnemyD4), grab_key.ptr());
    }

    if (virtualCall<void*>(rawPtr(mEnemyD4), 0xe8u, 130u) != nullptr) {
        void* sub130 = virtualCall<void*>(rawPtr(mEnemyD4), 0xe8u, 130u);
        botw::abi::call<void>(0x0331e264u, static_cast<u8*>(sub130) + 0x100u);
    }

    if (botw::abi::call<u32>(0x033983e0u, rawPtr(mEnemyD4)) != 0u) {
        if (void* res = botw::abi::call<void*>(0x02c199c0u, rawPtr(mEnemyD4))) {
            auto& f18 = fieldAt<be<u32>>(res, 0x18u);
            f18 = static_cast<u32>(f18) | 0x10u;
        }
    }

    auto* self_bytes = reinterpret_cast<u8*>(this);
    botw::abi::call<void>(0x0294f720u, rawPtr(mEnemyD4), 0u, self_bytes + 0x50u);
    botw::abi::call<void>(0x0294f720u, rawPtr(mEnemyD4), 0u, self_bytes + 0x90u);
    botw::abi::call<void>(0x0294f720u, rawPtr(mEnemyD4), 1u, self_bytes + 0x68u);
    botw::abi::call<void>(0x027fb1f0u, this);

    void* e2 = rawPtr(mEnemyD4);
    if (rawPtr(fieldAt<gptr<void>>(e2, 0x330u)) != nullptr) {
        botw::GuestLocal<sead::SafeString> root_key(rodataStr<0x10139858u>("Root"));
        botw::abi::call<void>(0x0370e85cu, rawPtr(fieldAt<gptr<void>>(e2, 0x394u)), root_key.ptr());
    }

    void* e3 = rawPtr(mEnemyD4);
    void* root_ai = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x390u));
    if (root_ai != nullptr && static_cast<s32>(fieldAt<be<s32>>(root_ai, 0xacu)) == 10) {
        botw::abi::call<void>(0x02b7b4fcu, e3,
                              static_cast<s32>(*rawPtr(mCreateDeadConditionType_a)));
    }

    void* e4 = rawPtr(mEnemyD4);
    mForwardD8.x = fieldAt<be<f32>>(e4, 0x200u);
    mForwardD8.y = fieldAt<be<f32>>(e4, 0x210u);
    mForwardD8.z = fieldAt<be<f32>>(e4, 0x220u);
    mTimerF4 = 0.0f;
    mTimerF0 = 0.0f;
    botw::abi::call<void>(0x03713060u, rawPtr(fieldAt<gptr<void>>(e4, 0x394u)), 9u, 0u, 0.0f);
    botw::abi::call<void>(0x02b526e8u, mSub108);

    const f32 esc_time = *rawPtr(mEscapeForceEndTime_s);
    mEscapeTimer138 = esc_time;
    mEscapeTimer13C = -1.0f;
    mEscapeTimer134 = esc_time;
    virtualCall<void>(this, 0x0cu, 43u);

    botw::abi::call<void>(0x02b72550u, rawPtr(mEnemyD4));
    const f32 rnd = randomF32(globalRandom());
    mTimer104 = -1.0f;
    const f32 t = std::fmaf(rnd, 30.0f, 5.0f);
    mTimerFC = t;
    mTimer100 = t;

    const void* actor = rawPtr(mActor);
    mStartPosE4.x = fieldAt<be<f32>>(actor, 0x204u);
    mStartPosE4.y = fieldAt<be<f32>>(actor, 0x214u);
    mStartPosE4.z = fieldAt<be<f32>>(actor, 0x224u);
}

void PreyRoot::calc_() {
    auto* actor = reinterpret_cast<PreyActorView*>(rawPtr(mActor));
    if ((static_cast<u32>(actor->mSub3B0->mFlags0C) & 0x800u) == 0u) {
        virtualCall<void>(this, 0x0cu, 39u);
    }
    if (auto* sub = virtualCall<PreyRootSubView*>(rawPtr(mActor), 0xe8u, 130u)) {
        if (static_cast<u8>(actor->mField54) != 3u &&
            (static_cast<u32>(actor->mFlags64) & 1u) == 0u &&
            static_cast<u32>(actor->mField43C) != 0u) {
            sub->mField100 = 512u;
        }
    }
    botw::abi::call<void>(0x027fb8f4u, this);
    botw::abi::call<void>(0x027fbcd4u, this);
    virtualCall<void>(this, 0x0cu, 40u);
    virtualCall<void>(this, 0x0cu, 42u);
    botw::abi::call<void>(0x027fc1b4u, this);
    botw::abi::call<void>(0x037924b4u, &mTimerFC);
    if (!(static_cast<f32>(mTimerFC) > 1.1920928955078125e-07f)) {
        if (!botw::abi::call<bool>(0x0339bd88u, actor)) {
            botw::abi::call<void>(0x02b72550u, actor);
            mTimerFC = 30.0f;
            mTimer104 = -1.0f;
            mTimer100 = 30.0f;
        }
    }
}

void PreyRoot::leave_() {
    void* enemy = rawPtr(fieldAt<gptr<void>>(this, 0xD4u));
    if (fieldAt<gptr<void>>(enemy, 0xC28u) == nullptr) {
        if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)))
            botw::abi::call<void>(0x0344eb70u, phys, 1.0f);
    }

    auto* self_bytes = static_cast<u8*>(static_cast<void*>(this));
    botw::abi::call<void>(0x0294f828u, rawPtr(mActor), self_bytes + 0x50u);
    botw::abi::call<void>(0x0294f828u, rawPtr(mActor), self_bytes + 0x90u);
    botw::abi::call<void>(0x0294f828u, rawPtr(mActor), self_bytes + 0x68u);
    botw::abi::call<void>(0x027fc504u, this);
}

void PreyRoot::loadParams_() {
    getStaticParam(&mAfterEscapeForceEndState_s, "AfterEscapeForceEndState");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mEscapeForceEndTime_s, "EscapeForceEndTime");
    getStaticParam(&mIsCheckFreeFall_s, "IsCheckFreeFall");
    getStaticParam(&mIsCheckStuckConsiderY_s, "IsCheckStuckConsiderY");
    getStaticParam(&mIsUseWeakForcePushOutside_s, "IsUseWeakForcePushOutside");
    getStaticParam(&mIsEnableEscapeForceEndCheck_s, "IsEnableEscapeForceEndCheck");
    getAITreeVariable(&mCreateDeadConditionType_a, "CreateDeadConditionType");
    getAITreeVariable(&mFramesStuckOnTerrain_a, "FramesStuckOnTerrain");
    getAITreeVariable(&mIsStuckOnTerrain_a, "IsStuckOnTerrain");
    getAITreeVariable(&mIsChangeableStateFreeFall_a, "IsChangeableStateFreeFall");
    getAITreeVariable(&mIsUseTerritory_a, "IsUseTerritory");
}

bool PreyRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb18u, 0x1048bb1cu, 0x1013975cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013974cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013973cu>>(type);
}

BOTW_EXPORT(0x027fac3c, &PreyRoot::construct);
BOTW_EXPORT(0x027fb15c, &PreyRoot::init_);
BOTW_EXPORT(0x027fb254, &PreyRoot::enter_);
BOTW_EXPORT(0x027fc3c8, &PreyRoot::calc_);
BOTW_EXPORT(0x027fc514, &PreyRoot::leave_);
BOTW_EXPORT(0x027fc594, &PreyRoot::loadParams_);
BOTW_EXPORT(0x027fdf60, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027fdfac, &PreyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
