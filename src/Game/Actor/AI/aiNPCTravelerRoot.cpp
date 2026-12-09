// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCTravelerRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void NPCTravelerRoot::loadParams_() {
    botw::abi::call<void>(0x027bdaacu, this); // uking::ai::NPCRoot::loadParams_
    getStaticParam(&mIsRiderChangableAction_s, "IsRiderChangableAction");
}

void NPCTravelerRoot::leave_() { botw::abi::call<void>(0x027bd778u, this); }

bool NPCTravelerRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cef8u, 0x1048cefcu, 0x101330b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x10133078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10133068u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10133058u>>(type);
}

bool NPCTravelerRoot::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x027d0ffc, &NPCTravelerRoot::loadParams_);

BOTW_EXPORT(0x027d0ff8, &NPCTravelerRoot::leave_);
BOTW_EXPORT(0x027d155c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027d15a4, &NPCTravelerRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027d16a0, &NPCTravelerRoot::hasPreDeleteCb);

} // namespace uking::ai
