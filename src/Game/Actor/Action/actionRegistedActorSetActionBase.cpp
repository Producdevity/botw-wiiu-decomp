// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRegistedActorSetActionBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool RegistedActorSetActionBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a1f0u, 0x1048a1f4u, 0x100922b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100922a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10092294u>>(type);
}

bool RegistedActorSetActionBase::init_(sead::Heap* heap) { return true; }

void RegistedActorSetActionBase::leave_() {}

void RegistedActorSetActionBase::loadParams_() {
    getStaticParam(&mTeachSelfRegistedActor_s, "TeachSelfRegistedActor");
}

void RegistedActorSetActionBase::calc_() {
    botw::abi::tail_call<void>(0x02b0f82cu, detail::fieldPtr(this, 0x10));
}

BOTW_EXPORT(0x02371a5c, &RegistedActorSetActionBase::calc_);
BOTW_EXPORT(0x02371ba8, &RegistedActorSetActionBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02371a44, &RegistedActorSetActionBase::init_);
BOTW_EXPORT(0x02371a64, &RegistedActorSetActionBase::leave_);
BOTW_EXPORT(0x02371a68, &RegistedActorSetActionBase::loadParams_);

} // namespace uking::action
