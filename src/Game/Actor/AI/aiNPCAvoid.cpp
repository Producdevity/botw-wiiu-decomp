// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCAvoid.h"

#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiBossCommon.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using AvoidNpcTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x1012d784u>;

constexpr f32 kAvoidEps = 1.1920928955078125e-07f;

struct InlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

struct AvoidAcquireHandle {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(AvoidAcquireHandle, 0x0c);

void copyVec3Raw(sead::Vector3f& dst, const sead::Vector3f& src) {
    fieldAt<be<u32>>(&dst, 0x0u) = fieldAt<be<u32>>(&src, 0x0u);
    fieldAt<be<u32>>(&dst, 0x4u) = fieldAt<be<u32>>(&src, 0x4u);
    fieldAt<be<u32>>(&dst, 0x8u) = fieldAt<be<u32>>(&src, 0x8u);
}

void propagateAvoidBoolParam(ksys::act::ai::ActionBase* child, const char* key_literal, u8 value) {
    struct BoolCallback {
        boss::GhsMemberFnPtr fn{};
    };
    botw::GuestLocal<u8> val(value);
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012d8e4u>(key_literal));
    botw::GuestLocal<BoolCallback> cb{};
    cb->fn.delta = 0;
    cb->fn.vtable_index = -1;
    cb->fn.addr = 0x027937dcu;
    do {
        if ((fieldAt<u8>(child, 0x0bu) & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(child, 0x0cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                auto* sub = virtualCall<ksys::act::ai::ActionBase*>(child, 0x0cu, 29u, i);
                botw::GuestLocal<BoolCallback> sub_cb(*cb.ptr());
                botw::abi::call<void>(0x027941b4u, sub, val.ptr(), key.ptr(), sub_cb.ptr());
            }
            return;
        }
        botw::abi::call<void>(0x027937dcu, reinterpret_cast<u8*>(child) + 0x04u, val.ptr(),
                              key.ptr());
        if ((fieldAt<u8>(child, 0x0bu) & 0x10u) == 0u)
            return;
        child = virtualCall<ksys::act::ai::ActionBase*>(child, 0x0cu, 25u);
    } while (child != nullptr);
}

void copyNpcFixedString(void* npc, const char* src) {
    botw::GuestLocal<sead::SafeString> str(src);
    char* dst = rawPtr(fieldAt<gptr<char>>(npc, 0x688u));
    virtualCall<void>(str.ptr(), 0x04u, 2u);
    if (dst == str->cstr())
        return;

    virtualCall<void>(str.ptr(), 0x04u, 2u);
    const char* p = str->cstr();
    const u8 term = botw::global_at<u8, 0x10263a00u>();
    s32 len = 0;
    if (static_cast<u8>(p[0]) != term) {
        do {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            ++p;
        } while (static_cast<u8>(*p) != term);
    }
    const s32 buf_size = static_cast<s32>(fieldAt<be<s32>>(npc, 0x690u));
    if (len >= buf_size)
        len = buf_size - 1;
    botw::abi::call<void>(0x04004fd0u, dst, str->cstr(), len, 0u);
    dst[len] = static_cast<char>(term);
}

} // namespace

NPCAvoid* NPCAvoid::construct(NPCAvoid* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<NPCAvoid*>(kOperatorNew, 0x13cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1012d9f4u);

    for (u32 off = 0x20u; off < 0x48u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    const u32 val_d7b4 = static_cast<u32>(botw::global_at<be<u32>, 0x1012d7b4u>());
    for (u32 off = 0x48u; off < 0x78u; off += 4u)
        fieldAt<be<u32>>(self, off) = val_d7b4;

    u8* sub78 = reinterpret_cast<u8*>(self) + 0x78u;
    botw::abi::call<void>(0x030bb49cu, sub78);
    botw::abi::call<void>(0x0378dca0u, sub78 + 0x3cu);
    fieldAt<be<u32>>(sub78, 0x48u) = val_d7b4;

    botw::abi::call<void>(0x0420cbd8u, reinterpret_cast<u8*>(self) + 0xc4u, 10u, 0xcu, 0x02793830u);
    return self;
#else
    (void)arg;
    return self;
#endif
}

void NPCAvoid::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    void* actor = rawPtr(mActor);
    botw::abi::call<void>(0x0294c5ccu, actor, 0u);
    botw::abi::call<void>(0x02b42d9cu, actor, reinterpret_cast<u8*>(this) + 0x78u);

    if (static_cast<u8>(*rawPtr(mIsReturnFromDemo_d)) != 0u) {
        botw::GuestLocal<InlineParamPackStorage> pack;
        botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x02793878u);
        pack->mCount = 0;

        {
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1012d810u));
            botw::abi::call<void>(0x030ec860u, pack.ptr(), 0u, key.ptr(), -1);
        }
        {
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1012d82cu));
            botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTargetPos_d), key.ptr(), -1);
        }

        botw::abi::call<void>(0x037b8284u, this, botw::global_ptr_at<const char, 0x1012d848u>(),
                              pack.ptr());
        botw::abi::call<void>(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x02793914u, 0u, 0u);
        return;
    }

    botw::GuestLocal<LocalStorage<0xc>> acc{};
    auto* emitter = reinterpret_cast<be<u32>*>(rawPtr(mTerrorEmitter_d));
    if (emitter != nullptr) {
        if (static_cast<s32>(emitter[1]) == -1) {
            botw::abi::call<void>(0x031f9dc0u, acc.ptr(), static_cast<void*>(nullptr));
        } else {
            const u32 holder = static_cast<u32>(emitter[0]);
            const s32 actor_id = static_cast<s32>(emitter[1]);
            const u8 flag_byte = *reinterpret_cast<const u8*>(emitter + 2);
            void* lock_obj = botw::abi::call<void*>(0x0378d87cu, holder);
            void* raw_actor = botw::abi::call<void*>(0x0378d8dcu, holder, actor_id, flag_byte);
            if (raw_actor != nullptr) {
                if (botw::global_at<be<u32>, 0x10485cd8u>() == 0u) {
                    botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                    botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012d764u;
                }
                if (virtualCall<u32>(raw_actor, 0xe8u, 0u,
                                     botw::global_ptr_at<u8, 0x10485cdcu>()) == 0u) {
                    raw_actor = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, acc.ptr(), raw_actor);
            }
            if (lock_obj != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock_obj);
        }
    }

    const u32 terror_layer = static_cast<u32>(*rawPtr(mTerrorLayer_d));
    if ((terror_layer & 0x20u) != 0u) {
        if (botw::abi::call<u32>(0x027909d8u, this, rawPtr(mTargetPos_d)) == 0u) {
            botw::GuestLocal<sead::SafeString> str(sead::SafeString::fromGuestAddr(0x1012d858u));
            botw::abi::call<void>(0x02b3fb5cu, rawPtr(mActor), str.ptr());
        }
    } else if ((terror_layer & 8u) != 0u) {
        botw::GuestLocal<sead::SafeString> str(sead::SafeString::fromGuestAddr(0x1012d864u));
        botw::abi::call<void>(0x02b3fb5cu, rawPtr(mActor), str.ptr());
    } else if ((terror_layer & 0x80u) != 0u) {
        botw::GuestLocal<sead::SafeString> str(sead::SafeString::fromGuestAddr(0x1012d820u));
        botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), acc.ptr(), str.ptr());
    } else if ((terror_layer & 0x10u) != 0u) {
        botw::GuestLocal<sead::SafeString> str(sead::SafeString::fromGuestAddr(0x1012d838u));
        botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), acc.ptr(), str.ptr());
    } else if ((terror_layer & 0x40u) != 0u) {
        botw::GuestLocal<sead::SafeString> str(sead::SafeString::fromGuestAddr(0x1012d874u));
        botw::abi::call<void>(0x02b3ff34u, rawPtr(mActor), acc.ptr(), str.ptr());
    }

    botw::abi::call<void>(0x02790ab4u, this);

    if (static_cast<s32>(*rawPtr(mTargetTerrorLevel_s)) == 5) {
        if (void* mgr = botw::abi::call<void*>(0x0294c9c8u, rawPtr(mActor)); mgr != nullptr) {
            if (botw::abi::call<u32>(0x033a5e98u, mgr) != 0u) {
                void* cur_actor = rawPtr(mActor);
                botw::GuestLocal<sead::Vector3f> pos;
                pos->x = fieldAt<be<f32>>(cur_actor, 0x204u);
                pos->y = fieldAt<be<f32>>(cur_actor, 0x214u);
                pos->z = fieldAt<be<f32>>(cur_actor, 0x224u);
                const s8 flag52 = fieldAt<s8>(mgr, 0x52u);
                botw::abi::call<void>(0x033aa248u, mgr, pos.ptr(), -static_cast<s32>(flag52));
            }
        }
    }

    if (botw::global_at<be<u32>, 0x104868f4u>() == 0u) {
        botw::global_at<be<u32>, 0x104868f4u>() = 1u;
        botw::global_at<be<u32>, 0x104868f8u>() = 0x1012d784u;
    }
    if (void* cur_actor = rawPtr(mActor);
        cur_actor != nullptr &&
        virtualCall<u32>(cur_actor, 0xe8u, 0u, botw::global_ptr_at<u8, 0x104868f8u>()) != 0u) {
        fieldAt<be<u32>>(cur_actor, 0xb7cu) = 4u;
    }

    void* sub39c = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x39cu));
    void* sub78 = rawPtr(fieldAt<gptr<void>>(sub39c, 0x78u));
    const u32 arr_cnt = static_cast<u32>(fieldAt<be<u32>>(sub78, 0x240u));
    auto* entries = reinterpret_cast<gptr<void>*>(rawPtr(fieldAt<gptr<void>>(sub78, 0x244u)));
    void* entry = rawPtr(entries[arr_cnt > 0x26u ? 0x26u : 0u]);
    if (fieldAt<u8>(entry, 0xacu) == 0u && static_cast<u8>(*rawPtr(mIsSitting_d)) == 0u)
        botw::abi::call<void>(0x02790ce8u, this, rawPtr(mTargetPos_d));
    else
        botw::abi::call<void>(0x02790b20u, this);

    botw::abi::call<void>(0x031f9d70u, acc.ptr(), 2u);
}

void NPCAvoid::handleFlee_() {
    if (aiIsChildFailed(vcallGetCurrentChild())) {
        botw::abi::call<void>(0x02790b20u, this);
        return;
    }
    if (!aiIsChildChangeable(vcallGetCurrentChild()) && !aiIsChildFinished(vcallGetCurrentChild()))
        return;

    mAlertWaitTimer.value = 90.0f;
    mAlertWaitTimer.prevValue = 90.0f;
    mAlertWaitTimer.step = -1.0f;
    botw::abi::call<void>(0x0339bf38u, rawPtr(mActor));

    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x02793878u);
    pack->mCount = 0;

    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012d8e4u>("TerrorOccurring"));
        botw::abi::call<void>(0x030ec860u, pack.ptr(), 0u, key.ptr(), -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012d914u>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTargetPos_d), key.ptr(), -1);
    }

    aiChangeChildRaw(this, rodataStr<0x1012d934u>("アラート"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x02793914u, 0u, 0u);
}

void NPCAvoid::handleAlert_() {
    botw::abi::call<void>(0x037924b4u, &mAlertWaitTimer);
    botw::abi::call<void>(0x037924b4u, &mLevel5Timer);

    botw::GuestLocal<sead::Vector3f> target_pos;
    botw::GuestLocal<sead::Vector3f> target_vel;
    copyVec3Raw(*target_pos.ptr(), *rawPtr(mTargetPos_d));
    copyVec3Raw(*target_vel.ptr(), *rawPtr(mTargetPos_d));

    s32 target_level = static_cast<s32>(*rawPtr(mTargetTerrorLevel_s));
    if (target_level == 5) {
        botw::GuestLocal<AvoidAcquireHandle> handle;
        handle->flag0 = 0u;
        handle->ptr4 = 0u;
        handle->flag8 = 0u;
        if (botw::abi::call<u32>(0x027915b8u, this, handle.ptr()) != 0u) {
            const void* mtx = botw::abi::call<const void*>(0x030e3a9cu, handle.ptr());
            target_pos->x = fieldAt<be<f32>>(mtx, 0x0cu);
            target_pos->y = fieldAt<be<f32>>(mtx, 0x1cu);
            target_pos->z = fieldAt<be<f32>>(mtx, 0x2cu);
            const auto* vel = botw::abi::call<const sead::Vector3f*>(0x030e3c50u, handle.ptr());
            copyVec3Raw(*target_vel.ptr(), *vel);
        }
        botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
        target_level = static_cast<s32>(*rawPtr(mTargetTerrorLevel_s));
    }

    const u32 cur_level = static_cast<u32>(*rawPtr(mTerrorLevel_d));
    const bool keep_fleeing = (cur_level == static_cast<u32>(target_level)) ||
                              (botw::abi::call<u32>(0x027917c8u, this, target_pos.ptr()) != 0u);
    if (keep_fleeing) {
        auto* gparam = rawPtr(rawPtr(actorView(rawPtr(mActor))->mParamHandler)->mGParamList);
        const auto* obj = static_cast<const u8*>(getGParamListObj(gparam, 38u));
        if (fieldAt<u8>(obj, 0xacu) != 0u)
            botw::abi::call<void>(0x02790b20u, this);
        else
            botw::abi::call<void>(0x02790ce8u, this, target_pos.ptr());
    } else {
        if (static_cast<s32>(*rawPtr(mTargetTerrorLevel_s)) == 5 &&
            !(static_cast<f32>(mLevel5Timer.value) > kAvoidEps)) {
            botw::abi::call<void>(0x02791924u, this, 1u);
        } else if (!(static_cast<f32>(mAlertWaitTimer.value) > kAvoidEps)) {
            if (static_cast<s32>(*rawPtr(mTargetTerrorLevel_s)) != 5 ||
                botw::abi::call<u32>(0x02791accu, this) != 0u) {
                botw::abi::call<void>(0x02791924u, this, 0u);
            }
        }
    }

    botw::abi::call<void>(0x02b41a80u, rawPtr(mActor), target_vel.ptr());
    propagateAvoidBoolParam(vcallGetCurrentChild(), "TerrorOccurring", 0u);
    boss::propagateVec3Param<0x1012d914u, 0x02793774u, 0x02794068u>(vcallGetCurrentChild(),
                                                                    "TargetPos", target_pos.ptr());
}

void NPCAvoid::handleCrouch_() {
    if (static_cast<s32>(*rawPtr(mTerrorLevel_d)) >=
        static_cast<s32>(*rawPtr(mTargetTerrorLevel_s))) {
        const f32 crouch_time = static_cast<f32>(static_cast<s32>(*rawPtr(mReleaseCrouchTime_s)));
        mCrouchTimer.value = crouch_time;
        mCrouchTimer.prevValue = crouch_time;
        mCrouchTimer.step = -1.0f;
        mLevel5Timer.value = 1800.0f;
        mLevel5Timer.prevValue = 1800.0f;
        mLevel5Timer.step = -1.0f;
        return;
    }

    botw::abi::call<void>(0x037924b4u, &mCrouchTimer);
    botw::abi::call<void>(0x037924b4u, &mLevel5Timer);

    if (static_cast<f32>(mCrouchTimer.value) > kAvoidEps) {
        if (static_cast<s32>(*rawPtr(mTargetTerrorLevel_s)) != 5)
            return;
        if (static_cast<f32>(mLevel5Timer.value) > kAvoidEps)
            return;
    }

    botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 1u);
    if (void* npc = dynamicCast<AvoidNpcTypeNode>(rawPtr(mActor), 0xe8u)) {
        fieldAt<be<u32>>(npc, 0xb7cu) = 3u;
        if (void* sub53c = rawPtr(fieldAt<gptr<void>>(npc, 0x53cu))) {
            if (botw::abi::call<u32>(0x033a5e98u, sub53c) != 0u) {
                const char* src = botw::abi::call<const char*>(0x033aad54u, sub53c, rawPtr(mActor));
                copyNpcFixedString(npc, src);
            }
        }
    }

    if (!static_cast<bool>(*rawPtr(mIsSitting_d))) {
        aiChangeChildRaw(this, rodataStr<0x1012d8f4u>("立ち上がる"));
        return;
    }
    aiSetFinished(this);
}

void NPCAvoid::handleDive_() {
    bool reset_dive = static_cast<s32>(*rawPtr(mTerrorLevel_d)) > 0;
    if (!reset_dive && virtualCall<void*>(rawPtr(mActor), 0xe8u, 96u) != nullptr) {
        void* sub = virtualCall<void*>(rawPtr(mActor), 0xe8u, 96u);
        if (static_cast<f32>(fieldAt<be<f32>>(sub, 0x180u)) > 0.0f)
            reset_dive = true;
    }
    if (reset_dive) {
        mDiveTimer.value = 120.0f;
        mDiveTimer.prevValue = 120.0f;
        mDiveTimer.step = -1.0f;
    }

    botw::abi::call<void>(0x037924b4u, &mDiveTimer);
    if (!(static_cast<f32>(mDiveTimer.value) > kAvoidEps) &&
        static_cast<s32>(*rawPtr(mTerrorLevel_d)) == 0) {
        if (void* npc = dynamicCast<AvoidNpcTypeNode>(rawPtr(mActor), 0xe8u)) {
            fieldAt<be<u32>>(npc, 0xb34u) =
                static_cast<u32>(fieldAt<be<u32>>(npc, 0xb34u)) & ~0x10000000u;
        }
        aiChangeChildRaw(this, rodataStr<0x1012d904u>("浮き上がる"));
    }

    propagateAvoidBoolParam(vcallGetCurrentChild(), "TerrorOccurring", 0u);
    boss::propagateVec3Param<0x1012d914u, 0x02793774u, 0x02794068u>(
        vcallGetCurrentChild(), "TargetPos", rawPtr(mTargetPos_d));
}

void NPCAvoid::calc_() {
    if (static_cast<s32>(*rawPtr(mTargetTerrorLevel_s)) == 5)
        botw::abi::call<void>(0x027913dcu, this);

    if (aiIsCurrentChildRaw(this, rodataStr<0x1012d8c4u>("逃走")) ||
        aiIsCurrentChildRaw(this, rodataStr<0x1012d920u>("泳いで逃げる"))) {
        handleFlee_();
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012d934u>("アラート"))) {
        handleAlert_();
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012d944u>("脅威解除"))) {
        if (!aiIsChildFinished(vcallGetCurrentChild()))
            return;
        if (static_cast<bool>(*rawPtr(mIsNeedUnEquipWeapon_d)) &&
            botw::abi::call<u32>(0x02950df8u, rawPtr(mActor), 0u) == 0u) {
            aiChangeChildRaw(this, rodataStr<0x1012d8ccu>("納刀"));
            return;
        }
        aiSetFinished(this);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012d8ccu>("納刀"))) {
        if (!aiIsChildFinished(vcallGetCurrentChild()))
            return;
        aiSetFinished(this);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012d8d4u>("屈む"))) {
        handleCrouch_();
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012d8f4u>("立ち上がる"))) {
        if (!aiIsChildFinished(vcallGetCurrentChild()))
            return;
        botw::abi::call<void>(0x02b41780u, rawPtr(mActor), 1u);
        botw::abi::call<void>(0x02791924u, this, 0u);
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012d8dcu>("潜る"))) {
        handleDive_();
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012d904u>("浮き上がる"))) {
        if (!aiIsChildFinished(vcallGetCurrentChild()))
            return;
        if (void* npc = dynamicCast<AvoidNpcTypeNode>(rawPtr(mActor), 0xe8u))
            fieldAt<be<u32>>(npc, 0xb7cu) = 3u;
        aiSetFinished(this);
    }
}

void NPCAvoid::loadParams_() {
    getStaticParam(&mTargetTerrorLevel_s, "TargetTerrorLevel");
    getStaticParam(&mReleaseCrouchTime_s, "ReleaseCrouchTime");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mIsReturnFromDemo_d, "IsReturnFromDemo");
    getDynamicParam(&mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon");
    getDynamicParam(&mIsSitting_d, "IsSitting");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
    getDynamicParam(&mTerrorEmitter_d, "TerrorEmitter");
}

bool NPCAvoid::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce14u, 0x1048ce18u, 0x1012d754u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012d744u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012d734u>>(type);
}

BOTW_EXPORT(0x02790794, &NPCAvoid::construct);
BOTW_EXPORT(0x02790f34, &NPCAvoid::enter_);
BOTW_EXPORT(0x02791d3c, &NPCAvoid::calc_);
BOTW_EXPORT(0x02792ce0, &NPCAvoid::loadParams_);

BOTW_EXPORT(0x02794348, &NPCAvoid::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
