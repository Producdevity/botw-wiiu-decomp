// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLastBossRoot.h"

namespace uking::ai {

bool LastBossRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8dcu, 0x1048c8e0u, 0x1011d480u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011d470u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011d460u>>(type);
}

void LastBossRoot::loadParams_() {
    getStaticParam(&mForceRecoverHitMax_s, "ForceRecoverHitMax");
    getStaticParam(&mForceRecoverDamageMax_s, "ForceRecoverDamageMax");
    getStaticParam(&mAddForceRecoverHitNum_s, "AddForceRecoverHitNum");
    getStaticParam(&mAddForceRecoverDamage_s, "AddForceRecoverDamage");
    getStaticParam(&mAuraHPRate_s, "AuraHPRate");
    getStaticParam(&mAuraDemoName_s, "AuraDemoName");
    getStaticParam(&mAuraEntryName_s, "AuraEntryName");
    getStaticParam(&mAuraWallEntry_s, "AuraWallEntry");
    getStaticParam(&mAuraDemoDownEntry_s, "AuraDemoDownEntry");
}

bool LastBossRoot::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x02720c04, &LastBossRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02720cc8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027206d8, &LastBossRoot::loadParams_);

BOTW_EXPORT(0x02720cc0, &LastBossRoot::hasPreDeleteCb);

} // namespace uking::ai
