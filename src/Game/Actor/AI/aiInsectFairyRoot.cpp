#include "Game/Actor/AI/aiInsectFairyRoot.h"

namespace uking::ai {

bool InsectFairyRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026d4388u, this, heap);
}

void InsectFairyRoot::leave_() { botw::abi::call<void>(0x026d4784u, this); }

void InsectFairyRoot::loadParams_() { botw::abi::call<void>(0x026d48a8u, this); }

BOTW_EXPORT(0x026d2b6c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026d2bc0, &InsectFairyRoot::init_);
BOTW_EXPORT(0x026d2ca0, &InsectFairyRoot::leave_);
BOTW_EXPORT(0x026d2f88, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026d2fc4, &aiPostLeave);

BOTW_EXPORT(0x026d2b08, (&constructAiZero<InsectFairyRoot, 0x026d42ecu, 0x10113a88u, 0x0u>));
BOTW_EXPORT(0x026d2ca4, &InsectFairyRoot::loadParams_);

} // namespace uking::ai
