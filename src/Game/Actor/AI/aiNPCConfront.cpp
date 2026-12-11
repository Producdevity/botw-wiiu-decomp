// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiNPCConfront.h"

namespace uking::ai {

namespace {

using NpcTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104868f8u, 0x104868f4u, 0x1012e318u>;
using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cdcu, 0x10485cd8u, 0x1012e2e8u>;

struct ActorAcquireHandle {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};

struct InlineParamPackBuf {
    u8 entries[52 * 32]{};
    be<s32> count{};
};

} // namespace

bool NPCConfront::init_(sead::Heap* heap) {
    (void)heap;
    struct NpcGParamObjView {
        BOTW_PAD(0x00, 0x9c);
        u8 mField9c{};
    };
    BOTW_CHECK_OFFSET(NpcGParamObjView, mField9c, 0x9c);
    struct NpcActorFlagsView {
        BOTW_PAD(0x00, 0xb34);
        be<u32> mFlagsB34{};
    };
    BOTW_CHECK_OFFSET(NpcActorFlagsView, mFlagsB34, 0xb34);

    auto* gparam = rawPtr(rawPtr(actorView(rawPtr(mActor))->mParamHandler)->mGParamList);
    auto* obj = static_cast<const NpcGParamObjView*>(getGParamListObj(gparam, 38u));
    mField4c = obj->mField9c;

    using NpcInitType = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x1012e318u>;
    if (auto* npc = dynamicCast<NpcInitType>(rawPtr(mActor), 0xe8u)) {
        auto* view = reinterpret_cast<NpcActorFlagsView*>(npc);
        view->mFlagsB34 = static_cast<u32>(view->mFlagsB34) | 4u;
    }
    return true;
}

void NPCConfront::leave_() { botw::abi::call<void>(0x0294c5ccu, rawPtr(mActor), 1); }

void NPCConfront::loadParams_() {
    getStaticParam(&mCounterGuardCount_s, "CounterGuardCount");
    getStaticParam(&mReleaseDistance_s, "ReleaseDistance");
    getStaticParam(&mReleaseTime_s, "ReleaseTime");
    getStaticParam(&mCounterRate_s, "CounterRate");
    getStaticParam(&mDirectTurnAngle_s, "DirectTurnAngle");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mIsTimeOver_d, "IsTimeOver");
    getDynamicParam(&mIsSitting_d, "IsSitting");
    getDynamicParam(&mIsNeedUnEquipWeapon_d, "IsNeedUnEquipWeapon");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTerrorEmitter_d, "TerrorEmitter");
}

bool NPCConfront::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce34u, 0x1048ce30u, 0x1012e2d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012e2c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012e2b8u>>(type);
}

BOTW_EXPORT(0x027971b0, &NPCConfront::init_);
BOTW_EXPORT(0x02798ee0, &NPCConfront::leave_);
BOTW_EXPORT(0x02798eec, &NPCConfront::loadParams_);

BOTW_EXPORT(0x0279715c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0279a320, &NPCConfront::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
