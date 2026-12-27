// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyDefaultReaction.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

bool isReactionChild(const EnemyDefaultReaction* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<bool>(kAiIsCurrentChild, self, key.ptr());
}

} // namespace

void EnemyDefaultReaction::calc_() {
    auto* const child = vcallGetCurrentChild();

    if (mPendingDamageCheck == 0u) {
        void* const hit_info = botw::abi::call<void*>(0x02b62bc8u, rawPtr(mActor));
        if (hit_info != nullptr) {
            virtualCall<void>(hit_info, 0x1cu, 7u);
            if (!vcallSelf<bool, 0x12cu>(this)) {
                if (vcallSelf<bool, 0x16cu>(this)) {
                    vcallSelf<void, 0x154u>(this, 0u);
                    return;
                }
                const u32 reaction_type = virtualCall<u32>(hit_info, 0x1cu, 7u);
                if (vcallSelf<bool, 0x114u>(this, hit_info, reaction_type)) {
                    return;
                }
            }
        }
    }

    if (isReactionChild(this, 0x100e97f0u) &&
        botw::abi::call<u32>(0x0294e318u, rawPtr(mActor)) != 0u) {
        void* const target_pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100e9808u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter(ksys::act::ai::GhsPmf{0, -1, 0x025a244cu});
        child->setDynamicParamImpl<0x025a2614u>(target_pos, key.ptr(), setter.ptr());
    }

    mPendingDamageCheck = 0u;
    if (!aiIsChildFinished(child) && !aiIsChildFailed(child)) {
        return;
    }

    if (vcallSelf<bool, 0x12cu>(this)) {
        void* const actor = rawPtr(mActor);
        botw::abi::call<void>(0x02c1a75cu, actor);
        botw::abi::call<void>(0x0294ba9cu, actor, 0u);
        return;
    }

    if (isReactionChild(this, 0x100e9814u) || isReactionChild(this, 0x100e982cu) ||
        isReactionChild(this, 0x100e97e0u)) {
        setRootAiFlag(4u);
        setFinished();
        return;
    }

    if (isReactionChild(this, 0x100e9820u) || isReactionChild(this, 0x100e97f0u)) {
        setRootAiFlag(1u);
        if (mReactionFlag39 != 0u) {
            setRootAiFlag(3u);
        }
        setFinished();
        return;
    }

    if (isReactionChild(this, 0x100e97d0u)) {
        void* const actor = rawPtr(mActor);
        using ActorType = sead::RuntimeTypeInfo::TypeNode<0x10486330u, 0x10486334u, 0x100e97b0u>;
        if (dynamicCast<ActorType>(actor, 0xe8u) != nullptr &&
            virtualCall<bool>(actor, 0xe8u, 150u, 2u)) {
            botw::abi::call<void>(kAiChangeChildByName, this,
                                  botw::global_ptr_at<u8, 0x100e97d8u>(), nullptr);
            return;
        }
    } else if (isReactionChild(this, 0x100e97d8u) || isReactionChild(this, 0x100e983cu)) {
        void* const actor = rawPtr(mActor);
        using ActorType = sead::RuntimeTypeInfo::TypeNode<0x10486330u, 0x10486334u, 0x100e97b0u>;
        if (dynamicCast<ActorType>(actor, 0xe8u) != nullptr &&
            virtualCall<bool>(actor, 0xe8u, 150u, 3u)) {
            botw::abi::call<void>(kAiChangeChildByName, this,
                                  botw::global_ptr_at<u8, 0x100e97d0u>(), nullptr);
            return;
        }
    }

    setRootAiFlag(0u);
    setFinished();
}

void EnemyDefaultReaction::loadParams_() {
    getStaticParam(&mJustGuardTimesMin_s, "JustGuardTimesMin");
    getStaticParam(&mJustGuardTimesMax_s, "JustGuardTimesMax");
    getStaticParam(&mSmallDamageCancelTimes_s, "SmallDamageCancelTimes");
    getStaticParam(&mInComboSmallDamageNoCancel_s, "InComboSmallDamageNoCancel");
}

bool EnemyDefaultReaction::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool EnemyDefaultReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x100e9760u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e9750u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e9740u>>(type);
}

BOTW_EXPORT(0x025a1c34, &EnemyDefaultReaction::loadParams_);

BOTW_EXPORT(0x025a0408, &EnemyDefaultReaction::isChangeable);
BOTW_EXPORT(0x025a0444, &EnemyDefaultReaction::calc_);
BOTW_EXPORT(0x025a2760, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025a27a8, &EnemyDefaultReaction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025a2864, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
