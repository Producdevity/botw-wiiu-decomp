// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetSkyPaletteType.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/worldMgrView.h"

namespace uking::action {

void EventSetSkyPaletteType::calc_() {
    auto* cloud = getWorldMgr()->getSubMgr<WorldCloudSubMgrView>(1);
    cloud->mSkyPaletteMode = 2;
    cloud->mSkyPaletteType = *mSkyPalette_d;
    detail::setFinished(this);
}

bool EventSetSkyPaletteType::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488570u, 0x10488574u, 0x10043564u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10043554u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10043544u>>(type);
}

bool EventSetSkyPaletteType::init_(sead::Heap* heap) { return true; }

void EventSetSkyPaletteType::enter_(ksys::act::ai::InlineParamPack* params) {}

void EventSetSkyPaletteType::leave_() {}

void EventSetSkyPaletteType::loadParams_() { getDynamicParam(&mSkyPalette_d, "SkyPalette"); }

BOTW_EXPORT(0x021c2b88, &EventSetSkyPaletteType::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021c26d0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021c2724, &EventSetSkyPaletteType::init_);
BOTW_EXPORT(0x021c272c, &EventSetSkyPaletteType::enter_);
BOTW_EXPORT(0x021c2730, &EventSetSkyPaletteType::calc_);
BOTW_EXPORT(0x021c2768, &EventSetSkyPaletteType::leave_);
BOTW_EXPORT(0x021c276c, &EventSetSkyPaletteType::loadParams_);

BOTW_EXPORT(0x021c2664, &constructAction<EventSetSkyPaletteType, 0x10043588u>);

} // namespace uking::action
