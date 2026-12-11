// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCRoot.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void NPCRoot::onPreDelete() { botw::abi::call<void>(0x02b4199cu, rawPtr(mActor)); }

void NPCRoot::loadParams_() {
    getStaticParam(&mReleaseInterest2Time_s, "ReleaseInterest2Time");
    getStaticParam(&mPlayerHitVelocity_s, "PlayerHitVelocity");
    getStaticParam(&mStaggerUpperASName_s, "StaggerUpperASName");
    getStaticParam(&mStaggerUpperRunASName_s, "StaggerUpperRunASName");
}

bool NPCRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x10130cc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10130cb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10130bd4u>>(type);
}

bool NPCRoot::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x027bdaac, &NPCRoot::loadParams_);

BOTW_EXPORT(0x027c0098, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027c0260, &NPCRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027c04cc, &NPCRoot::hasPreDeleteCb);

BOTW_EXPORT(0x027bdd60, &NPCRoot::onPreDelete);

} // namespace uking::ai
