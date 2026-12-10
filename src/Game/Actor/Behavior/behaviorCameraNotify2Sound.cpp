// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorCameraNotify2Sound.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct NotifySoundEntry {
    be<u32> mEnterState;
    be<u32> mEnterSoundA;
    be<u32> mEnterSoundB;
    be<u32> mLeaveSoundA;
    be<u32> mLeaveSoundB;
};
BOTW_CHECK_SIZE(NotifySoundEntry, 0x14);

struct SoundPair {
    be<u32> mFirst;
    be<u32> mSecond;
};
BOTW_CHECK_SIZE(SoundPair, 0x08);
#endif
} // namespace

bool CameraNotify2Sound::init_(sead::Heap*) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x02c02908u, this);
#endif
    return true;
}

void CameraNotify2Sound::enter() {
#if BOTW_GUEST_LAYOUT
    auto* self = botw::abi::call<CameraNotify2Sound*>(0x02c0294cu, this);
    const auto* table = botw::guest_to_host<const NotifySoundEntry>(0x10463d3cu);
    botw::GuestLocal<be<u32>> state(static_cast<u32>(table[self->mModeIdx].mEnterState));
    auto* after = botw::abi::call<CameraNotify2Sound*>(0x02c02950u, self, state.ptr());
    const auto& entry = table[after->mModeIdx];
    botw::GuestLocal<SoundPair> pair;
    pair->mFirst = entry.mEnterSoundA;
    pair->mSecond = entry.mEnterSoundB;
    botw::abi::call<void>(0x02c02978u, pair.ptr());
#endif
}

void CameraNotify2Sound::leave() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<be<u32>> state(0u);
    auto* after = botw::abi::call<CameraNotify2Sound*>(0x02c02950u, this, state.ptr());
    const auto* table = botw::guest_to_host<const NotifySoundEntry>(0x10463d3cu);
    const auto& entry = table[after->mModeIdx];
    botw::GuestLocal<SoundPair> pair;
    pair->mFirst = entry.mLeaveSoundA;
    pair->mSecond = entry.mLeaveSoundB;
    botw::abi::call<void>(0x02c02978u, pair.ptr());
#endif
}

BOTW_EXPORT(0x02c02928, &CameraNotify2Sound::init_);
BOTW_EXPORT(0x02c029cc, &CameraNotify2Sound::enter);
BOTW_EXPORT(0x02c02a30, &CameraNotify2Sound::leave);

} // namespace uking::behavior
