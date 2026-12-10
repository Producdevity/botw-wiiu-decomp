// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenMessageDialogBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void OpenMessageDialogBase::loadParams_() {
    getDynamicParam(&mCloseDialogOption_d, "CloseDialogOption");
    getDynamicParam(&mMessageOpenDelayTime_d, "MessageOpenDelayTime");
    getDynamicParam(&mIsCloseMessageDialog_d, "IsCloseMessageDialog");
    getDynamicParam(&mIsBecomingSpeaker_d, "IsBecomingSpeaker");
    getDynamicParam(&mIsOverWriteLabelActorName_d, "IsOverWriteLabelActorName");
    getDynamicParam(&mIsWaitAS_d, "IsWaitAS");
    getDynamicParam(&mMessageId_d, "MessageId");
}

bool OpenMessageDialogBase::init_(sead::Heap* heap) { return true; }

bool OpenMessageDialogBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a01cu, 0x1048a020u, 0x1008c998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008c920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008c910u>>(type);
}

void OpenMessageDialogBase::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x44);
    if (val_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
        if (val_2 == 0) {
            return;
        }
        botw::abi::call<void>(0x0370e02cu, val_2);
        return;
    } else {
        u32 res_3 =
            botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x34), detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x34), res_3);
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
        if (val_4 == 0) {
            return;
        }
        botw::abi::call<void>(0x0370e02cu, val_4);
        return;
    }
}

BOTW_EXPORT(0x02351034, &OpenMessageDialogBase::leave_);
BOTW_EXPORT(0x02351094, &OpenMessageDialogBase::loadParams_);

BOTW_EXPORT(0x0234ff70, &OpenMessageDialogBase::init_);
BOTW_EXPORT(0x023520e8, &OpenMessageDialogBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
