// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossAttackRoot.h"

namespace uking::ai {

bool SiteBossAttackRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dab8u, 0x1048dabcu, 0x10154938u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10154928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10154918u>>(type);
}

bool SiteBossAttackRoot::init_(sead::Heap* heap) { return true; }

void SiteBossAttackRoot::enter_(ksys::act::ai::InlineParamPack* params) {}

void SiteBossAttackRoot::leave_() {}

void SiteBossAttackRoot::loadParams_() { getStaticParam(&mEquipWeapon_s, "EquipWeapon"); }

BOTW_EXPORT(0x028ab474, &SiteBossAttackRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028aa468, &SiteBossAttackRoot::init_);
BOTW_EXPORT(0x028aa470, &SiteBossAttackRoot::enter_);
BOTW_EXPORT(0x028aaf80, &SiteBossAttackRoot::leave_);
BOTW_EXPORT(0x028aaf84, &SiteBossAttackRoot::loadParams_);

} // namespace uking::ai
