// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCRunaway.h"
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct NpcGParamObjView {
    BOTW_PAD(0x00, 0xbc);
    be<u32> mFieldBC{};
};
BOTW_CHECK_OFFSET(NpcGParamObjView, mFieldBC, 0xbc);

} // namespace

bool NPCRunaway::init_(sead::Heap* heap) {
    (void)heap;
    using NpcType = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x10131544u>;
    mNpcActor = dynamicCast<NpcType>(rawPtr(mActor), 0xe8u);
    auto* actor = reinterpret_cast<const ActorView*>(rawPtr(mActor));
    auto* gparam_obj = static_cast<const NpcGParamObjView*>(
        getGParamListObj(rawPtr(actor->mParamHandler->mGParamList), 38u));
    mGParamValue = gparam_obj->mFieldBC;
    return true;
}

void NPCRunaway::loadParams_() {
    getStaticParam(&mReleaseDistance_s, "ReleaseDistance");
    getStaticParam(&mCorneredDistance_s, "CorneredDistance");
    getStaticParam(&mStandRateTime_s, "StandRateTime");
    getStaticParam(&mStandingTime_s, "StandingTime");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mTerrorLayer_d, "TerrorLayer");
    getDynamicParam(&mIsReturnFromDemo_d, "IsReturnFromDemo");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
}

bool NPCRunaway::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ceacu, 0x1048cea8u, 0x10131504u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101314f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101314e4u>>(type);
}

BOTW_EXPORT(0x027c07f4, &NPCRunaway::init_);
BOTW_EXPORT(0x027c37f8, &NPCRunaway::loadParams_);

BOTW_EXPORT(0x027c49b4, &NPCRunaway::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
