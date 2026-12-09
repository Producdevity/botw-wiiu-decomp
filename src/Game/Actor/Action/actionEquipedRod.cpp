// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedRod.h"

namespace uking::action {

void EquipedRod::loadParams_() {
    botw::abi::call<void>(0x03267a68u, this); // base::loadParams_
    getStaticParam(&mMagicCreateYOffset_s, "MagicCreateYOffset");
    getStaticParam(&mMagicShootVelOffset_s, "MagicShootVelOffset");
    getStaticParam(&mIsAxisYTop_s, "IsAxisYTop");
    getStaticParam(&mIsCreateWeaponPosOffset_s, "IsCreateWeaponPosOffset");
    getStaticParam(&mCreatePosOffset_s, "CreatePosOffset");
    getStaticParam(&mAxisYAngle_s, "AxisYAngle");
    getAITreeVariable(&mMagicCreateUnit_a, "MagicCreateUnit");
}

bool EquipedRod::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488268u, 0x10488264u, 0x1003b150u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486efcu, 0x10486f00u, 0x1003b140u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003b120u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003b110u>>(type);
}

void EquipedRod::leave_() { botw::abi::tail_call<void>(0x03267a58u, this); }

BOTW_EXPORT(0x02194b68, &EquipedRod::leave_);
BOTW_EXPORT(0x02194b6c, &EquipedRod::loadParams_);

BOTW_EXPORT(0x02194f58, &EquipedRod::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
