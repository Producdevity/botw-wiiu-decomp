#include "Game/Actor/AI/aiWaterSurface4RemainsLava.h"

namespace uking::ai {

bool WaterSurface4RemainsLava::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0296ba3cu, this, heap);
}

void WaterSurface4RemainsLava::leave_() { botw::abi::call<void>(0x0296bac0u, this); }

void WaterSurface4RemainsLava::loadParams_() { botw::abi::call<void>(0x0296baf4u, this); }

BOTW_EXPORT(0x0296c564, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0296b9e8u>);
BOTW_EXPORT(0x0296c5b8, &WaterSurface4RemainsLava::init_);
BOTW_EXPORT(0x0296c5c4, &WaterSurface4RemainsLava::leave_);
BOTW_EXPORT(0x0296c848, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0296c884, &aiPostLeave);
BOTW_EXPORT(0x0296c5c8, &WaterSurface4RemainsLava::loadParams_);

} // namespace uking::ai
