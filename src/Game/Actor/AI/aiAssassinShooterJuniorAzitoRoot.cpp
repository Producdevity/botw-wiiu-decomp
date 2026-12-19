#include "Game/Actor/AI/aiAssassinShooterJuniorAzitoRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

AssassinShooterJuniorAzitoRoot*
AssassinShooterJuniorAzitoRoot::construct(AssassinShooterJuniorAzitoRoot* self,
                                          const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<AssassinShooterJuniorAzitoRoot*>(kOperatorNew, 0x1d0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02870e30u, self, arg);
    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    self->mVtable = gptr<const void>::from_raw(0x100d1988u);

    fieldAt<be<u32>>(self, 0x16cu) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x170u) = 0x08000040u;
    fieldAt<u8>(self, 0x174u) = 0u;
    fieldAt<be<u32>>(self, 0x178u) = 0x100d18b4u;
    fieldAt<be<u32>>(self, 0x178u) = 0x100d18ccu;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x17cu);
    fieldAt<be<u32>>(self, 0x188u) = 0u;

    const u32 actor_raw2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x18cu) = actor_raw2 + 0x3d4u;
    fieldAt<be<u32>>(self, 0x190u) = 0x08000006u;
    fieldAt<u8>(self, 0x194u) = 0u;
    fieldAt<be<u32>>(self, 0x198u) = 0x100d18b4u;
    fieldAt<be<u32>>(self, 0x198u) = 0x100d18f4u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x19cu);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x1a8u);
    fieldAt<be<u32>>(self, 0x1b4u) = 0x7fffffffu;
    fieldAt<be<u32>>(self, 0x1b8u) = 0u;
    fieldAt<sead::Vector3f>(self, 0x1bcu) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<u8>(self, 0x1c8u) = 0u;
    fieldAt<be<u32>>(self, 0x1ccu) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool AssassinShooterJuniorAzitoRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028710ccu, this, heap);
}

void AssassinShooterJuniorAzitoRoot::leave_() { botw::abi::call<void>(0x028711acu, this); }

void AssassinShooterJuniorAzitoRoot::loadParams_() { botw::abi::call<void>(0x028711b0u, this); }

BOTW_EXPORT(0x025032d4, &AssassinShooterJuniorAzitoRoot::construct);
BOTW_EXPORT(0x0250356c, &AssassinShooterJuniorAzitoRoot::init_);
BOTW_EXPORT(0x02503a1c, &AssassinShooterJuniorAzitoRoot::leave_);
BOTW_EXPORT(0x02503c90, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02503ccc, &aiPostLeave);

BOTW_EXPORT(0x02503a20, &AssassinShooterJuniorAzitoRoot::loadParams_);

} // namespace uking::ai
