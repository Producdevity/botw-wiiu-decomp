// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorPlayerParasailAltitude.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

namespace uking::behavior {

PlayerParasailAltitude* PlayerParasailAltitude::construct(PlayerParasailAltitude* self,
                                                          const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<PlayerParasailAltitude*>(
            kOperatorNew, static_cast<u32>(sizeof(PlayerParasailAltitude)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017f644u);
        self->mRayCast = gptr<void>::from_raw(0u);
        self->mAltitude = 0.0f;
        self->mCounter = 1;
        self->mIsActive = 1;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

void PlayerParasailAltitude::enter() {
#if BOTW_GUEST_LAYOUT
    mAltitude = 0.0f;
    botw::abi::call<void>(0x029cf2c0u, this);
    botw::abi::call<void>(0x029cf318u, this);
    if (static_cast<void*>(mRayCast) != nullptr) {
        botw::abi::call<void>(0x029cf3b4u, this);
        botw::abi::call<void>(0x029cf418u, this);
    }
    mIsActive = 1;
#endif
}

void PlayerParasailAltitude::leave() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x034cc350u, static_cast<void*>(mRayCast));
    mAltitude = 0.0f;
    botw::abi::call<void>(0x029cf2c0u, this);
#endif
}

void PlayerParasailAltitude::calc() {
    static constexpr u32 kRayCastDone = 1u;

    if (detail::ptrOf(mRayCast) == nullptr)
        botw::abi::call<void>(0x029cf318u, this);
    const auto* ray_cast = detail::ptrOf(mRayCast);
    if (ray_cast == nullptr || detail::readField<u32>(ray_cast, 0x50) != kRayCastDone) {
        mCounter = static_cast<s32>(mCounter) + 1;
        return;
    }
    botw::abi::call<void>(0x029cf524u, this);
    botw::abi::call<void>(0x029cf2c0u, this);
    botw::abi::call<void>(0x029cf3b4u, this);
    botw::abi::call<void>(0x029cf418u, this);
}

BOTW_EXPORT(0x029cf5ac, &PlayerParasailAltitude::calc);
BOTW_EXPORT(0x029cf424, &PlayerParasailAltitude::enter);
BOTW_EXPORT(0x029cf648, &PlayerParasailAltitude::leave);

BOTW_EXPORT(0x029cf210, &PlayerParasailAltitude::construct);

} // namespace uking::behavior
