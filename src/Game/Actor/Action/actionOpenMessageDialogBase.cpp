// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenMessageDialogBase.h"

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

BOTW_EXPORT(0x02351094, &OpenMessageDialogBase::loadParams_);

BOTW_EXPORT(0x0234ff70, &OpenMessageDialogBase::init_);
BOTW_EXPORT(0x023520e8, &OpenMessageDialogBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
