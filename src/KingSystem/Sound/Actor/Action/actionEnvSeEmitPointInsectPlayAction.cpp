// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

namespace {

namespace detail = uking::action::detail;

struct EnvSeInsectHandle {
    be<u32> mEvent;
    be<u32> mEventId;
};
BOTW_CHECK_SIZE(EnvSeInsectHandle, 0x08);

void fadeInsectHandle(EnvSeInsectHandle* handle, s32 fade_frames) {
    if (auto* ev = detail::globalPtr<u8>(static_cast<u32>(handle->mEvent))) {
        if (detail::readField<u32>(ev, 0x0c) == static_cast<u32>(handle->mEventId)) {
            void* user_inst = detail::readPtr<void>(ev, 0x10);
            auto* key_holder = detail::readPtr<u8>(ev, 0x14);
            const char* key_name = detail::readPtr<const char>(key_holder, 0x00);
            botw::abi::call<void>(0x03b9f470u, user_inst,
                                  detail::globalPtr<const char>(0x102d14ecu), key_name);
            auto* ev2 = detail::globalPtr<u8>(static_cast<u32>(handle->mEvent));
            auto* key_holder2 = detail::readPtr<u8>(ev2, 0x14);
            const char* key_name2 = detail::readPtr<const char>(key_holder2, 0x00);
            botw::abi::call<void>(0x03ba12a8u, user_inst, ev2,
                                  detail::globalPtr<const char>(0x102d14ecu), key_name2);
            auto* ev3 = detail::globalPtr<u8>(static_cast<u32>(handle->mEvent));
            botw::abi::call<void>(0x03b95ad8u, ev3, fade_frames);
        }
    }
}

} // namespace

class EnvSeEmitPointInsectPlayAction : public act::ai::ActionBase {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;
    static constexpr u32 kHeapAlloc = 0x0308e5a0u;
    static constexpr u32 kActionBaseCtor = 0x0379468cu;
    static constexpr u32 kActionBaseDtor = 0x030eb73cu;
    static constexpr u32 kOSGetTime = 0x040050a8u;
    static constexpr u32 kOSGetTimeCalc = 0x040050a8u;
    static constexpr u32 kXLinkUserInstanceLog1 = 0x03b9f470u;
    static constexpr u32 kXLinkUserInstanceLog2 = 0x03ba12a8u;
    static constexpr u32 kXLinkEventFade = 0x03b95ad8u;

    static EnvSeEmitPointInsectPlayAction* construct(EnvSeEmitPointInsectPlayAction* self,
                                                     const void* param);
    static void destroy(EnvSeEmitPointInsectPlayAction* self, s32 flags);
    bool init_(void* heap);
    void enter_();
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const void* type_info) const;

    be<s32> mState;
    be<f32> mTimer;
    be<u32> mField18;
    gptr<EnvSeInsectHandle> mHandle;
    be<u64> mStartTick;
    u8 mFlag28;
    BOTW_PAD(0x29, 0x03);
};
BOTW_CHECK_OFFSET(EnvSeEmitPointInsectPlayAction, mState, 0x10);
BOTW_CHECK_OFFSET(EnvSeEmitPointInsectPlayAction, mTimer, 0x14);
BOTW_CHECK_OFFSET(EnvSeEmitPointInsectPlayAction, mHandle, 0x1c);
BOTW_CHECK_OFFSET(EnvSeEmitPointInsectPlayAction, mStartTick, 0x20);
BOTW_CHECK_OFFSET(EnvSeEmitPointInsectPlayAction, mFlag28, 0x28);

EnvSeEmitPointInsectPlayAction*
EnvSeEmitPointInsectPlayAction::construct(EnvSeEmitPointInsectPlayAction* self, const void* param) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<EnvSeEmitPointInsectPlayAction*>(kOperatorNew, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kActionBaseCtor, self, param);
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x0c) = 0x102d1550u;
    self->mState = -1;
    self->mTimer = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102d1504u));
    self->mField18 = 0u;
    self->mHandle = nullptr;
    self->mStartTick = botw::abi::call<u64>(kOSGetTime);
    self->mFlag28 = 0;
    return self;
#else
    (void)param;
    return self;
#endif
}

void EnvSeEmitPointInsectPlayAction::destroy(EnvSeEmitPointInsectPlayAction* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x0c) = 0x102d1550u;
    if (EnvSeInsectHandle* h = self->mHandle.get()) {
        if (auto* ev = botw::guest_to_host<u8>(static_cast<u32>(h->mEvent))) {
            if (static_cast<u32>(*reinterpret_cast<const be<u32>*>(ev + 0x0c)) ==
                static_cast<u32>(h->mEventId)) {
                void* user_inst = reinterpret_cast<gptr<void>*>(ev + 0x10)->get();
                auto* key_holder = reinterpret_cast<gptr<const u8>*>(ev + 0x14)->get();
                const char* key_name = reinterpret_cast<const gptr<const char>*>(key_holder)->get();
                botw::abi::call<void>(kXLinkUserInstanceLog1, user_inst,
                                      botw::guest_to_host<const char>(0x102d14ecu), key_name);
                auto* ev2 = botw::guest_to_host<u8>(static_cast<u32>(h->mEvent));
                auto* key_holder2 = reinterpret_cast<gptr<const u8>*>(ev2 + 0x14)->get();
                const char* key_name2 =
                    reinterpret_cast<const gptr<const char>*>(key_holder2)->get();
                botw::abi::call<void>(kXLinkUserInstanceLog2, user_inst, ev2,
                                      botw::guest_to_host<const char>(0x102d14ecu), key_name2);
                auto* ev3 = botw::guest_to_host<u8>(static_cast<u32>(h->mEvent));
                botw::abi::call<void>(kXLinkEventFade, ev3, -1);
            }
        }
        botw::abi::call<void>(kOperatorDelete, self->mHandle.get());
        self->mHandle = nullptr;
    }
    botw::abi::call<void>(kActionBaseDtor, reinterpret_cast<u8*>(self) + 4, 2);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

bool EnvSeEmitPointInsectPlayAction::init_(void* heap) {
#if BOTW_GUEST_LAYOUT
    auto* handle = botw::abi::call<EnvSeInsectHandle*>(kHeapAlloc, 8, heap, 4);
    if (handle) {
        handle->mEventId = 0u;
        handle->mEvent = 0u;
    }
    mHandle = handle;
    return true;
#else
    (void)heap;
    return true;
#endif
}

void EnvSeEmitPointInsectPlayAction::enter_() {
#if BOTW_GUEST_LAYOUT
    mState = -1;
    mField18 = 0u;
    mTimer = -1.0f;
    const u64 tick = botw::abi::call<u64>(kOSGetTime);
    mFlag28 = 0;
    mStartTick = tick;
#endif
}

void EnvSeEmitPointInsectPlayAction::calc_() {
    auto* handle = detail::ptrOf(mHandle);
    if (handle == nullptr)
        return;

    auto* world_mgr = detail::readGlobalPtr<u8>(0x1047be88u);
    u8* time_mgr = (detail::readField<u32>(world_mgr, 0x45c) != 0u)
                       ? detail::readPtr<u8>(detail::readPtr<u8>(world_mgr, 0x464), 0x00)
                       : nullptr;
    f32 cur_time = detail::readField<f32>(time_mgr, 0x98);
    u32 weather_state = botw::abi::call<u32>(0x0365e214u, time_mgr);

    const f32 min_active = detail::readGlobal<f32>(0x102d150cu);
    const f32 mid_high = detail::readGlobal<f32>(0x102d1510u);
    const f32 mid_low = detail::readGlobal<f32>(0x102d1514u);
    const u32 default_timer_bits = detail::readGlobal<u32>(0x102d1504u);

    auto* env_mgr = detail::readGlobalPtr<u8>(0x1047c390u);
    if (auto* env = detail::readPtr<u8>(env_mgr, 0x1c)) {
        const f32 override_time = detail::readField<f32>(env, 0xe4);
        if (!(override_time < min_active)) {
            detail::writeField<u32>(this, 0x14, default_timer_bits);
            mState = 0;
            weather_state = 0u;
            cur_time = override_time;
            if (mid_low > cur_time || !(cur_time < mid_high))
                mField18 = 2u;
            else
                mField18 = 1u;
        }
    }

    const f32 one_f = detail::readGlobal<f32>(0x102d1518u);
    auto* rng = detail::readGlobalPtr<u8>(0x1046c948u);
    const auto nextRand01 = [rng, one_f]() -> f32 {
        const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
        const u32 bits = (r >> 9) | 0x3f800000u;
        f32 f{};
        std::memcpy(&f, &bits, sizeof(f));
        return f - one_f;
    };

    if (weather_state != static_cast<u32>(mState)) {
        if (mid_low > cur_time || !(cur_time < mid_high)) {
            if (static_cast<u32>(mField18) != 2u) {
                f32 span;
                const f32 max_time = detail::readGlobal<f32>(0x102d1524u);
                if (!(mid_high > cur_time) && !(cur_time > max_time)) {
                    const f32 delta = max_time - cur_time;
                    span = (cur_time + delta) - cur_time;
                } else {
                    span = (cur_time + min_active) - cur_time;
                }
                mTimer = nextRand01() * span + cur_time;
            }
            mField18 = 2u;
        } else {
            if (static_cast<u32>(mField18) != 1u) {
                const f32 rem = detail::readGlobal<f32>(0x102d151cu) - cur_time;
                f32 span;
                if (rem < min_active) {
                    span = (cur_time + min_active) - cur_time;
                } else {
                    const f32 max_dur = detail::readGlobal<f32>(0x102d1520u);
                    const f32 clamped = (rem > max_dur) ? max_dur : rem;
                    span = (cur_time + clamped) - cur_time;
                }
                mTimer = nextRand01() * span + cur_time;
            }
            mField18 = 1u;
        }
    }

    const f32 target_time = static_cast<f32>(mTimer);
    mState = static_cast<s32>(weather_state);

    if (!(min_active > target_time) && !(cur_time < target_time)) {
        fadeInsectHandle(handle, 120);
        detail::writeField<u32>(this, 0x14, default_timer_bits);
        mFlag28 = 0;
        mStartTick = botw::abi::call<u64>(kOSGetTimeCalc);
    } else if (static_cast<u32>(mField18) == 0u || botw::abi::call<u32>(0x034ff8acu, this) == 0u) {
        fadeInsectHandle(handle, 45);
        mFlag28 = 0;
        mStartTick = botw::abi::call<u64>(kOSGetTimeCalc);
    } else if (auto* ev = detail::globalPtr<u8>(static_cast<u32>(handle->mEvent));
               ev != nullptr &&
               detail::readField<u32>(ev, 0x0c) == static_cast<u32>(handle->mEventId)) {
        mFlag28 = 0;
        mStartTick = botw::abi::call<u64>(kOSGetTimeCalc);
    } else if (mFlag28 == 0) {
        const f32 sec = (nextRand01() * detail::readGlobal<f32>(0x102d1528u)) *
                        detail::readGlobal<f32>(0x102d152cu);
        const u64 ms = botw::abi::call<u64>(0x0421184cu, sec);
        const u64 freq = detail::readGlobal<u64>(0x1054ab18u);
        const u64 delay_ticks = botw::abi::call<u64>(0x04211df0u, ms * freq, 1000ULL);
        mStartTick = delay_ticks + botw::abi::call<u64>(kOSGetTimeCalc);
        mFlag28 = 1;
    } else {
        const u64 now = botw::abi::call<u64>(kOSGetTimeCalc);
        if (static_cast<u64>(mStartTick) < now) {
            const u32 asset_addr = (static_cast<u32>(mField18) == 1u) ? 0x102d153cu : 0x102d1530u;
            const u64 handle_val = botw::abi::call<u64>(
                0x0359baa8u, detail::ptrOf(mActor), detail::globalPtr<const char>(asset_addr), 0u);
            handle->mEvent = static_cast<u32>(handle_val >> 32);
            handle->mEventId = static_cast<u32>(handle_val & 0xffffffffu);
            if (auto* new_ev = detail::globalPtr<u8>(static_cast<u32>(handle->mEvent));
                new_ev != nullptr &&
                detail::readField<u32>(new_ev, 0x0c) == static_cast<u32>(handle->mEventId)) {
                detail::writeField<u32>(new_ev, 0x00, detail::readField<u32>(new_ev, 0x00) & ~2u);
            }
            mFlag28 = 0;
            mStartTick = botw::abi::call<u64>(kOSGetTimeCalc);
        }
    }

    if (detail::readGlobal<u32>(0x10493fe0u) == 0u) {
        detail::writeGlobal<u32>(0x10493fe0u, 1u);
        detail::writeGlobal<u32>(0x10493fe4u, 0x102d14dcu);
    }
    if (auto* actor = detail::ptrOf(mActor)) {
        if (detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr<u8>(0x10493fe4u)) != 0u) {
            auto* cur_ev = detail::globalPtr<u8>(static_cast<u32>(handle->mEvent));
            const bool active = cur_ev != nullptr && detail::readField<u32>(cur_ev, 0x0c) ==
                                                         static_cast<u32>(handle->mEventId);
            detail::writeField<u8>(actor, 0x545, active ? 1u : 0u);
        }
    }
}

void EnvSeEmitPointInsectPlayAction::leave_() {
#if BOTW_GUEST_LAYOUT
    if (EnvSeInsectHandle* h = mHandle.get()) {
        if (auto* ev = botw::guest_to_host<u8>(static_cast<u32>(h->mEvent))) {
            if (static_cast<u32>(*reinterpret_cast<const be<u32>*>(ev + 0x0c)) ==
                static_cast<u32>(h->mEventId)) {
                void* user_inst = reinterpret_cast<gptr<void>*>(ev + 0x10)->get();
                auto* key_holder = reinterpret_cast<gptr<const u8>*>(ev + 0x14)->get();
                const char* key_name = reinterpret_cast<const gptr<const char>*>(key_holder)->get();
                botw::abi::call<void>(kXLinkUserInstanceLog1, user_inst,
                                      botw::guest_to_host<const char>(0x102d14ecu), key_name);
                auto* ev2 = botw::guest_to_host<u8>(static_cast<u32>(h->mEvent));
                auto* key_holder2 = reinterpret_cast<gptr<const u8>*>(ev2 + 0x14)->get();
                const char* key_name2 =
                    reinterpret_cast<const gptr<const char>*>(key_holder2)->get();
                botw::abi::call<void>(kXLinkUserInstanceLog2, user_inst, ev2,
                                      botw::guest_to_host<const char>(0x102d14ecu), key_name2);
                auto* ev3 = botw::guest_to_host<u8>(static_cast<u32>(h->mEvent));
                botw::abi::call<void>(kXLinkEventFade, ev3, -1);
            }
        }
    }
#endif
}

bool EnvSeEmitPointInsectPlayAction::checkDerivedRuntimeTypeInfo(const void* type_info) const {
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
    if (check_rtti(0x1048fd38u, 0x10493fecu, 0x102d14bcu))
        return true;
    if (check_rtti(0x10485ed4u, 0x10486d3cu, 0x102d14acu))
        return true;
    return check_rtti(0x10485ed0u, 0x10486d38u, 0x102d149cu);
#else
    (void)type_info;
    return false;
#endif
}

BOTW_EXPORT(0x034ff690, &EnvSeEmitPointInsectPlayAction::construct);
BOTW_EXPORT(0x034ff724, &EnvSeEmitPointInsectPlayAction::destroy);
BOTW_EXPORT(0x034ff800, &EnvSeEmitPointInsectPlayAction::init_);
BOTW_EXPORT(0x034ff850, &EnvSeEmitPointInsectPlayAction::enter_);
BOTW_EXPORT(0x034ff9b8, &EnvSeEmitPointInsectPlayAction::calc_);
BOTW_EXPORT(0x035001d8, &EnvSeEmitPointInsectPlayAction::checkDerivedRuntimeTypeInfo);

} // namespace ksys::snd
