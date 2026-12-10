// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSmallDamageBackward.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SmallDamageBackward::loadParams_() {
    botw::abi::call<void>(0x022c4434u, this); // base::loadParams_
    getStaticParam(&mIsReStartASByDamage_s, "IsReStartASByDamage");
    getStaticParam(&mASName_s, "ASName");
}

bool SmallDamageBackward::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a870u, 0x1048a874u, 0x100a7598u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489820u, 0x1048981cu, 0x100a7588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x100a7578u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a7568u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a7558u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a7548u>>(type);
}

bool SmallDamageBackward::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022c41ccu, this, heap);
}
void SmallDamageBackward::calc_() { botw::abi::tail_call<void>(0x022c42b8u, this); }
void SmallDamageBackward::leave_() { botw::abi::tail_call<void>(0x022c4430u, this); }

void SmallDamageBackward::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022c4284u, this);
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x90);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x023ec138, &SmallDamageBackward::enter_);
BOTW_EXPORT(0x023ec134, &SmallDamageBackward::init_);
BOTW_EXPORT(0x023ec198, &SmallDamageBackward::calc_);
BOTW_EXPORT(0x023ec19c, &SmallDamageBackward::leave_);
BOTW_EXPORT(0x023ec1a0, &SmallDamageBackward::loadParams_);

BOTW_EXPORT(0x023ec0e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022c4170u>);
BOTW_EXPORT(0x023ec33c, &SmallDamageBackward::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
