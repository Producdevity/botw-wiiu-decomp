// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMagicBattle.h"

namespace uking::ai {

void MagicBattle::loadParams_() {
    botw::abi::call<void>(0x025964c4u, this); // uking::ai::EnemyBattle::loadParams_
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mBreathSize_s, "BreathSize");
    getStaticParam(&mMagicName_s, "MagicName");
    getStaticParam(&mMagicPer_s, "MagicPer");
    getStaticParam(&mAttackPowDirect_s, "AttackPowDirect");
}

bool MagicBattle::init_(sead::Heap* heap) { return true; }

bool MagicBattle::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cba0u, 0x1048cba4u, 0x10124ce8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b288u, 0x1048b284u, 0x10124cc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10124cb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10124c40u>>(type);
}

BOTW_EXPORT(0x02756d78, &MagicBattle::loadParams_);

BOTW_EXPORT(0x02756798, &MagicBattle::init_);
BOTW_EXPORT(0x027579fc, &MagicBattle::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
