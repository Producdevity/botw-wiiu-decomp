// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class EnvSeEmitPointBirdPlayAction : public act::ai::ActionBase {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kActionBaseCtor = 0x0379468cu;
    static constexpr u32 kGetTick = 0x040050a8u;
    static constexpr u32 kCalcIntervalSec = 0x034ff08cu;
    static constexpr u32 kFloatToI64 = 0x0421184cu;
    static constexpr u32 kDivI64 = 0x04211df0u;

    static EnvSeEmitPointBirdPlayAction* construct(EnvSeEmitPointBirdPlayAction* self,
                                                   const void* param);
    bool init_(void* heap);
    void enter_();

    be<u64> mStartTick;
    be<u64> mIntervalTick;
    be<u64> mLastTick;
    be<u32> mField28;
    BOTW_PAD(0x2c, 0x04);
};
BOTW_CHECK_SIZE(EnvSeEmitPointBirdPlayAction, 0x30);
BOTW_CHECK_OFFSET(EnvSeEmitPointBirdPlayAction, mStartTick, 0x10);
BOTW_CHECK_OFFSET(EnvSeEmitPointBirdPlayAction, mIntervalTick, 0x18);
BOTW_CHECK_OFFSET(EnvSeEmitPointBirdPlayAction, mLastTick, 0x20);
BOTW_CHECK_OFFSET(EnvSeEmitPointBirdPlayAction, mField28, 0x28);

EnvSeEmitPointBirdPlayAction*
EnvSeEmitPointBirdPlayAction::construct(EnvSeEmitPointBirdPlayAction* self, const void* param) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<EnvSeEmitPointBirdPlayAction*>(kOperatorNew, 0x30u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kActionBaseCtor, self, param);
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x0c) = 0x102d139cu;
    self->mStartTick = botw::abi::call<u64>(kGetTick);
    self->mIntervalTick = 0u;
    self->mLastTick = botw::abi::call<u64>(kGetTick);
    self->mField28 = 0u;
    return self;
#else
    (void)param;
    return self;
#endif
}

bool EnvSeEmitPointBirdPlayAction::init_(void* heap) {
    (void)heap;
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<u8*>(mActor.get());
    auto* actor_name = reinterpret_cast<sead::SafeString*>(actor + 4);
    const auto matches = [actor_name](u32 literal_addr) -> bool {
        botw::GuestLocal<sead::SafeString> target(sead::SafeString::fromGuestAddr(literal_addr));
        actor_name->callAssureTermination();
        actor_name->callAssureTermination();
        const u32 lhs_raw = actor_name->mStringTop.raw();
        target->callAssureTermination();
        const u32 rhs_raw = target->mStringTop.raw();
        if (lhs_raw == rhs_raw)
            return true;
        const char* lhs = actor_name->cstr();
        const char* rhs = target->cstr();
        constexpr s32 kMaxLen = 0x80001;
        for (s32 i = 0; i < kMaxLen; ++i) {
            if (lhs[i] != rhs[i])
                return false;
            if (lhs[i] == '\0')
                return true;
        }
        return false;
    };

    static constexpr u32 kNames[8] = {
        0x102d1270u, 0x102d128cu, 0x102d12f4u, 0x102d12a8u,
        0x102d1310u, 0x102d12c4u, 0x102d12dcu, 0x102d132cu,
    };
    for (u32 i = 0; i < 8; ++i) {
        if (matches(kNames[i])) {
            mField28 = i;
            break;
        }
    }
#endif
    return true;
}

void EnvSeEmitPointBirdPlayAction::enter_() {
#if BOTW_GUEST_LAYOUT
    mStartTick = botw::abi::call<u64>(kGetTick);
    const f32 sec = botw::abi::call<f32>(kCalcIntervalSec, this);
    const f32 scale = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102d1388u));
    const u64 ms = botw::abi::call<u64>(kFloatToI64, sec * scale);
    const u64 tick_freq = static_cast<u64>(*botw::guest_to_host<const be<u64>>(0x1054ab18u));
    const u64 numer = ms * tick_freq;
    mIntervalTick = botw::abi::call<u64>(kDivI64, numer, 1000ULL);
    mLastTick = botw::abi::call<u64>(kGetTick);
#endif
}

BOTW_EXPORT(0x034fe7c8, &EnvSeEmitPointBirdPlayAction::construct);
BOTW_EXPORT(0x034fe8a8, &EnvSeEmitPointBirdPlayAction::init_);
BOTW_EXPORT(0x034ff170, &EnvSeEmitPointBirdPlayAction::enter_);

} // namespace ksys::snd
