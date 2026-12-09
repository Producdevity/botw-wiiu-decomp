// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDestinationTurnWithAnim.h"

namespace uking::action {

void PlayerDestinationTurnWithAnim::loadParams_() {
    botw::abi::call<void>(0x02c81c48u, this); // base::loadParams_
    getDynamicParam(&mIsWaitASFinish_d, "IsWaitASFinish");
    getDynamicParam(&mUsePartBind_d, "UsePartBind");
    getDynamicParam(&mASName_d, "ASName");
}

bool PlayerDestinationTurnWithAnim::init_(sead::Heap* heap) { return true; }

bool PlayerDestinationTurnWithAnim::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fed8u, 0x10490f7cu, 0x101cd4f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048feccu, 0x10490f70u, 0x101cd4e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cd4d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cd4c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cd4b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cd4a0u>>(type);
}

void PlayerDestinationTurnWithAnim::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02c818ecu, this, params);
}
void PlayerDestinationTurnWithAnim::calc_() { botw::abi::tail_call<void>(0x02c81bacu, this); }
void PlayerDestinationTurnWithAnim::leave_() { botw::abi::tail_call<void>(0x02c8285cu, this); }

BOTW_EXPORT(0x02c844f4, &PlayerDestinationTurnWithAnim::enter_);
BOTW_EXPORT(0x02c844f8, &PlayerDestinationTurnWithAnim::calc_);
BOTW_EXPORT(0x02c844fc, &PlayerDestinationTurnWithAnim::leave_);
BOTW_EXPORT(0x02c84500, &PlayerDestinationTurnWithAnim::loadParams_);

BOTW_EXPORT(0x02c84498, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c844ec, &PlayerDestinationTurnWithAnim::init_);
BOTW_EXPORT(0x02c851fc, &PlayerDestinationTurnWithAnim::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
