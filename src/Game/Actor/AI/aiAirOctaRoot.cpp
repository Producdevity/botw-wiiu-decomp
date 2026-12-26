#include "Game/Actor/AI/aiAirOctaRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/messageHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void AirOctaRoot::leave_() { botw::abi::call<void>(0x0315a5e0u, this); }

bool AirOctaRoot::handleMessage_(const ksys::Message* message) {
    constexpr u32 kAirOctaMessage = 0x080000c8u;
    constexpr s32 kGetSender = 0x2c;
    constexpr u32 kSender_Mgr = 1;
    constexpr u32 kGetAirOcta = 0x024c6198u;
    constexpr u32 kSetMgr = 0x024c4858u;
    constexpr u32 kEnemyRootHandleMessage = 0x0315a700u;
    if (uking::actor::getMessageType(message) == kAirOctaMessage) {
        const auto* sender = detail::vcallAt<const void*>(message, 0x00, kGetSender);
        if (sender != nullptr && detail::readField<u32>(sender, 0) == kSender_Mgr) {
            if (auto* air_octa = botw::abi::call<void*>(kGetAirOcta, this))
                botw::abi::call<void>(kSetMgr, air_octa, detail::readField<u32>(sender, 4));
        }
    }
    return botw::abi::call<u32>(kEnemyRootHandleMessage, this, message) != 0u;
}

BOTW_EXPORT(0x024c6274, &AirOctaRoot::leave_);
BOTW_EXPORT(0x024c63cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024c6408, &aiPostLeave);

BOTW_EXPORT(0x024c5d68, (&constructAiZero<AirOctaRoot, 0x0315942cu, 0x100c8478u, 0x8u>));
BOTW_EXPORT(0x024c62b8, &AirOctaRoot::handleMessage_);

} // namespace uking::ai
