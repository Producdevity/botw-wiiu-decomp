// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetPaletteType.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetPaletteType::loadParams_() {
    getDynamicParam(&mPaletteType_d, "PaletteType");
    getDynamicParam(&mChangeFrame_d, "ChangeFrame");
    getDynamicParam(&mEndFrame_d, "EndFrame");
    getDynamicParam(&mSpeed_d, "Speed");
}

bool EventSetPaletteType::init_(sead::Heap* heap) { return true; }

void EventSetPaletteType::enter_(ksys::act::ai::InlineParamPack* params) {}

void EventSetPaletteType::leave_() {}

bool EventSetPaletteType::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488558u, 0x1048855cu, 0x10043280u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10043270u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10043260u>>(type);
}

BOTW_EXPORT(0x021c15e8, &EventSetPaletteType::loadParams_);

BOTW_EXPORT(0x021c1420, &constructAction<EventSetPaletteType, 0x100432c4u>);
BOTW_EXPORT(0x021c14b0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021c1504, &EventSetPaletteType::init_);
BOTW_EXPORT(0x021c150c, &EventSetPaletteType::enter_);
BOTW_EXPORT(0x021c15e4, &EventSetPaletteType::leave_);
BOTW_EXPORT(0x021c1f04, &EventSetPaletteType::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
