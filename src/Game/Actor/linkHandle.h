// Handles of effects and sounds that an actor has started. Verified against Wii U v208.
#pragma once

#include "Game/Actor/Action/actionCommon.h"

namespace uking::actor {

/// xlink2::Event
struct LinkEvent {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mId;
    gptr<void> mSystem;
    gptr<gptr<const char>> mAsset;

    const char* getName() const { return action::detail::ptrOf(*action::detail::ptrOf(mAsset)); }
};
BOTW_CHECK_OFFSET(LinkEvent, mId, 0x0c);
BOTW_CHECK_OFFSET(LinkEvent, mSystem, 0x10);
BOTW_CHECK_OFFSET(LinkEvent, mAsset, 0x14);

/// xlink2::Handle: refers to an event as long as the event is not used for something else.
struct LinkHandle {
    gptr<LinkEvent> mEvent;
    be<u32> mId;

    LinkEvent* getEvent() const { return action::detail::ptrOf(mEvent); }
    bool isValid() const { return getEvent() != nullptr && getEvent()->mId == mId; }

    void reset() {
        mId = 0;
        mEvent = nullptr;
    }

    /// Fades the event out. The text describes the call in the log of the system.
    void fade(u32 log_text) const {
        constexpr u32 kFade = 0x03b95ad8u;
        constexpr s32 kDefaultDuration = -1;
        if (!isValid())
            return;
        addLog(log_text);
        botw::abi::call<void>(kFade, getEvent(), kDefaultDuration);
    }

    /// Stops the event at once.
    void kill(u32 log_text) const {
        constexpr u32 kKill = 0x03b95524u;
        if (!isValid())
            return;
        addLog(log_text);
        botw::abi::call<void>(kKill, getEvent());
    }

  private:
    void addLog(u32 log_text) const {
        constexpr u32 kAddSystemLog = 0x03b9f470u;
        constexpr u32 kAddEventLog = 0x03ba12a8u;
        auto* system = action::detail::ptrOf(getEvent()->mSystem);
        const auto* text = action::detail::globalPtr<const char>(log_text);
        botw::abi::call<void>(kAddSystemLog, system, text, getEvent()->getName());
        botw::abi::call<void>(kAddEventLog, system, getEvent(), text, getEvent()->getName());
    }
};
BOTW_CHECK_SIZE(LinkHandle, 0x08);

} // namespace uking::actor
