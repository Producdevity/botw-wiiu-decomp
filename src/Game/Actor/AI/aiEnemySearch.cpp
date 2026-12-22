// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemySearch.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

template <typename Pool> void clearNodePool(Pool& pool) {
    auto* head = &pool.mHead;
    for (auto* node = rawPtr(head->mNext); node != head;) {
        auto* next = rawPtr(node->mNext);
        botw::abi::call<void>(0x0308e808u, node);
        pool.mCount = static_cast<s32>(pool.mCount) - 1;
        auto* elem = reinterpret_cast<gptr<void>*>(reinterpret_cast<u8*>(node) - 0xa0u);
        if (elem != nullptr)
            botw::abi::call<void>(0x03176280u, elem, 2u);
        *elem = pool.mFreeHead;
        pool.mFreeHead = elem;
        node = next;
    }
}

} // namespace

void EnemySearch::enter_(ksys::act::ai::InlineParamPack* params) {
    clearNodePool(mPool48);
    botw::abi::call<void>(0x0277e918u, this, params);
}

void EnemySearch::loadParams_() {
    botw::abi::call<void>(0x0277eed4u, this); // base::loadParams_
    getStaticParam(&mEquipItemSearchIdx_s, "EquipItemSearchIdx");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mSearchDist_s, "SearchDist");
    getStaticParam(&mSearchAng_s, "SearchAng");
    getStaticParam(&mIsUseSight_s, "IsUseSight");
    getStaticParam(&mLineReachableWeaponDist_s, "LineReachableWeaponDist");
}

void EnemySearch::leave_() {
    using SearchEnemyTypeNode =
        sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x100f18d8u>;

    botw::abi::call<void>(0x0277eed0u, this);
    botw::abi::call<void>(0x02950880u, rawPtr(mActor));

    if (void* enemy = dynamicCast<SearchEnemyTypeNode>(rawPtr(mActor), 0xe8u)) {
        const s32 idx = static_cast<s32>(*rawPtr(mEquipItemSearchIdx_s));
        void* slot = botw::abi::call<void*>(0x0294d734u, enemy, idx);
        botw::abi::call<void>(0x020196d0u, enemy, slot);
    }

    clearNodePool(mPool48);
}

bool EnemySearch::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be28u, 0x1048be24u, 0x100f1898u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc40u, 0x1048bc44u, 0x100f1878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f1868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f1858u>>(type);
}

BOTW_EXPORT(0x025e97c0, &EnemySearch::enter_);
BOTW_EXPORT(0x025ebc4c, &EnemySearch::leave_);
BOTW_EXPORT(0x025ebd64, &EnemySearch::loadParams_);

BOTW_EXPORT(0x025edf44, &EnemySearch::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
