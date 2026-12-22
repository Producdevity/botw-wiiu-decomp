// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossActorGiantFouthRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

PriestBossActorGiantFouthRoot*
PriestBossActorGiantFouthRoot::construct(PriestBossActorGiantFouthRoot* self, const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<PriestBossActorGiantFouthRoot*>(kOperatorNew, 0xe8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x028017fcu, self, arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1013a6acu);
    self->mStompDistance_s = nullptr;
    self->mStompInAreaTimer_s = nullptr;
    self->mStompAction_s = nullptr;
    self->mStompAlwaysChange_s = nullptr;
    self->mPriestBossMetaAIUnit_a = nullptr;

    const f32 init_f = static_cast<f32>(botw::global_at<be<f32>, 0x1013a634u>());
    fieldAt<sead::Vector3f>(self, 0xb4u) = sead::Vector3f{init_f, init_f, init_f};

    const u32 actor = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0xc0u) = actor + 0x3d4u;
    fieldAt<be<u32>>(self, 0xc4u) = 0x080000d5u;
    fieldAt<u8>(self, 0xc8u) = 0u;
    fieldAt<be<u32>>(self, 0xccu) = 0x1013a5fcu;
    fieldAt<be<u32>>(self, 0xd0u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xd4u);
    fieldAt<u8>(self, 0xe0u) = 0u;
    fieldAt<be<u32>>(self, 0xe4u) = 0u;
#else
    (void)arg;
#endif
    return self;
}

void PriestBossActorGiantFouthRoot::loadParams_() {
    botw::abi::call<void>(0x02804a60u, this); // uking::ai::PriestBossActorGiantRoot::loadParams_
    getStaticParam(&mStompDistance_s, "StompDistance");
    getStaticParam(&mStompInAreaTimer_s, "StompInAreaTimer");
    getStaticParam(&mStompAction_s, "StompAction");
    getStaticParam(&mStompAlwaysChange_s, "StompAlwaysChange");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossActorGiantFouthRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0280320cu, this, heap);
}

void PriestBossActorGiantFouthRoot::leave_() { botw::abi::call<void>(0x02804a28u, this); }

BOTW_EXPORT(0x02800c48, &PriestBossActorGiantFouthRoot::construct);
BOTW_EXPORT(0x02800ee8, &PriestBossActorGiantFouthRoot::loadParams_);

BOTW_EXPORT(0x02800e30, &PriestBossActorGiantFouthRoot::init_);
BOTW_EXPORT(0x02800ee4, &PriestBossActorGiantFouthRoot::leave_);
BOTW_EXPORT(0x028015d0, &aiHandlePendingChildChange);

} // namespace uking::ai
