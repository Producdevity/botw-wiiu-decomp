// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetMoonType.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/worldMgrView.h"

namespace uking::action {

bool EventSetMoonType::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488550u, 0x10488554u, 0x1004313cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004312cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004311cu>>(type);
}

bool EventSetMoonType::init_(sead::Heap* heap) { return true; }

void EventSetMoonType::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* sky = getWorldMgr()->getSubMgr<WorldSkySubMgrView>(0);
    sky->mMoonType = static_cast<u8>(static_cast<s32>(*mMoonType_d));
}

void EventSetMoonType::leave_() {}

void EventSetMoonType::loadParams_() { getDynamicParam(&mMoonType_d, "MoonType"); }

void EventSetMoonType::calc_() {}

BOTW_EXPORT(0x021c1364, &EventSetMoonType::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021c0eb4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021c0f08, &EventSetMoonType::init_);
BOTW_EXPORT(0x021c0f10, &EventSetMoonType::enter_);
BOTW_EXPORT(0x021c0f44, &EventSetMoonType::leave_);
BOTW_EXPORT(0x021c0f48, &EventSetMoonType::loadParams_);

BOTW_EXPORT(0x021c0e48, &constructAction<EventSetMoonType, 0x10043160u>);
BOTW_EXPORT(0x021c0f40, &EventSetMoonType::calc_);

} // namespace uking::action
