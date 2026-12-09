// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTreasureSpot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void TreasureSpot::loadParams_() {
    botw::abi::call<void>(0x0255124cu, this); // uking::ai::CommonPickedItem::loadParams_
    getStaticParam(&mGetAttKeyForGuardian_s, "GetAttKeyForGuardian");
    getMapUnitParam(&mTresasureSpotType_m, "TresasureSpotType");
}

bool TreasureSpot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02550610u, this, heap);
}

void TreasureSpot::leave_() { botw::abi::call<void>(0x02551244u, this); }

bool TreasureSpot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0c0u, 0x1048e0c4u, 0x1016bc68u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b3b8u, 0x1048b3bcu, 0x1016bc58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016bc48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016bc38u>>(type);
}

BOTW_EXPORT(0x0293f220, &TreasureSpot::loadParams_);

BOTW_EXPORT(0x0293f0d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02550514u>);
BOTW_EXPORT(0x0293f128, &TreasureSpot::init_);
BOTW_EXPORT(0x0293f21c, &TreasureSpot::leave_);
BOTW_EXPORT(0x0293f464, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0293f4ac, &TreasureSpot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
