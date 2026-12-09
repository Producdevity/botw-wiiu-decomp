// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChanegToLog.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ChanegToLog::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b78u, 0x10487b7cu, 0x10029948u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10029938u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10029928u>>(type);
}

BOTW_EXPORT(0x021353ec, &constructAction<ChanegToLog, 0x10029968u>);
BOTW_EXPORT(0x02135450, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02135650, &ChanegToLog::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
