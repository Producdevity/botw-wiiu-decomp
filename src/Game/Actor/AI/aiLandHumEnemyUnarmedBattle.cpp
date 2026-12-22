// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiLandHumEnemyUnarmedBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

LandHumEnemyUnarmedBattle* LandHumEnemyUnarmedBattle::construct(LandHumEnemyUnarmedBattle* self,
                                                                const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<LandHumEnemyUnarmedBattle*>(kOperatorNew, 0x634u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0277e77cu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1011b160u);

    for (u32 off = 0x3cu; off <= 0x88u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x8cu);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x98u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xa4u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xb0u);
    fieldAt<be<u32>>(self, 0xbcu) = 0xffffffffu;

    u8* list_base = reinterpret_cast<u8*>(self) + 0xc0u;
    fieldAt<gptr<void>>(list_base, 0x0u) = list_base;
    fieldAt<gptr<void>>(list_base, 0x4u) = list_base;
    fieldAt<be<u32>>(list_base, 0x8u) = 0u;
    fieldAt<gptr<void>>(list_base, 0xcu) = list_base + 0x18u;
    for (u32 i = 0; i < 7u; ++i)
        fieldAt<gptr<void>>(list_base, 0x18u + i * 0xa8u) = list_base + 0x18u + (i + 1u) * 0xa8u;
    fieldAt<be<u32>>(list_base, 0x18u + 7u * 0xa8u) = 0u;
    fieldAt<gptr<void>>(list_base, 0x10u) = list_base + 0x18u;
    fieldAt<be<u32>>(list_base, 0x14u) = 8u;

    const u32 val_ae28 = static_cast<u32>(botw::global_at<be<u32>, 0x1011ae28u>());
    const u32 val_ae2c = static_cast<u32>(botw::global_at<be<u32>, 0x1011ae2cu>());
    fieldAt<be<u32>>(self, 0x618u) = val_ae28;
    fieldAt<be<u32>>(self, 0x61cu) = val_ae28;
    fieldAt<be<u32>>(self, 0x620u) = val_ae2c;
    fieldAt<be<u32>>(self, 0x624u) = val_ae28;
    fieldAt<be<u32>>(self, 0x628u) = 0u;
    fieldAt<be<u32>>(self, 0x62cu) = 0u;
    fieldAt<u8>(self, 0x630u) = 1u;
    fieldAt<u8>(self, 0x631u) = 1u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void LandHumEnemyUnarmedBattle::loadParams_() {
    botw::abi::call<void>(0x0277eed4u, this); // base::loadParams_
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mEquipItemSearchIdx_s, "EquipItemSearchIdx");
    getStaticParam(&mSearchWeaponDist_s, "SearchWeaponDist");
    getStaticParam(&mSearchBaseWeaponDist_s, "SearchBaseWeaponDist");
    getStaticParam(&mSearchWeaponTargetDist_s, "SearchWeaponTargetDist");
    getStaticParam(&mSearchBowTargetDist_s, "SearchBowTargetDist");
    getStaticParam(&mGrabCheckRadius_s, "GrabCheckRadius");
    getStaticParam(&mSearchObjectDist_s, "SearchObjectDist");
    getStaticParam(&mItemChaseableSpd_s, "ItemChaseableSpd");
    getStaticParam(&mAttOffset_s, "AttOffset");
    getStaticParam(&mCanGrabHeavy_s, "CanGrabHeavy");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mExplosivesAvoidDist_s, "ExplosivesAvoidDist");
    getStaticParam(&mExplosivesAvoidSpeed_s, "ExplosivesAvoidSpeed");
    getStaticParam(&mExplosivesAvoidAng_s, "ExplosivesAvoidAng");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mOnCoHitAllowGrabAngle_s, "OnCoHitAllowGrabAngle");
}

void LandHumEnemyUnarmedBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* head = &mPoolC0.mHead;
    for (auto* node = rawPtr(head->mNext); node != head;) {
        auto* next = rawPtr(node->mNext);
        botw::abi::call<void>(0x0308e808u, node);
        mPoolC0.mCount = static_cast<s32>(mPoolC0.mCount) - 1;
        auto* elem = reinterpret_cast<gptr<void>*>(reinterpret_cast<u8*>(node) - 0xa0u);
        if (elem != nullptr)
            botw::abi::call<void>(0x03176280u, elem, 2u);
        *elem = mPoolC0.mFreeHead;
        mPoolC0.mFreeHead = elem;
        node = next;
    }
    fieldAt<be<s32>>(this, 0xbcu) = -1;
    const u8 flag = botw::abi::call<u8>(0x02b5d770u, rawPtr(mActor));
    fieldAt<u8>(this, 0x630u) = flag;
    fieldAt<u8>(this, 0x631u) = 1u;
    botw::abi::call<void>(0x0277e918u, this, params);
}

void LandHumEnemyUnarmedBattle::leave_() {
    using LandHumEnemyTypeNode =
        sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1011ae08u>;

    botw::abi::call<void>(0x0277eed0u, this);
    botw::abi::call<void>(0x02950880u, rawPtr(mActor));

    if (void* enemy = dynamicCast<LandHumEnemyTypeNode>(rawPtr(mActor), 0xe8u)) {
        const s32 idx = static_cast<s32>(*rawPtr(mEquipItemSearchIdx_s));
        void* slot = botw::abi::call<void*>(0x0294d734u, enemy, idx);
        botw::abi::call<void>(0x020196d0u, enemy, slot);
        botw::abi::call<void>(0x0201975cu, enemy, mSub98);
        botw::abi::call<void>(0x0201975cu, enemy, mSub8C);
    }

    botw::abi::call<void>(0x0270ccc4u, this);

    auto* head = &mPoolC0.mHead;
    for (auto* node = rawPtr(head->mNext); node != head;) {
        auto* next = rawPtr(node->mNext);
        botw::abi::call<void>(0x0308e808u, node);
        mPoolC0.mCount = static_cast<s32>(mPoolC0.mCount) - 1;
        auto* elem = reinterpret_cast<gptr<void>*>(reinterpret_cast<u8*>(node) - 0xa0u);
        if (elem != nullptr)
            botw::abi::call<void>(0x03176280u, elem, 2u);
        *elem = mPoolC0.mFreeHead;
        mPoolC0.mFreeHead = elem;
        node = next;
    }
}

bool LandHumEnemyUnarmedBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c868u, 0x1048c864u, 0x1011adc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc40u, 0x1048bc44u, 0x1011ada8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011ad98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011ad88u>>(type);
}

BOTW_EXPORT(0x027092e4, &LandHumEnemyUnarmedBattle::construct);
BOTW_EXPORT(0x027095c4, &LandHumEnemyUnarmedBattle::enter_);
BOTW_EXPORT(0x0270eb48, &LandHumEnemyUnarmedBattle::leave_);
BOTW_EXPORT(0x0270ec80, &LandHumEnemyUnarmedBattle::loadParams_);

BOTW_EXPORT(0x02711ab4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02711c08, &LandHumEnemyUnarmedBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
