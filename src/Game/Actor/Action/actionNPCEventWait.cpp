// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCEventWait.h"

namespace uking::action {

bool NPCEventWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489cf8u, 0x10489cfcu, 0x10083040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10083030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10083020u>>(type);
}

BOTW_EXPORT(0x02313fd4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02314e34, &NPCEventWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
