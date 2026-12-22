// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossActorEnemyRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

PriestBossActorEnemyRoot* PriestBossActorEnemyRoot::construct(PriestBossActorEnemyRoot* self,
                                                              const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PriestBossActorEnemyRoot*>(kOperatorNew, 0x16cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e6eb4u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1013a3e4u);
    self->mIsReactionOnDead_s = nullptr;
    self->mPriestBossMetaAIUnit_a = nullptr;
    fieldAt<be<u32>>(self, 0x138u) = 4u;

    fieldAt<be<u32>>(self, 0x13cu) = self->mActor.raw() + 0x3d4u;
    fieldAt<be<u32>>(self, 0x140u) = 0x080000dcu;
    fieldAt<u8>(self, 0x144u) = 0u;
    fieldAt<be<u32>>(self, 0x148u) = 0x1013a2d0u;
    fieldAt<be<u32>>(self, 0x14cu) = 0u;
    fieldAt<be<u32>>(self, 0x150u) = 0u;
    botw::abi::call<void>(0x0378dca0u, &fieldAt<u8>(self, 0x154u));
    fieldAt<be<u32>>(self, 0x160u) = 0u;

    fieldAt<be<u32>>(self, 0x164u) = 0u;
    fieldAt<u8>(self, 0x168u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void PriestBossActorEnemyRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mIsReactionOnDead_s, "IsReactionOnDead");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossActorEnemyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d0f8u, 0x1048d0fcu, 0x1013a2e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x1013a298u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013a288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013a278u>>(type);
}

BOTW_EXPORT(0x027ff540, &PriestBossActorEnemyRoot::construct);
BOTW_EXPORT(0x0280068c, &PriestBossActorEnemyRoot::loadParams_);

BOTW_EXPORT(0x02800974, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02800b34, &PriestBossActorEnemyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
