// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenMessageDialogTrig.h"

namespace uking::action {

void OpenMessageDialogTrig::loadParams_() {
    getDynamicParam(&mCloseDialogOption_d, "CloseDialogOption");
    getDynamicParam(&mIsBecomingSpeaker_d, "IsBecomingSpeaker");
    getDynamicParam(&mIsOverWriteLabelActorName_d, "IsOverWriteLabelActorName");
    getDynamicParam(&mMessageId_d, "MessageId");
}

bool OpenMessageDialogTrig::init_(sead::Heap* heap) { return true; }

bool OpenMessageDialogTrig::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a02cu, 0x1048a030u, 0x1008cb90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008cb80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008cb70u>>(type);
}

BOTW_EXPORT(0x02352abc, &OpenMessageDialogTrig::loadParams_);

BOTW_EXPORT(0x0235226c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02352ab4, &OpenMessageDialogTrig::init_);
BOTW_EXPORT(0x023537d8, &OpenMessageDialogTrig::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
