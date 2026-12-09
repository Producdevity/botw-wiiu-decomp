// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolemPartRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GolemPartRoot::loadParams_() {
    botw::abi::call<void>(0x028750e4u, this); // base::loadParams_
    getStaticParam(&mChemFieldScale_s, "ChemFieldScale");
    getStaticParam(&mNormalAS_s, "NormalAS");
    getStaticParam(&mActiveAS_s, "ActiveAS");
    getAITreeVariable(&mGolemPartInitialIceMagic_a, "GolemPartInitialIceMagic");
    getAITreeVariable(&mGolemPartInitialBurn_a, "GolemPartInitialBurn");
}

void GolemPartRoot::leave_() { botw::abi::call<void>(0x02875090u, this); }

bool GolemPartRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c280u, 0x1048c284u, 0x10102ae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c278u, 0x1048c27cu, 0x10102ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10102ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10102aa0u>>(type);
}

BOTW_EXPORT(0x0265d7e8, &GolemPartRoot::loadParams_);

BOTW_EXPORT(0x0265d7e4, &GolemPartRoot::leave_);
BOTW_EXPORT(0x0265dc48, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0265dc90, &GolemPartRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
