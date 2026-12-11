// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTargetMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct NpcParamEntryView {
    BOTW_PAD(0x00, 0x6c);
    be<u8> mFlag6c;
};
BOTW_CHECK_OFFSET(NpcParamEntryView, mFlag6c, 0x6c);

struct NpcParamSubView {
    BOTW_PAD(0x00, 0x240);
    be<u32> mEntryCount;
    gptr<gptr<NpcParamEntryView>> mEntries;
};
BOTW_CHECK_OFFSET(NpcParamSubView, mEntryCount, 0x240);
BOTW_CHECK_OFFSET(NpcParamSubView, mEntries, 0x244);

struct NpcParamHolderView {
    BOTW_PAD(0x00, 0x78);
    gptr<NpcParamSubView> mSub;
};
BOTW_CHECK_OFFSET(NpcParamHolderView, mSub, 0x78);

struct NpcMoveActorView {
    BOTW_PAD(0x00, 0x04);
    sead::SafeString mName;
    BOTW_PAD(0x0c, 0x390);
    gptr<NpcParamHolderView> mParamHolder;
};
BOTW_CHECK_OFFSET(NpcMoveActorView, mName, 0x04);
BOTW_CHECK_OFFSET(NpcMoveActorView, mParamHolder, 0x39c);

} // namespace

bool NPCTargetMove::init_(sead::Heap* heap) {
    (void)heap;
    if (detail::readGlobal<u32>(0x104868f4u) == 0) {
        detail::writeGlobal<u32>(0x104868f4u, 1u);
        detail::writeGlobal<u32>(0x104868f8u, 0x10086b14u);
    }

    void* npc = detail::ptrOf(mActor);
    if (npc != nullptr &&
        detail::vcallAt<u32>(npc, 0xe8, 0x0c, detail::globalPtr(0x104868f8u)) == 0) {
        npc = nullptr;
    }
    mNpcActor = npc;

    auto* actor = reinterpret_cast<NpcMoveActorView*>(detail::ptrOf(mActor));
    auto* sub = detail::ptrOf(detail::ptrOf(actor->mParamHolder)->mSub);
    auto* entries = detail::ptrOf(sub->mEntries);
    if (static_cast<u32>(sub->mEntryCount) > 38u)
        entries += 38;

    u8 flags = static_cast<u8>(mMoveFlags);
    if (static_cast<u8>(detail::ptrOf(*entries)->mFlag6c) != 0)
        flags |= 4u;
    else
        flags &= static_cast<u8>(~4u);
    mMoveFlags = flags;

    actor = reinterpret_cast<NpcMoveActorView*>(detail::ptrOf(mActor));
    const char* name = actor->mName.cstr();
    const char* prefix = reinterpret_cast<const char*>(detail::globalPtr(0x10086b40u));
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    bool match = true;
    for (u32 i = 0; static_cast<u8>(prefix[i]) != nul; ++i) {
        if (static_cast<u8>(name[i]) != static_cast<u8>(prefix[i])) {
            match = false;
            break;
        }
    }
    if (match)
        mMoveFlags = static_cast<u8>(flags | 24u);
    return true;
}

void NPCTargetMove::loadParams_() {
    botw::abi::call<void>(0x03116c8cu, this); // uking::action::RandomMoveAction::loadParams_
    getStaticParam(&mUpdateTargetPosInterval_s, "UpdateTargetPosInterval");
    getStaticParam(&mWallHitTime_s, "WallHitTime");
    getStaticParam(&mStopTime_s, "StopTime");
    getStaticParam(&mGoalDistance_s, "GoalDistance");
    getStaticParam(&mRunGoalDistance_s, "RunGoalDistance");
    getStaticParam(&mDistOnFailure_s, "DistOnFailure");
    getStaticParam(&mIsPathOptimization_s, "IsPathOptimization");
    getStaticParam(&mIsShelterFromRain_s, "IsShelterFromRain");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool NPCTargetMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489e44u, 0x10489e40u, 0x10086b24u>,
        sead::RuntimeTypeInfo::TypeNode<0x104881d4u, 0x104881d0u, 0x10086af4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10086ad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10086a5cu>>(type);
}

BOTW_EXPORT(0x0232f5c8, &NPCTargetMove::loadParams_);

BOTW_EXPORT(0x0232c30c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0232c360, &NPCTargetMove::init_);
BOTW_EXPORT(0x0232fda8, &NPCTargetMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
