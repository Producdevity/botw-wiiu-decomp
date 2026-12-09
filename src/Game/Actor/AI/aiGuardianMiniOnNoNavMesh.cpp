// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniOnNoNavMesh.h"

namespace uking::ai {

bool GuardianMiniOnNoNavMesh::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c4c8u, 0x1048c4ccu, 0x1010a668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010a658u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010a648u>>(type);
}

void GuardianMiniOnNoNavMesh::loadParams_() {
    getStaticParam(&mChangeToIceTimer_s, "ChangeToIceTimer");
}

BOTW_EXPORT(0x0268edfc, &GuardianMiniOnNoNavMesh::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0268eba0, &GuardianMiniOnNoNavMesh::loadParams_);

} // namespace uking::ai
