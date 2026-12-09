// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCTravel.h"

namespace uking::ai {

bool NPCTravel::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cef4u, 0x1048cef0u, 0x10132c00u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ceb4u, 0x1048ceb0u, 0x10132bc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10132bb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10132ba0u>>(type);
}

void NPCTravel::leave_() {}

void NPCTravel::loadParams_() {
    botw::abi::call<void>(0x027c4c94u, this); // base::loadParams_
    getStaticParam(&mWaitHorseReturnDist_s, "WaitHorseReturnDist");
    getStaticParam(&mGiveUpWaitHorseTime_s, "GiveUpWaitHorseTime");
}

bool NPCTravel::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x027d04bc, &NPCTravel::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027d05b8, &NPCTravel::leave_);
BOTW_EXPORT(0x027cfd24, &NPCTravel::loadParams_);

BOTW_EXPORT(0x027d05bc, &NPCTravel::hasPreDeleteCb);

} // namespace uking::ai
