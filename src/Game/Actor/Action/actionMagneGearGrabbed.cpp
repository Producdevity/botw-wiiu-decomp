// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMagneGearGrabbed.h"

#include "Game/Actor/Action/actionCommon.h"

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

void MagneGearGrabbed::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x24, static_cast<u8>(0u));
    detail::writeField<f32>(this, 0x1c, 60.0f);
    detail::writeField<f32>(this, 0x18, 60.0f);
    detail::writeField<f32>(this, 0x20, -1.0f);
    botw::abi::call<void>(0x022f2f3cu, this, 0u);
    mFlags.set(Flag_Changeable);
}

void MagneGearGrabbed::leave_() {
    botw::abi::call<void>(0x022f2f3cu, this, 0u);
    u32 res_1 = botw::abi::call<u32>(0x030ea310u, this);
    if (res_1 == 0) {
        return;
    }
    auto* gval_2 = detail::readGlobalPtr(0x10467be0u);
    if (gval_2 == nullptr) {
        return;
    }
    botw::abi::call<void>(0x02e2a178u, gval_2);
}

BOTW_EXPORT(0x022f2fb8, &MagneGearGrabbed::enter_);
BOTW_EXPORT(0x022f363c, &MagneGearGrabbed::leave_);
BOTW_EXPORT(0x022f3ae8, &MagneGearGrabbed::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022f2ee0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022f2f34, &MagneGearGrabbed::init_);
BOTW_EXPORT(0x022f3690, &MagneGearGrabbed::loadParams_);

} // namespace uking::action
