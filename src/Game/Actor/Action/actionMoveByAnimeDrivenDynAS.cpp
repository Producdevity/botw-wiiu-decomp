// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveByAnimeDrivenDynAS.h"

namespace uking::action {

bool MoveByAnimeDrivenDynAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489af4u, 0x10489af8u, 0x1007d280u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487558u, 0x1048755cu, 0x1007d270u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007d260u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007d250u>>(type);
}

bool MoveByAnimeDrivenDynAS::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022fa484u, this, heap);
}
void MoveByAnimeDrivenDynAS::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022fa48cu, this, params);
}
void MoveByAnimeDrivenDynAS::calc_() { botw::abi::tail_call<void>(0x022fa8e0u, this); }
void MoveByAnimeDrivenDynAS::leave_() { botw::abi::tail_call<void>(0x022fac4cu, this); }

void MoveByAnimeDrivenDynAS::loadParams_() {
    botw::abi::call<void>(0x022fac6cu, this);
    getDynamicParam(&mDynASKeyName_d, "DynASKeyName");
}

BOTW_EXPORT(0x022fb568, &MoveByAnimeDrivenDynAS::loadParams_);
BOTW_EXPORT(0x022fb558, &MoveByAnimeDrivenDynAS::init_);
BOTW_EXPORT(0x022fb55c, &MoveByAnimeDrivenDynAS::enter_);
BOTW_EXPORT(0x022fb560, &MoveByAnimeDrivenDynAS::calc_);
BOTW_EXPORT(0x022fb564, &MoveByAnimeDrivenDynAS::leave_);
BOTW_EXPORT(0x022fb504, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022fa430u>);
BOTW_EXPORT(0x022fb96c, &MoveByAnimeDrivenDynAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
