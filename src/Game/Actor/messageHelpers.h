// Views of the messages that actors receive. Verified against Wii U v208.
#pragma once

#include <array>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::actor {

inline u32 getMessageType(const ksys::Message* message) {
    const auto* type = action::detail::vcallAt<const void*>(message, 0x00, 0x24);
    return action::detail::readField<u32>(type, 0);
}

/// Whether the message is meant for one of several receivers.
inline bool hasReceiverIndex(const ksys::Message* message) {
    constexpr s32 kGetReceiverIndex = 0x34;
    constexpr s32 kNoIndex = -1;
    return action::detail::vcallAt<s32>(message, 0x00, kGetReceiverIndex) != kNoIndex;
}

/// Keeps the content of the last message of one type.
struct MessageReceiver {
    BOTW_PAD(0x00, 0x0c);
    std::array<be<u32>, 4> mContent{};
    u8 mIsReceived{};
    BOTW_PAD(0x1d, 0x03);
    gptr<const void> mVtable{};

    void reset() {
        mIsReceived = 0;
        botw::abi::call<void>(0x0378da14u, this);
        action::detail::vcallAt<void>(this, 0x20, 0x1c);
    }

    /// Takes the content of a message if it has the type.
    bool receive(const ksys::Message* message, u32 type) {
        if (getMessageType(message) != type)
            return false;
        mIsReceived = 1;
        mContent = *action::detail::vcallAt<const std::array<be<u32>, 4>*>(message, 0x00, 0x14);
        return true;
    }
};
BOTW_CHECK_SIZE(MessageReceiver, 0x24);
BOTW_CHECK_OFFSET(MessageReceiver, mIsReceived, 0x1c);

} // namespace uking::actor
