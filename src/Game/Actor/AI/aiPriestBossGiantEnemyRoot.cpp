// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiPriestBossGiantEnemyRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

PriestBossGiantEnemyRoot* PriestBossGiantEnemyRoot::construct(PriestBossGiantEnemyRoot* self,
                                                              const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PriestBossGiantEnemyRoot*>(kOperatorNew, 0x25cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027ff540u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1013ea08u);

    fieldAt<be<u32>>(self, 0x16cu) = 0u;
    fieldAt<be<u32>>(self, 0x170u) = 0u;
    fieldAt<be<u32>>(self, 0x174u) = 0u;

    fieldAt<be<u32>>(self, 0x178u) = 0x101af4e8u;
    fieldAt<be<u32>>(self, 0x17cu) = 0x7f800000u;
    fieldAt<be<u32>>(self, 0x180u) = 0x101af500u;
    fieldAt<be<u32>>(self, 0x184u) = 0x7f800000u;

    fieldAt<be<u32>>(self, 0x188u) = 0u;
    fieldAt<be<u32>>(self, 0x18cu) = 0x080000dau;
    fieldAt<u8>(self, 0x190u) = 0u;
    fieldAt<be<u32>>(self, 0x194u) = 0x1013e7fcu;
    fieldAt<be<u32>>(self, 0x198u) = 0u;
    fieldAt<be<u32>>(self, 0x1a8u) = 0u;
    fieldAt<be<u32>>(self, 0x1acu) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x1b0u);

    fieldAt<be<u32>>(self, 0x1dcu) = 0x1013e78cu;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x1bcu);
    fieldAt<be<u32>>(self, 0x1c8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x1ccu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x1d0u) = 0u;
    fieldAt<be<u32>>(self, 0x1d4u) = 0u;
    fieldAt<u8>(self, 0x1d8u) = 0u;
    fieldAt<be<u32>>(self, 0x1dcu) = 0x101ad5e0u;
    fieldAt<be<u32>>(self, 0x1e0u) = 0u;
    fieldAt<be<u32>>(self, 0x1e4u) = 1u;
    fieldAt<be<u32>>(self, 0x1e8u) = 0xffffffffu;

    for (u32 off = 0x1ecu; off <= 0x1f8u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0x1fcu) = 0x1013ebc0u;
    fieldAt<be<u32>>(self, 0x200u) = 0u;
    fieldAt<be<u32>>(self, 0x204u) = 0u;
    fieldAt<be<u32>>(self, 0x208u) = 0u;
    fieldAt<be<f32>>(self, 0x20cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x210u) = 0.0f;
    fieldAt<be<f32>>(self, 0x214u) = -1.0f;

    fieldAt<be<u32>>(self, 0x218u) = 0x1013e83cu;
    fieldAt<be<u32>>(self, 0x21cu) = 0u;
    fieldAt<be<u16>>(self, 0x220u) = 0u;
    fieldAt<be<u16>>(self, 0x222u) = 0u;
    fieldAt<be<u32>>(self, 0x224u) = 0u;

    fieldAt<be<u32>>(self, 0x228u) = 0x1013e86cu;
    fieldAt<be<u32>>(self, 0x22cu) = 0u;
    fieldAt<be<u16>>(self, 0x230u) = 0u;
    fieldAt<be<u16>>(self, 0x232u) = 0u;
    fieldAt<be<u32>>(self, 0x234u) = 0u;

    for (u32 off = 0x238u; off <= 0x244u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0x248u) = 0x1013ebe8u;
    fieldAt<be<u32>>(self, 0x24cu) = 1u;

    fieldAt<be<u32>>(self, 0x250u) = 0u;
    fieldAt<be<u32>>(self, 0x254u) = 0u;
    fieldAt<be<u32>>(self, 0x258u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void PriestBossGiantEnemyRoot::leave_() {
    botw::abi::call<void>(0x02800648u, this);
    botw::abi::call<void>(0x02950880u, rawPtr(mActor));
    auto* dmg1 = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
    virtualCall<void>(dmg1, 0x1cu, 11u, mField1ec);
    auto* dmg2 = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
    virtualCall<void>(dmg2, 0x1cu, 11u, mField238);
}

void PriestBossGiantEnemyRoot::loadParams_() {
    botw::abi::call<void>(0x0280068cu, this); // uking::ai::PriestBossActorEnemyRoot::loadParams_
    getStaticParam(&mInvalidateIronBallDamageFrame_s, "InvalidateIronBallDamageFrame");
    getAITreeVariable(&mPriestBossDownSideASPlaying_a, "PriestBossDownSideASPlaying");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

BOTW_EXPORT(0x0281e21c, &PriestBossGiantEnemyRoot::construct);
BOTW_EXPORT(0x0281f404, &PriestBossGiantEnemyRoot::leave_);
BOTW_EXPORT(0x0281f488, &PriestBossGiantEnemyRoot::loadParams_);

BOTW_EXPORT(0x02820890, &aiHandlePendingChildChange);

} // namespace uking::ai
