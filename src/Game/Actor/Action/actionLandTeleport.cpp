// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLandTeleport.h"

namespace uking::action {

void LandTeleport::loadParams_() {
    botw::abi::call<void>(0x02421aa8u, this); // uking::action::TeleportBase::loadParams_
    getStaticParam(&mDistXZ_s, "DistXZ");
    getStaticParam(&mDistY_s, "DistY");
    getStaticParam(&mSearchClosestPointRadius_s, "SearchClosestPointRadius");
    getStaticParam(&mIsNormalizeAxisY_s, "IsNormalizeAxisY");
}

bool LandTeleport::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487040u, 0x1048703cu, 0x10076930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487038u, 0x10487034u, 0x10076920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100768f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100768e0u>>(type);
}

bool LandTeleport::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x024211f4u, this, heap);
}
void LandTeleport::calc_() { botw::abi::tail_call<void>(0x0242169cu, this); }
void LandTeleport::leave_() { botw::abi::tail_call<void>(0x02421a50u, this); }

BOTW_EXPORT(0x022cc1c8, &LandTeleport::init_);
BOTW_EXPORT(0x022cc3dc, &LandTeleport::calc_);
BOTW_EXPORT(0x022cc3e0, &LandTeleport::leave_);
BOTW_EXPORT(0x022cc3e4, &LandTeleport::loadParams_);

BOTW_EXPORT(0x022cc174, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024211a0u>);
BOTW_EXPORT(0x022ccc58, &LandTeleport::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
