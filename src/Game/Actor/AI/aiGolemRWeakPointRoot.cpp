#include "Game/Actor/AI/aiGolemRWeakPointRoot.h"

namespace uking::ai {

bool GolemRWeakPointRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026664fcu, this, heap);
}

void GolemRWeakPointRoot::leave_() { botw::abi::call<void>(0x026669acu, this); }

void GolemRWeakPointRoot::loadParams_() { botw::abi::call<void>(0x026669e4u, this); }

BOTW_EXPORT(0x026645cc, &GolemRWeakPointRoot::init_);
BOTW_EXPORT(0x026645d8, &GolemRWeakPointRoot::leave_);
BOTW_EXPORT(0x02664730, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0266476c, &aiPostLeave);

BOTW_EXPORT(0x026645dc, &GolemRWeakPointRoot::loadParams_);

} // namespace uking::ai
