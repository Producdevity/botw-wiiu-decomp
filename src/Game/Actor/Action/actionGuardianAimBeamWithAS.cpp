// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianAimBeamWithAS.h"

namespace uking::action {

bool GuardianAimBeamWithAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048927cu, 0x10489280u, 0x10067f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489274u, 0x10489278u, 0x10067f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10067f30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10067f20u>>(type);
}

bool GuardianAimBeamWithAS::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0226cfd0u, this, heap);
}
void GuardianAimBeamWithAS::leave_() { botw::abi::tail_call<void>(0x0226d074u, this); }

void GuardianAimBeamWithAS::loadParams_() {
    botw::abi::call<void>(0x0226d07cu, this);
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0226d8e4, &GuardianAimBeamWithAS::loadParams_);
BOTW_EXPORT(0x0226d830, &GuardianAimBeamWithAS::init_);
BOTW_EXPORT(0x0226d8e0, &GuardianAimBeamWithAS::leave_);
BOTW_EXPORT(0x0226d7dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0226cf70u>);
BOTW_EXPORT(0x0226dabc, &GuardianAimBeamWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
