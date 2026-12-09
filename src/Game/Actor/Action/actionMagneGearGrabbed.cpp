// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMagneGearGrabbed.h"

namespace uking::action {

bool MagneGearGrabbed::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a3cu, 0x10489a38u, 0x1007bb3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007bb2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007bb1cu>>(type);
}

bool MagneGearGrabbed::init_(sead::Heap* heap) { return true; }

void MagneGearGrabbed::loadParams_() { getStaticParam(&mConnectDistance_s, "ConnectDistance"); }

BOTW_EXPORT(0x022f3ae8, &MagneGearGrabbed::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022f2ee0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022f2f34, &MagneGearGrabbed::init_);
BOTW_EXPORT(0x022f3690, &MagneGearGrabbed::loadParams_);

} // namespace uking::action
