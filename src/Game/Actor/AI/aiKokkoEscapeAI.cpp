#include "Game/Actor/AI/aiKokkoEscapeAI.h"

namespace uking::ai {

bool KokkoEscapeAI::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024d1accu, this, heap);
}

void KokkoEscapeAI::leave_() { botw::abi::call<void>(0x024d395cu, this); }

void KokkoEscapeAI::loadParams_() { botw::abi::call<void>(0x024d3aacu, this); }

BOTW_EXPORT(0x026e6b64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024d1a78u>);
BOTW_EXPORT(0x026e6bb8, &KokkoEscapeAI::init_);
BOTW_EXPORT(0x026e6bfc, &KokkoEscapeAI::leave_);
BOTW_EXPORT(0x026e6cdc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e6d18, &aiPostLeave);

BOTW_EXPORT(0x026e6c00, &KokkoEscapeAI::loadParams_);

} // namespace uking::ai
