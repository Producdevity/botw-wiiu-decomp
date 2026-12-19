// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossShadowCloneThrow.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

#if BOTW_GUEST_LAYOUT
void initSafeString(void* base, u32 offset) {
    fieldAt<gptr<const void>>(base, offset) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(base, offset + 4u) = gptr<const void>::from_raw(0x10263910u);
}

void initSubobject28(void* base, u32 offset, u32 actor_raw) {
    fieldAt<be<u32>>(base, offset) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(base, offset + 4u) = 0x080000d5u;
    fieldAt<u8>(base, offset + 8u) = 0u;
    fieldAt<be<u32>>(base, offset + 0x0cu) = 0x1014302cu;
    fieldAt<be<u32>>(base, offset + 0x10u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(base) + offset + 0x14u);
    fieldAt<u8>(base, offset + 0x20u) = 0u;
    fieldAt<be<u32>>(base, offset + 0x24u) = 0u;
}
#endif

} // namespace

PriestBossShadowCloneThrow* PriestBossShadowCloneThrow::construct(PriestBossShadowCloneThrow* self,
                                                                  const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PriestBossShadowCloneThrow*>(kOperatorNew, 0x2ccu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1014318cu);

    for (u32 off = 0x20u; off <= 0x2cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    initSafeString(self, 0x30u);
    initSafeString(self, 0x38u);
    fieldAt<be<u32>>(self, 0x40u) = 0u;

    const u32 val_3074 = static_cast<u32>(botw::global_at<be<u32>, 0x10143074u>());
    fieldAt<be<u32>>(self, 0x44u) = val_3074;
    fieldAt<be<u32>>(self, 0x48u) = val_3074;
    fieldAt<be<u32>>(self, 0x4cu) = val_3074;
    fieldAt<be<u32>>(self, 0x50u) = 0u;
    fieldAt<be<u32>>(self, 0x54u) = 0u;

    botw::abi::call<void>(0x0420cbd8u, reinterpret_cast<u8*>(self) + 0x78u, 8u, 0x40u, 0x0283eb04u);

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    initSubobject28(self, 0x278u, actor_raw);
    initSubobject28(self, 0x2a0u, actor_raw);

    fieldAt<u8>(self, 0x2c8u) = 0u;
    fieldAt<u8>(self, 0x2c9u) = 0u;
    fieldAt<u8>(self, 0x2cau) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void PriestBossShadowCloneThrow::loadParams_() {
    getStaticParam(&mShadowCloneOffsetY_s, "ShadowCloneOffsetY");
    getStaticParam(&mShadowCloneRadius_s, "ShadowCloneRadius");
    getStaticParam(&mShadowCloneAngleOffset_s, "ShadowCloneAngleOffset");
    getStaticParam(&mPrepareTimer_s, "PrepareTimer");
    getStaticParam(&mShadowCloneLefeBoneName_s, "ShadowCloneLefeBoneName");
    getStaticParam(&mShadowCloneRightBoneName_s, "ShadowCloneRightBoneName");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossShadowCloneThrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d530u, 0x1048d534u, 0x10142fccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10142fbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10142facu>>(type);
}

BOTW_EXPORT(0x0283ce7c, &PriestBossShadowCloneThrow::construct);
BOTW_EXPORT(0x0283da20, &PriestBossShadowCloneThrow::loadParams_);

BOTW_EXPORT(0x0283eabc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0283ece0, &PriestBossShadowCloneThrow::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
