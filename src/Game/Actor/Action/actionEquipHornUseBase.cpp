// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipHornUseBase.h"

namespace uking::action {

bool EquipHornUseBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488284u, 0x10488288u, 0x1003b5f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487af8u, 0x10487afcu, 0x1003b5e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x1003b5d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1003b5c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1003b5b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003b5a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003b598u>>(type);
}

bool EquipHornUseBase::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0242a610u, this, heap);
}

void EquipHornUseBase::loadParams_() {
    botw::abi::call<void>(0x0242a698u, this); // base::loadParams_
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSignalOnTime_s, "SignalOnTime");
}

bool EquipHornUseBase::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x02195a50, &EquipHornUseBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02195640, &EquipHornUseBase::init_);
BOTW_EXPORT(0x021958e4, &EquipHornUseBase::loadParams_);

BOTW_EXPORT(0x02195c14, &EquipHornUseBase::hasPreDeleteCb);

} // namespace uking::action
