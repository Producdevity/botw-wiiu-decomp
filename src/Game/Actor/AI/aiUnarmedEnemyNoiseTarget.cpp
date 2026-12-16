// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiUnarmedEnemyNoiseTarget.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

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

BOTW_EXPORT(0x02948d98, &UnarmedEnemyNoiseTarget::leave_);
BOTW_EXPORT(0x02948ebc, &UnarmedEnemyNoiseTarget::loadParams_);

BOTW_EXPORT(0x0294a86c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0294a8b8, &UnarmedEnemyNoiseTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
