#include "Game/Actor/AI/aiGolemRWeakPointRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool GolemRWeakPointRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026664fcu, this, heap);
}

void GolemRWeakPointRoot::leave_() { botw::abi::call<void>(0x026669acu, this); }

void GolemRWeakPointRoot::loadParams_() { botw::abi::call<void>(0x026669e4u, this); }

bool GolemRWeakPointRoot::handleMessage_(const ksys::Message& message) {
    if (msgType(message) == 0x080000aau) {
        fieldAt<u8>(this, 0x174u) = 1u;
        const auto* payload = virtualCall<const be<u32>*>(&message, 0u, 1u);
        fieldAt<be<u32>>(this, 0x164u) = payload[0];
        fieldAt<be<u32>>(this, 0x168u) = payload[1];
        fieldAt<be<u32>>(this, 0x16cu) = payload[2];
        fieldAt<be<u32>>(this, 0x170u) = payload[3];
        return true;
    }
    return botw::abi::call<bool>(0x026669e8u, this, &message);
}

BOTW_EXPORT(0x026645cc, &GolemRWeakPointRoot::init_);
BOTW_EXPORT(0x026645d8, &GolemRWeakPointRoot::leave_);
BOTW_EXPORT(0x026645e0, &GolemRWeakPointRoot::handleMessage_);
BOTW_EXPORT(0x02664730, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0266476c, &aiPostLeave);

BOTW_EXPORT(0x026645dc, &GolemRWeakPointRoot::loadParams_);

} // namespace uking::ai
