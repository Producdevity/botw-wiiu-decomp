// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AssassinRoot::loadParams_() {
    botw::abi::call<void>(0x027bdaacu, this); // uking::ai::NPCRoot::loadParams_
    getStaticParam(&mChangeDistance_s, "ChangeDistance");
    getMapUnitParam(&mEquipItem1_m, "EquipItem1");
    getMapUnitParam(&mEquipItem2_m, "EquipItem2");
    getMapUnitParam(&mEquipItem3_m, "EquipItem3");
    getMapUnitParam(&mEquipItem4_m, "EquipItem4");
    getMapUnitParam(&mRideHorseName_m, "RideHorseName");
}

void AssassinRoot::leave_() { botw::abi::call<void>(0x027bd778u, this); }

bool AssassinRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b500u, 0x1048b504u, 0x100d1480u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x100d1450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d1440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d1430u>>(type);
}

bool AssassinRoot::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x02501994, &AssassinRoot::loadParams_);

BOTW_EXPORT(0x02501990, &AssassinRoot::leave_);
BOTW_EXPORT(0x02501bd4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02501c1c, &AssassinRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02501d18, &AssassinRoot::hasPreDeleteCb);

} // namespace uking::ai
