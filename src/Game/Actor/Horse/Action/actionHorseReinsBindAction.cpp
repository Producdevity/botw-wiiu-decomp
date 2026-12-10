// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseReinsBindAction.h"

namespace uking::action {

void HorseReinsBindAction::loadParams_() {
    botw::abi::call<void>(0x032ce088u, this); // base::loadParams_
    getDynamicParam(&mIsLeftBind_d, "IsLeftBind");
    getDynamicParam(&mIsRightBind_d, "IsRightBind");
    getDynamicParam(&mRider_d, "Rider");
    getDynamicParam(&mHorse_d, "Horse");
}

bool HorseReinsBindAction::init_(sead::Heap* heap) { return true; }

bool HorseReinsBindAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fde4u, 0x10492cf8u, 0x102a87b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fde0u, 0x10492cf4u, 0x102a87a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8774u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8764u>>(type);
}

void HorseReinsBindAction::calc_() { botw::abi::tail_call<void>(0x032cd8a4u, this); }

BOTW_EXPORT(0x032cc97c, &HorseReinsBindAction::calc_);
BOTW_EXPORT(0x032ccabc, &HorseReinsBindAction::loadParams_);

BOTW_EXPORT(0x032cc6fc, &HorseReinsBindAction::init_);
BOTW_EXPORT(0x032cd088, &HorseReinsBindAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
