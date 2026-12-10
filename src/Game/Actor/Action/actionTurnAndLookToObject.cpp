// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnAndLookToObject.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool TurnAndLookToObject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad50u, 0x1048ad4cu, 0x100b47b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104899acu, 0x104899b0u, 0x100b47a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104899a4u, 0x104899a8u, 0x100b4784u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x100b4774u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b4744u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b4734u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b4724u>>(type);
}

bool TurnAndLookToObject::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022e78a0u, this, heap);
}

void TurnAndLookToObject::loadParams_() {
    botw::abi::call<void>(0x022e78a4u, this);
    getDynamicParam(&mIsConfront_d, "IsConfront");
}

void TurnAndLookToObject::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x02435b4c, &TurnAndLookToObject::leave_);
BOTW_EXPORT(0x02435b84, &TurnAndLookToObject::loadParams_);
BOTW_EXPORT(0x02435798, &TurnAndLookToObject::init_);
BOTW_EXPORT(0x02435744, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e764cu>);
BOTW_EXPORT(0x0243685c, &TurnAndLookToObject::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
