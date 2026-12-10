// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnToActor.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void TurnToActor::loadParams_() {
    botw::abi::call<void>(0x03119b20u, this); // base::loadParams_
    getDynamicParam(&mASSlot_d, "ASSlot");
    getDynamicParam(&mSequenceBank_d, "SequenceBank");
    getDynamicParam(&mIsIgnoreSame_d, "IsIgnoreSame");
    getDynamicParam(&mIsChangeable_d, "IsChangeable");
    getDynamicParam(&mASName_d, "ASName");
    getDynamicParam(&mDemoASName_d, "DemoASName");
}

bool TurnToActor::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e80u, 0x10487e7cu, 0x1028254cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e78u, 0x10487e74u, 0x1028253cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1028252cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1028251cu>>(type);
}

bool TurnToActor::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x031196d4u, this, heap);
}

void TurnToActor::leave_() {
    botw::abi::call<void>(0x03119aa0u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    if (val_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0370e02cu, val_1);
}

BOTW_EXPORT(0x03117ff8, &TurnToActor::leave_);
BOTW_EXPORT(0x03117f84, &TurnToActor::init_);
BOTW_EXPORT(0x03118038, &TurnToActor::loadParams_);

BOTW_EXPORT(0x03117f30, &ksys::act::ai::ActionBase::destroyBaseDefault<0x03119680u>);
BOTW_EXPORT(0x03119500, &TurnToActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
