// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSandwormLost.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SandwormLost::loadParams_() {
    botw::abi::call<void>(0x025baa68u, this); // uking::ai::EnemyLost::loadParams_
    getStaticParam(&mDiveSandOffset_s, "DiveSandOffset");
}

bool SandwormLost::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025ba6ccu, this, heap);
}

void SandwormLost::leave_() { botw::abi::call<void>(0x025baa64u, this); }

bool SandwormLost::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d848u, 0x1048d84cu, 0x1014d118u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bd44u, 0x1048bd48u, 0x1014d108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014d0f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014d0e8u>>(type);
}

BOTW_EXPORT(0x02883840, &SandwormLost::loadParams_);

BOTW_EXPORT(0x028836fc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025ba678u>);
BOTW_EXPORT(0x02883750, &SandwormLost::init_);
BOTW_EXPORT(0x0288383c, &SandwormLost::leave_);
BOTW_EXPORT(0x02883c38, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02883d84, &SandwormLost::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
