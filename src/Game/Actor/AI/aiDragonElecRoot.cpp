#include "Game/Actor/AI/aiDragonElecRoot.h"

namespace uking::ai {

bool DragonElecRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02579490u, this, heap);
}

void DragonElecRoot::leave_() { botw::abi::call<void>(0x0257a32cu, this); }

void DragonElecRoot::loadParams_() { botw::abi::call<void>(0x0257a494u, this); }

BOTW_EXPORT(0x0256d8d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0257937cu>);
BOTW_EXPORT(0x0256d924, &DragonElecRoot::init_);
BOTW_EXPORT(0x0256d998, &DragonElecRoot::leave_);
BOTW_EXPORT(0x0256dcb4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0256dcf0, &aiPostLeave);

BOTW_EXPORT(0x0256d99c, &DragonElecRoot::loadParams_);

} // namespace uking::ai
