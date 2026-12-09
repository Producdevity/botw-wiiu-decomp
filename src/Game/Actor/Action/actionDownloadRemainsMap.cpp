// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDownloadRemainsMap.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void DownloadRemainsMap::loadParams_() { getDynamicParam(&mIsPlayerClose_d, "IsPlayerClose"); }

bool DownloadRemainsMap::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f64u, 0x10487f68u, 0x10033370u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10033360u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10033350u>>(type);
}

BOTW_EXPORT(0x02165374, &constructAction<DownloadRemainsMap, 0x100333a4u>);
BOTW_EXPORT(0x021653e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02165488, &DownloadRemainsMap::loadParams_);
BOTW_EXPORT(0x02165a78, &DownloadRemainsMap::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
