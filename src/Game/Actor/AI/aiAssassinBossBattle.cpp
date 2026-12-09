// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossBattle.h"

namespace uking::ai {

bool AssassinBossBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b40cu, 0x1048b408u, 0x100cd718u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cd708u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cd6f8u>>(type);
}

bool AssassinBossBattle::init_(sead::Heap* heap) { return true; }

void AssassinBossBattle::leave_() {}

bool AssassinBossBattle::handleMessage_(const ksys::Message& message) { return false; }

void AssassinBossBattle::loadParams_() {
    getStaticParam(&mRetFrmDmgAtkTimer_s, "RetFrmDmgAtkTimer");
    getStaticParam(&mIntervalIntensity_s, "IntervalIntensity");
    getStaticParam(&mHomeDist_s, "HomeDist");
    getStaticParam(&mBattleDist_s, "BattleDist");
    getStaticParam(&mDyingLifeRatio_s, "DyingLifeRatio");
    getStaticParam(&mBattleDistSecond_s, "BattleDistSecond");
    getStaticParam(&mAnchorName_s, "AnchorName");
    getStaticParam(&mReturnHeight_s, "ReturnHeight");
}

BOTW_EXPORT(0x024ebd20, &AssassinBossBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024eaa3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024eaa90, &AssassinBossBattle::init_);
BOTW_EXPORT(0x024eb64c, &AssassinBossBattle::leave_);
BOTW_EXPORT(0x024eb784, &AssassinBossBattle::handleMessage_);
BOTW_EXPORT(0x024eb650, &AssassinBossBattle::loadParams_);

} // namespace uking::ai
