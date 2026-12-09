// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenDungeonSmallTitle.h"

namespace uking::action {

void OpenDungeonSmallTitle::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
}

bool OpenDungeonSmallTitle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fc4u, 0x10489fc8u, 0x1008b60cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008b5fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008b5ecu>>(type);
}

BOTW_EXPORT(0x02347730, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02347a4c, &OpenDungeonSmallTitle::loadParams_);
BOTW_EXPORT(0x0234820c, &OpenDungeonSmallTitle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
