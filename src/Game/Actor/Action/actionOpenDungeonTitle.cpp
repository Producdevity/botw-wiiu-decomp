// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenDungeonTitle.h"

namespace uking::action {

void OpenDungeonTitle::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
}

bool OpenDungeonTitle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fd4u, 0x10489fd8u, 0x1008b998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008b988u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008b978u>>(type);
}

BOTW_EXPORT(0x02349150, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02349470, &OpenDungeonTitle::loadParams_);
BOTW_EXPORT(0x02349c30, &OpenDungeonTitle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
