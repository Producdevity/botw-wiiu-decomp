// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemySyncAttack.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

EnemySyncAttack* EnemySyncAttack::construct(EnemySyncAttack* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<EnemySyncAttack*>(kOperatorNew, 0x78u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100f2dc8u);
    self->mNormalASSlot_s = nullptr;
    self->mAttackASSlot_s = nullptr;
    sead::SafeString* strings[5] = {
        &self->mRootNodeName_s, &self->mAttackNodeName_s, &self->mAttackNodeNameWait_s,
        &self->mAttackASName_s, &self->mAtNodeName_s,
    };
    for (sead::SafeString* str : strings) {
        str->mStringTop = gptr<const char>::from_raw(0x10263a00u);
        str->mVtable = gptr<const void>::from_raw(0x10263910u);
    }
    self->mJustAvoidCheckLength_s = nullptr;
    self->mJustAvoidCheckAngle_s = nullptr;
    self->mAttackDistMin_s = nullptr;
    self->mAttackDistMax_s = nullptr;
    self->mAttackInterval_s = nullptr;
    self->mAttackIntervalRand_s = nullptr;
    fieldAt<u8>(self, 0x68u) = 0u;
    fieldAt<u8>(self, 0x69u) = 0u;
    fieldAt<be<f32>>(self, 0x6cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x70u) = 0.0f;
    fieldAt<be<f32>>(self, 0x74u) = -1.0f;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool EnemySyncAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be68u, 0x1048be64u, 0x100f2c30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f2c20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f2c10u>>(type);
}

void EnemySyncAttack::loadParams_() {
    getStaticParam(&mNormalASSlot_s, "NormalASSlot");
    getStaticParam(&mAttackASSlot_s, "AttackASSlot");
    getStaticParam(&mJustAvoidCheckLength_s, "JustAvoidCheckLength");
    getStaticParam(&mJustAvoidCheckAngle_s, "JustAvoidCheckAngle");
    getStaticParam(&mRootNodeName_s, "RootNodeName");
    getStaticParam(&mAttackNodeName_s, "AttackNodeName");
    getStaticParam(&mAttackNodeNameWait_s, "AttackNodeNameWait");
    getStaticParam(&mAttackASName_s, "AttackASName");
    getStaticParam(&mAtNodeName_s, "AtNodeName");
    getStaticParam(&mAttackDistMin_s, "AttackDistMin");
    getStaticParam(&mAttackDistMax_s, "AttackDistMax");
    getStaticParam(&mAttackInterval_s, "AttackInterval");
    getStaticParam(&mAttackIntervalRand_s, "AttackIntervalRand");
}

BOTW_EXPORT(0x025f6614, &EnemySyncAttack::construct);
BOTW_EXPORT(0x025f7ad4, &EnemySyncAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025f6798, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025f7828, &EnemySyncAttack::loadParams_);

} // namespace uking::ai
