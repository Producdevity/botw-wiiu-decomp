// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStoneShootEnemyBattle.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void StoneShootEnemyBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mShootItemName_s, "ShootItemName");
}

bool StoneShootEnemyBattle::init_(sead::Heap* heap) { return true; }

bool StoneShootEnemyBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bbd8u, 0x1048bbdcu, 0x1015fc88u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x1015fc78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015fc68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015fc58u>>(type);
}

BOTW_EXPORT(0x02902538, &StoneShootEnemyBattle::loadParams_);

BOTW_EXPORT(0x02902308, &StoneShootEnemyBattle::init_);
BOTW_EXPORT(0x029026f0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029027a8, &StoneShootEnemyBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
