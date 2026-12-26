// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/linkHandle.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

namespace {

namespace detail = uking::action::detail;

/// Part of a piece of music that plays its own sound.
struct BgmTrack {
    BOTW_PAD(0x00, 0x04);
    uking::actor::LinkHandle mSound;
};
BOTW_CHECK_OFFSET(BgmTrack, mSound, 0x04);

struct EventBgm {
    static constexpr u32 kState_Loading = 1;

    BOTW_PAD(0x00, 0x6c);
    gptr<void> mFirstTrack;
    be<s32> mTrackNum;
    be<s32> mTrackListOffset;
    BOTW_PAD(0x78, 0x6c);
    be<u32> mState;

    const uking::actor::LinkHandle* getSound() const {
        if (mTrackNum <= 0 || detail::ptrOf(mFirstTrack) == nullptr)
            return nullptr;
        const auto* track =
            detail::fieldPtr<const BgmTrack>(detail::ptrOf(mFirstTrack), -mTrackListOffset);
        return track != nullptr ? &track->mSound : nullptr;
    }
};
BOTW_CHECK_OFFSET(EventBgm, mFirstTrack, 0x6c);
BOTW_CHECK_OFFSET(EventBgm, mTrackNum, 0x70);
BOTW_CHECK_OFFSET(EventBgm, mTrackListOffset, 0x74);
BOTW_CHECK_OFFSET(EventBgm, mState, 0xe4);

/// The same check that sead::DynamicCast does for a piece of music.
const EventBgm* castToEventBgm(void* bgm) {
    constexpr u32 kGuard = 0x10494004u;
    constexpr u32 kInfo = 0x10494008u;
    constexpr u32 kInfoVtable = 0x102d1958u;
    constexpr s32 kCheckDerivedRuntimeTypeInfo = 0x14;
    if (detail::readGlobal<u32>(kGuard) == 0u) {
        detail::writeGlobal<u32>(kGuard, 1u);
        detail::writeGlobal<u32>(kInfo, kInfoVtable);
    }
    if (detail::vcallAt<u32>(bgm, 0, kCheckDerivedRuntimeTypeInfo, detail::globalPtr(kInfo)) == 0u)
        return nullptr;
    return static_cast<const EventBgm*>(bgm);
}

} // namespace

class EventBgmStartAndKeepAction : public act::ai::ActionBase {
  public:
    static EventBgmStartAndKeepAction* construct(EventBgmStartAndKeepAction* self,
                                                 const void* param);
    static void destroy(EventBgmStartAndKeepAction* self, s32 flags);
    void enter_();
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    sead::SafeString mBgmName;
    u8 mStarted;
    BOTW_PAD(0x19, 0x03);
};
BOTW_CHECK_SIZE(EventBgmStartAndKeepAction, 0x1c);
BOTW_CHECK_OFFSET(EventBgmStartAndKeepAction, mBgmName, 0x10);
BOTW_CHECK_OFFSET(EventBgmStartAndKeepAction, mStarted, 0x18);

EventBgmStartAndKeepAction* EventBgmStartAndKeepAction::construct(EventBgmStartAndKeepAction* self,
                                                                  const void* param) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<EventBgmStartAndKeepAction*>(0x0308e578u, 0x1cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, param);
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x0c) = 0x102d1978u;
    self->mBgmName = sead::SafeString::fromGuestAddr(0x10263a00u);
    self->mStarted = 0;
    return self;
#else
    (void)param;
    return self;
#endif
}

void EventBgmStartAndKeepAction::destroy(EventBgmStartAndKeepAction* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x030eb73cu, reinterpret_cast<u8*>(self) + 4, 2);
    if ((flags & 1) != 0)
        botw::abi::call<void>(0x0308e6d0u, self);
#else
    (void)self;
    (void)flags;
#endif
}

void EventBgmStartAndKeepAction::enter_() {
#if BOTW_GUEST_LAYOUT
    void* mgr = botw::abi::call<void*>(0x0351958cu);
    botw::abi::call<void>(0x03527644u, mgr, &mBgmName);
    mStarted = 0;
#endif
}

void EventBgmStartAndKeepAction::calc_() {
    constexpr u32 kGetEventBgmMgr = 0x0351958cu;
    constexpr u32 kFindBgm = 0x0352725cu;
    constexpr u32 kIsPlaying = 0x03b958dcu;
    constexpr s32 kVtable = 0x0c;
    constexpr s32 kIsFailed = 0x24;
    constexpr s32 kIsFinished = 0x2c;
    if (detail::vcallAt<u32>(this, kVtable, kIsFinished) != 0u ||
        detail::vcallAt<u32>(this, kVtable, kIsFailed) != 0u) {
        return;
    }
    auto* found =
        botw::abi::call<void*>(kFindBgm, botw::abi::call<void*>(kGetEventBgmMgr), &mBgmName);
    if (found == nullptr) {
        detail::setFinished(this);
        return;
    }
    const auto* bgm = castToEventBgm(found);
    if (bgm == nullptr) {
        detail::setFailed(this);
        return;
    }
    if (bgm->mState == EventBgm::kState_Loading)
        return;
    const auto* sound = bgm->getSound();
    if (sound == nullptr || !sound->isValid()) {
        detail::setFinished(this);
        return;
    }
    const bool is_playing = botw::abi::call<u32>(kIsPlaying, sound->getEvent()) != 0u;
    if (is_playing)
        mStarted = 1;
    else if (mStarted != 0u)
        detail::setFinished(this);
}

void EventBgmStartAndKeepAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102d1968u));
    const auto* default_val = botw::abi::call<const sead::SafeString*>(kGetDefaultString);
    botw::GuestLocal<act::ai::GhsPmf> pmf;
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = act::ai::ParamPack::kGetString;
    getDynamicParamImpl<0x035015a4u, true>(&mBgmName, key.ptr(), pmf.ptr(), default_val);
#endif
}

bool EventBgmStartAndKeepAction::checkDerivedRuntimeTypeInfo(const void* type_info) const {
#if BOTW_GUEST_LAYOUT
    const auto check_rtti = [type_info](u32 guard_addr, u32 info_addr, u32 vtbl_addr) -> bool {
        auto* guard = botw::guest_to_host<be<u32>>(guard_addr);
        auto* info = botw::guest_to_host<be<u32>>(info_addr);
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *info = vtbl_addr;
        }
        return botw::host_to_guest(type_info) == info_addr;
    };
    if (check_rtti(0x1048fd58u, 0x1049400cu, 0x102d1948u))
        return true;
    if (check_rtti(0x10485ed4u, 0x10486d3cu, 0x102d1938u))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d1928u);
#else
    (void)type_info;
    return false;
#endif
}

BOTW_EXPORT(0x03501084, &EventBgmStartAndKeepAction::construct);
BOTW_EXPORT(0x03501120, &EventBgmStartAndKeepAction::destroy);
BOTW_EXPORT(0x0350117c, &EventBgmStartAndKeepAction::enter_);
BOTW_EXPORT(0x035011b8, &EventBgmStartAndKeepAction::calc_);
BOTW_EXPORT(0x0350135c, &EventBgmStartAndKeepAction::loadParams_);
BOTW_EXPORT(0x0350175c, &EventBgmStartAndKeepAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
