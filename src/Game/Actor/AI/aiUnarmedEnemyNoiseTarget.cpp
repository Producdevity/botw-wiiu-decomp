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
    getDynamicParam(&mTargetPos_d, "TargetPos");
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
        botw::abi::call<void>(0x0201975cu, enemy, mSub74);
    }

    clearTargets_();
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
BOTW_EXPORT(0x02948d98, &UnarmedEnemyNoiseTarget::leave_);
BOTW_EXPORT(0x02948ebc, &UnarmedEnemyNoiseTarget::loadParams_);

BOTW_EXPORT(0x0294a86c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0294a8b8, &UnarmedEnemyNoiseTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029467c8, &UnarmedEnemyNoiseTarget::enter_);

} // namespace uking::ai
