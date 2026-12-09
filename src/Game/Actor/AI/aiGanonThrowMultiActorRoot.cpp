// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonThrowMultiActorRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GanonThrowMultiActorRoot::loadParams_() {
    botw::abi::call<void>(0x026485a4u, this); // uking::ai::GanonThrowActorRoot::loadParams_
    getStaticParam(&mPartsName1_s, "PartsName1");
    getStaticParam(&mPartsName2_s, "PartsName2");
    getStaticParam(&mPartsName3_s, "PartsName3");
    getStaticParam(&mPartsName4_s, "PartsName4");
    getStaticParam(&mPartsName5_s, "PartsName5");
    getStaticParam(&mPartsName6_s, "PartsName6");
    getStaticParam(&mPartsName7_s, "PartsName7");
    getStaticParam(&mPartsName8_s, "PartsName8");
}

void GanonThrowMultiActorRoot::leave_() { botw::abi::call<void>(0x026484a8u, this); }

bool GanonThrowMultiActorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c190u, 0x1048c194u, 0x100ff3d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c188u, 0x1048c18cu, 0x100ff3c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ff3b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ff3a0u>>(type);
}

BOTW_EXPORT(0x0264a558, &GanonThrowMultiActorRoot::loadParams_);

BOTW_EXPORT(0x0264a554, &GanonThrowMultiActorRoot::leave_);
BOTW_EXPORT(0x0264b4ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0264b4fc, &GanonThrowMultiActorRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
