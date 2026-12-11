// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCAttack.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct NpcActorView {
    BOTW_PAD(0x0, 0xb34);
    be<u32> mFlagsB34;
};
BOTW_CHECK_OFFSET(NpcActorView, mFlagsB34, 0xb34);

struct ParamSlotView {
    BOTW_PAD(0x0, 0xcc);
    be<u32> mValueCc;
};
BOTW_CHECK_OFFSET(ParamSlotView, mValueCc, 0xcc);

struct ParamArrayView {
    BOTW_PAD(0x0, 0x240);
    be<u32> mCount;
    gptr<gptr<ParamSlotView>> mEntries;
};
BOTW_CHECK_OFFSET(ParamArrayView, mCount, 0x240);
BOTW_CHECK_OFFSET(ParamArrayView, mEntries, 0x244);

struct ActorParamHolderView {
    BOTW_PAD(0x0, 0x78);
    gptr<ParamArrayView> mParams;
};
BOTW_CHECK_OFFSET(ActorParamHolderView, mParams, 0x78);

struct ActorRootView {
    BOTW_PAD(0x0, 0x39c);
    gptr<ActorParamHolderView> mHolder;
};
BOTW_CHECK_OFFSET(ActorRootView, mHolder, 0x39c);

struct InlineParamPackStorage {
    u8 mEntries[0x680];
    be<s32> mCount;
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

} // namespace

void NPCAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (auto* npc = reinterpret_cast<NpcActorView*>(rawPtr(mNpcActor54)))
        npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) | 0x800u;

    mFlag4c = 1u;
    mFlag4d = 0u;

    const u32 r1 = botw::abi::call<u32>(0x030c499cu, globalRandom());
    const s32 sign = static_cast<s32>(r1 & 2u) - 1;
    const u32 play = static_cast<u32>(static_cast<s32>(*rawPtr(mActionTimePlay_s)));
    const u32 r2 = botw::abi::call<u32>(0x030c499cu, globalRandom());
    const u32 delta = static_cast<u32>((static_cast<u64>(r2) * static_cast<u64>(play)) >> 32);
    const s32 base = static_cast<s32>(*rawPtr(mActionBaseTime_s));
    const f32 action_time =
        static_cast<f32>(static_cast<s32>(base + sign * static_cast<s32>(delta)));
    mActionTimer0 = action_time;
    mActionTimer1 = action_time;
    mActionTimer2 = -1.0f;

    const f32 chance_time = static_cast<f32>(static_cast<s32>(*rawPtr(mEnemyChanceTime_s)));
    mChanceTimer0 = chance_time;
    mChanceTimer1 = chance_time;
    mChanceTimer2 = -1.0f;

    const f32 guard_time = static_cast<f32>(static_cast<s32>(*rawPtr(mGuardModeTime_s)));
    mGuardTimer0 = guard_time;
    mGuardTimer1 = guard_time;
    mGuardTimer2 = -1.0f;

    auto* actor = reinterpret_cast<ActorRootView*>(rawPtr(mActor));
    auto* arr = rawPtr(rawPtr(actor->mHolder)->mParams);
    gptr<ParamSlotView>* entry = rawPtr(arr->mEntries);
    if (static_cast<u32>(arr->mCount) > 38u)
        entry += 38;
    mActionParam50 = static_cast<u32>(rawPtr(*entry)->mValueCc);

    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x0278f274u);
    pack->mCount = 0;

    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012d2e4u>("TargetPos"));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTargetPos_d), key.ptr(), -1);
    }
    {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x1012d2d4u>("TerrorOccurring"));
        botw::abi::call<void>(0x030ec860u, pack.ptr(), 1u, key.ptr(), -1);
    }
    aiChangeChildRaw(this, rodataStr<0x1012d2ccu>("待機"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x0278f310u, 0u, 0u);
}

bool NPCAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce04u, 0x1048ce08u, 0x1012d268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012d258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012d248u>>(type);
}

void NPCAttack::loadParams_() {
    getStaticParam(&mActionBaseTime_s, "ActionBaseTime");
    getStaticParam(&mActionTimePlay_s, "ActionTimePlay");
    getStaticParam(&mActionRate_s, "ActionRate");
    getStaticParam(&mAttackRate_s, "AttackRate");
    getStaticParam(&mAttackModeTime_s, "AttackModeTime");
    getStaticParam(&mGuardModeTime_s, "GuardModeTime");
    getStaticParam(&mEnemyChanceTime_s, "EnemyChanceTime");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mIsBattleStart_d, "IsBattleStart");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mEnemyLink_d, "EnemyLink");
}

BOTW_EXPORT(0x0278c968, &NPCAttack::enter_);
BOTW_EXPORT(0x0278fba0, &NPCAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0278c884, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0278e954, &NPCAttack::loadParams_);

} // namespace uking::ai
