// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiUnarmedEnemyNoiseTarget.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

UnarmedEnemyNoiseTarget* UnarmedEnemyNoiseTarget::construct(UnarmedEnemyNoiseTarget* self,
                                                            const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<UnarmedEnemyNoiseTarget*>(kOperatorNew, 0x5fcu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0277e77cu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1016ccb8u);

    for (u32 off = 0x3cu; off < 0x6cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    const be<u32> val_cb28 = botw::global_at<be<u32>, 0x1016cb28u>();
    fieldAt<be<u32>>(self, 0x6cu) = val_cb28;
    fieldAt<be<u32>>(self, 0x70u) = val_cb28;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x74u);

    fieldAt<be<u32>>(self, 0x80u) = val_cb28;
    fieldAt<be<u32>>(self, 0x84u) = val_cb28;
    fieldAt<be<u32>>(self, 0x88u) = val_cb28;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x8cu);

    const u32 self_addr = botw::host_to_guest(self);
    const u32 list_head = self_addr + 0x98u;
    fieldAt<be<u32>>(self, 0x98u) = list_head;
    fieldAt<be<u32>>(self, 0x9cu) = list_head;
    fieldAt<be<u32>>(self, 0xa0u) = 0u;

    const u32 pool_base = self_addr + 0xb0u;
    fieldAt<be<u32>>(self, 0xa4u) = pool_base;
    for (u32 i = 0; i < 7u; ++i)
        fieldAt<be<u32>>(self, 0xb0u + i * 0xa8u) = pool_base + (i + 1u) * 0xa8u;
    fieldAt<be<u32>>(self, 0xb0u + 7u * 0xa8u) = 0u;
    fieldAt<be<u32>>(self, 0xa8u) = pool_base;
    fieldAt<be<u32>>(self, 0xacu) = 8u;

    const be<u32> val_cb2c = botw::global_at<be<u32>, 0x1016cb2cu>();
    fieldAt<be<u32>>(self, 0x5f0u) = val_cb28;
    fieldAt<be<u32>>(self, 0x5f4u) = val_cb28;
    fieldAt<be<u32>>(self, 0x5f8u) = val_cb2c;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void UnarmedEnemyNoiseTarget::loadParams_() {
    botw::abi::call<void>(0x0277eed4u, this); // base::loadParams_
    getStaticParam(&mLostTime_s, "LostTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mSearchWeaponDist_s, "SearchWeaponDist");
    getStaticParam(&mSearchBaseWeaponDist_s, "SearchBaseWeaponDist");
    getStaticParam(&mAbsorpDist_s, "AbsorpDist");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mSearchWeaponTargetDist_s, "SearchWeaponTargetDist");
#if BOTW_GUEST_LAYOUT
    struct TargetPosParamCtx {
        gptr<sead::Vector3f> mDefaultPtr{};
        ksys::act::ai::GhsPmf mGetter{};
    };
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1016cbe4u>("TargetPos"));
    auto* default_vec = botw::abi::call<sead::Vector3f*>(kGetDefaultVec3);
    botw::GuestLocal<TargetPosParamCtx> ctx{};
    ctx->mDefaultPtr = default_vec;
    ctx->mGetter.delta = 0;
    ctx->mGetter.index = -1;
    ctx->mGetter.fn_or_vptr_off = 0x0294a38cu;

    const ksys::act::ai::ActionBase* action = this;
    bool found = false;
    while (action != nullptr) {
        if (action->mFlags.isOn(Flag_80)) {
            const s32 count = action->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                auto* child = action->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(ctx->mGetter);
                if (botw::abi::call<bool>(0x0294a590u, child, &mTargetPos_d, key.ptr(),
                                          pmf_copy.ptr(), &ctx->mDefaultPtr)) {
                    found = true;
                    break;
                }
            }
            break;
        }
        if (botw::abi::call<bool>(0x0294a38cu, &action->mParams, &mTargetPos_d, key.ptr())) {
            found = true;
            break;
        }
        if (action->mFlags.isOff(Flag_DynamicParamChild))
            break;
        action = action->vcallGetCurrentChild();
    }
    if (!found) {
        logMissingParam(*key);
        mTargetPos_d = ctx->mDefaultPtr;
    }
#else
    getDynamicParam(&mTargetPos_d, "TargetPos");
#endif
}

void UnarmedEnemyNoiseTarget::leave_() {
    using UnarmedEnemyTypeNode =
        sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1016cb18u>;

    botw::abi::call<void>(0x0277eed0u, this);
    botw::abi::call<void>(0x02950880u, rawPtr(mActor));

    if (void* enemy = dynamicCast<UnarmedEnemyTypeNode>(rawPtr(mActor), 0xe8u)) {
        const s32 idx = static_cast<s32>(*rawPtr(mWeaponIdx_s));
        void* slot = botw::abi::call<void*>(0x0294d734u, enemy, idx);
        botw::abi::call<void>(0x020196d0u, enemy, slot);
        botw::abi::call<void>(0x0201975cu, enemy, &mSub74);
    }

    clearTargets_();
}

namespace {

struct UnarmedActorConstDataAccess {
    u8 mValid{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(UnarmedActorConstDataAccess, 0x0c);

using UnarmedActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1016cac8u>;

void acquireNoiseActorAccess(UnarmedActorConstDataAccess* access, const void* link_ptr) {
    const s32 id = static_cast<s32>(fieldAt<be<s32>>(link_ptr, 0x04u));
    if (id != -1) {
        void* const mgr = rawPtr(fieldAt<gptr<void>>(link_ptr, 0x00u));
        void* const lock = botw::abi::call<void*>(0x0378d87cu, mgr);
        const u32 flag = static_cast<u32>(fieldAt<u8>(link_ptr, 0x08u));
        void* const proc =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(fieldAt<gptr<void>>(link_ptr, 0x00u)),
                                   static_cast<u32>(fieldAt<be<s32>>(link_ptr, 0x04u)), flag);
        if (proc != nullptr) {
            const auto* type = UnarmedActorTypeNode::get();
            void* const actor = virtualCall<bool>(proc, 0xe8u, 0u, type) ? proc : nullptr;
            botw::abi::call<void>(0x031f9dc0u, access, actor);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    } else {
        botw::abi::call<void>(0x031f9dc0u, access, nullptr);
    }
}

void setChildTargetPos(ksys::act::ai::ActionBase* child, sead::Vector3f* target_pos) {
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x1016cba8u>("TargetPos"));
    ksys::act::ai::GhsPmf setter{};
    setter.delta = 0;
    setter.index = -1;
    setter.fn_or_vptr_off = 0x0294a3d0u;

    ksys::act::ai::ActionBase* cur = child;
    do {
        if (cur->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
            const s32 count = cur->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                ksys::act::ai::ActionBase* sub = cur->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(setter);
                botw::abi::call<bool>(0x0294a720u, sub, target_pos, key.ptr(), pmf_copy.ptr());
            }
            break;
        }
        botw::abi::call<bool>(0x0294a3d0u, &cur->mParams, target_pos, key.ptr());
        if (cur->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild))
            break;
        cur = cur->vcallGetCurrentChild();
    } while (cur != nullptr);
}

} // namespace

void UnarmedEnemyNoiseTarget::calc_() {
    if (botw::abi::call<bool>(0x029468a4u, this)) {
        botw::abi::call<void>(0x0379241cu, &mLostTimer, -1.0f);
    } else {
        mLostTimer = static_cast<f32>(static_cast<s32>(*rawPtr(mLostTime_s)));
        const auto* noise_pos = botw::abi::call<const sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
        mNoisePos.x = noise_pos->x;
        mNoisePos.y = noise_pos->y;
        mNoisePos.z = noise_pos->z;
    }

    botw::abi::call<void>(0x0277e9d4u, this);
    if (botw::abi::call<bool>(0x0277f32cu, this)) {
        botw::GuestLocal<UnarmedActorConstDataAccess> access;
        access->mValid = 0u;
        access->mActor = nullptr;
        access->mFlag8 = 0u;

        botw::GuestLocal<sead::Vector3f> pos;
        if (botw::abi::call<bool>(0x0378da88u, &mSub74)) {
            acquireNoiseActorAccess(access.ptr(), &mSub74);
            const void* mtx = botw::abi::call<const void*>(0x030e3a9cu, access.ptr());
            pos->x = fieldAt<be<f32>>(mtx, 0x0cu);
            pos->y = fieldAt<be<f32>>(mtx, 0x1cu);
            pos->z = fieldAt<be<f32>>(mtx, 0x2cu);
        } else {
            const auto* noise_pos =
                botw::abi::call<const sead::Vector3f*>(0x0294e940u, rawPtr(mActor));
            pos->x = noise_pos->x;
            pos->y = noise_pos->y;
            pos->z = noise_pos->z;
        }
        botw::abi::call<void>(0x029505e4u, rawPtr(mActor), pos.ptr());
        botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
    } else {
        botw::abi::call<void>(0x02950880u, rawPtr(mActor));
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    const bool is_finished = aiIsChildFinished(child);
    if (is_finished || aiIsChildFailed(child)) {
        if (!(static_cast<f32>(mLostTimer) > 0.0f)) {
            aiSetFailed(this);
            return;
        }
        if (aiIsCurrentChildRaw(this, rodataStr<0x1016cb80u>("後退"))) {
            botw::abi::call<void>(0x02946940u, this);
            return;
        }
        if (aiIsCurrentChildRaw(this, rodataStr<0x1016cb88u>("探す")) ||
            aiIsCurrentChildRaw(this, rodataStr<0x1016cb90u>("怒り"))) {
            if (botw::abi::call<bool>(0x02947274u, this))
                return;
            if (botw::abi::call<bool>(0x02947de0u, this)) {
                botw::abi::call<void>(0x02947ed8u, this);
                return;
            }
            botw::abi::call<void>(0x02946940u, this);
            return;
        }
        if (aiIsCurrentChildRaw(this, rodataStr<0x1016cbb4u>("武器発見"))) {
            if (aiIsChildFinished(child)) {
                aiChangeChildRaw(this, rodataStr<0x1016cb98u>("待機"), nullptr);
                return;
            }
            botw::abi::call<void>(0x02947f80u, this);
            return;
        }
        if (botw::abi::call<bool>(0x0277f32cu, this))
            return;
        ksys::act::ai::ActionBase* cur = vcallGetCurrentChild();
        if (!aiIsChildFinished(cur)) {
            aiSetFailed(this);
            return;
        }
        if (botw::abi::call<bool>(0x02947274u, this))
            return;
        botw::abi::call<void>(0x02948214u, this);
        return;
    }

    if (!aiIsChildChangeable(child))
        return;

    if (aiIsCurrentChildRaw(this, rodataStr<0x1016cb88u>("探す"))) {
        botw::abi::call<void>(0x02947274u, this);
        ksys::act::ai::ActionBase* cur = vcallGetCurrentChild();
        setChildTargetPos(cur, rawPtr(mTargetPos_d));
        return;
    }
    if (aiIsCurrentChildRaw(this, rodataStr<0x1016cba0u>("騒ぐ"))) {
        if (!botw::abi::call<bool>(0x02947274u, this)) {
            if (!(static_cast<f32>(mLostTimer) > 0.0f)) {
                aiSetFailed(this);
            } else if (botw::abi::call<bool>(0x02947de0u, this)) {
                botw::abi::call<void>(0x02947ed8u, this);
            }
        }
        ksys::act::ai::ActionBase* cur = vcallGetCurrentChild();
        setChildTargetPos(cur, rawPtr(mTargetPos_d));
        return;
    }
    if (aiIsCurrentChildRaw(this, rodataStr<0x1016cb80u>("後退"))) {
        if (!botw::abi::call<bool>(0x02947274u, this)) {
            if (!(static_cast<f32>(mLostTimer) > 0.0f))
                aiSetFailed(this);
        }
        return;
    }
    if (aiIsCurrentChildRaw(this, rodataStr<0x1016cb90u>("怒り"))) {
        if (!botw::abi::call<bool>(0x0378da88u, &mSub8c))
            return;
        botw::GuestLocal<UnarmedActorConstDataAccess> access;
        access->mValid = 0u;
        access->mActor = nullptr;
        access->mFlag8 = 0u;
        acquireNoiseActorAccess(access.ptr(), &mSub8c);
        const void* mtx = botw::abi::call<const void*>(0x030e3a9cu, access.ptr());
        botw::GuestLocal<sead::Vector3f> pos;
        pos->x = fieldAt<be<f32>>(mtx, 0x0cu);
        pos->y = fieldAt<be<f32>>(mtx, 0x1cu);
        pos->z = fieldAt<be<f32>>(mtx, 0x2cu);
        ksys::act::ai::ActionBase* cur = vcallGetCurrentChild();
        setChildTargetPos(cur, pos.ptr());
        botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);
    }
}

void UnarmedEnemyNoiseTarget::clearTargets_() {
    auto* head = &mPool98.mHead;
    for (auto* node = rawPtr(head->mNext); node != head;) {
        auto* next = rawPtr(node->mNext);
        botw::abi::call<void>(0x0308e808u, node);
        mPool98.mCount = static_cast<s32>(mPool98.mCount) - 1;
        auto* elem = reinterpret_cast<gptr<void>*>(reinterpret_cast<u8*>(node) - 0xa0u);
        if (elem != nullptr)
            botw::abi::call<void>(0x03176280u, elem, 2u);
        *elem = mPool98.mFreeHead;
        mPool98.mFreeHead = elem;
        node = next;
    }
}

bool UnarmedEnemyNoiseTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e108u, 0x1048e10cu, 0x1016cad8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc40u, 0x1048bc44u, 0x1016cab8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016caa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016ca98u>>(type);
}

void UnarmedEnemyNoiseTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kGetNoisePos = 0x0294e940u;
    constexpr u32 kChangeToFirstChild = 0x0277e918u;
    (void)params;
    mNoisePos = *botw::abi::call<const sead::Vector3f*>(kGetNoisePos, rawPtr(mActor));
    clearTargets_();
    mLostTimer = static_cast<f32>(static_cast<s32>(*mLostTime_s));
    botw::abi::call<void>(kChangeToFirstChild, this);
}

BOTW_EXPORT(0x029465a8, &UnarmedEnemyNoiseTarget::construct);
BOTW_EXPORT(0x02948224, &UnarmedEnemyNoiseTarget::calc_);
BOTW_EXPORT(0x02948d98, &UnarmedEnemyNoiseTarget::leave_);
BOTW_EXPORT(0x02948ebc, &UnarmedEnemyNoiseTarget::loadParams_);

BOTW_EXPORT(0x0294a86c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0294a8b8, &UnarmedEnemyNoiseTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029467c8, &UnarmedEnemyNoiseTarget::enter_);

} // namespace uking::ai
