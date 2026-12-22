#include "Game/Actor/AI/aiStoneOctarockGuardNearTarget.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool StoneOctarockGuardNearTarget::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026d5be4u, this, heap);
}

void StoneOctarockGuardNearTarget::leave_() { botw::abi::call<void>(0x026d5dd8u, this); }

bool StoneOctarockGuardNearTarget::handleMessage_(const ksys::Message& message) {
    if (msgType(message) == 0x03000003u) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x1015f874u>("Guard")) ||
            aiIsCurrentChildRaw(this, rodataStr<0x1015f884u>("Search"))) {
            mStatePad[0x28] = 0u;
        }
    }
    return false;
}

BOTW_EXPORT(0x02900f5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026d5b90u>);
BOTW_EXPORT(0x02900fb0, &StoneOctarockGuardNearTarget::init_);
BOTW_EXPORT(0x029010ac, &StoneOctarockGuardNearTarget::leave_);
BOTW_EXPORT(0x02901104, &StoneOctarockGuardNearTarget::handleMessage_);
BOTW_EXPORT(0x02901394, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029013d0, &aiPostLeave);

} // namespace uking::ai
