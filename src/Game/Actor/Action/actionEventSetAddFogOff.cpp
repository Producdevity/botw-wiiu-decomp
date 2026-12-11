// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetAddFogOff.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/worldMgrView.h"

namespace uking::action {

void EventSetAddFogOff::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x24) == 0) {
        void* fog = getWorldMgr()->getSubMgr(4);
        botw::abi::call<void>(0x0365df54u, fog);
        detail::setFinished(this);
    }
}

bool EventSetAddFogOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104884c4u, 0x104884c8u, 0x10041a3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10041a2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10041a1cu>>(type);
}

BOTW_EXPORT(0x021b97d4, &constructAction<EventSetAddFogOff, 0x10041a54u>);
BOTW_EXPORT(0x021b9838, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b9898, &EventSetAddFogOff::calc_);
BOTW_EXPORT(0x021b99ec, &EventSetAddFogOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
