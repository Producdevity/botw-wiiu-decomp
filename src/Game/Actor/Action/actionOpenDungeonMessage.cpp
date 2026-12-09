// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenDungeonMessage.h"

namespace uking::action {

void OpenDungeonMessage::loadParams_() { getDynamicParam(&mMessageId_d, "MessageId"); }

bool OpenDungeonMessage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fbcu, 0x10489fc0u, 0x1008b450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008b440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008b430u>>(type);
}

BOTW_EXPORT(0x023469fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02346e0c, &OpenDungeonMessage::loadParams_);
BOTW_EXPORT(0x023475b0, &OpenDungeonMessage::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
