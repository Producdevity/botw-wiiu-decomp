// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMove2HomePos.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void Move2HomePos::loadParams_() {
    botw::abi::call<void>(0x022fcadcu, this); // base::loadParams_
    getStaticParam(&mVibDirection_s, "VibDirection");
    getStaticParam(&mVibPattern_s, "VibPattern");
    getStaticParam(&mVibPower_s, "VibPower");
    getStaticParam(&mVibRange_s, "VibRange");
    getStaticParam(&mIsVibration_s, "IsVibration");
}

bool Move2HomePos::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ae4u, 0x10489ae8u, 0x1007cb38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489adcu, 0x10489ae0u, 0x1007cb28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007cb18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007cb08u>>(type);
}

bool Move2HomePos::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022fc7fcu, this, heap);
}
void Move2HomePos::calc_() { botw::abi::tail_call<void>(0x022fc940u, this); }

void Move2HomePos::leave_() {
    botw::abi::call<void>(0x022fca54u, this);
    u32 val_1 = detail::readField<u32>(this, 0x48);
    if (static_cast<s32>(val_1) < 0) {
        return;
    }
    auto* gval_2 = detail::readGlobalPtr(0x1047b444u);
    botw::abi::call<void>(0x0361f468u, gval_2, val_1);
}

BOTW_EXPORT(0x022f855c, &Move2HomePos::leave_);
BOTW_EXPORT(0x022f8348, &Move2HomePos::init_);
BOTW_EXPORT(0x022f8558, &Move2HomePos::calc_);
BOTW_EXPORT(0x022f85a0, &Move2HomePos::loadParams_);

BOTW_EXPORT(0x022f82f4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022fc7a8u>);
BOTW_EXPORT(0x022f87d0, &Move2HomePos::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
