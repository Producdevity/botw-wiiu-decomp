// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiInWaterSelect.h"

namespace uking::ai {

bool InWaterSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c074u, 0x1048c078u, 0x10114bc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10114bb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10114ba8u>>(type);
}

bool InWaterSelect::init_(sead::Heap* heap) { return true; }

void InWaterSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x026d83bcu, this, params);
}

void InWaterSelect::leave_() {}

void InWaterSelect::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mOutWaterDepth_s, "OutWaterDepth");
    getStaticParam(&mIsCheckEveryFrame_s, "IsCheckEveryFrame");
    getStaticParam(&mIsForceChange_s, "IsForceChange");
}

BOTW_EXPORT(0x026d86f4, &InWaterSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026d8360, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026d83b4, &InWaterSelect::init_);
BOTW_EXPORT(0x026d84fc, &InWaterSelect::enter_);
BOTW_EXPORT(0x026d8580, &InWaterSelect::leave_);
BOTW_EXPORT(0x026d8584, &InWaterSelect::loadParams_);

} // namespace uking::ai
