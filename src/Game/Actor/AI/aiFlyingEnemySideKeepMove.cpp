// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFlyingEnemySideKeepMove.h"

namespace uking::ai {

void FlyingEnemySideKeepMove::loadParams_() {
    botw::abi::call<void>(0x02618190u, this); // uking::ai::FlyingEnemyDistanceKeepMove::loadParams_
    getStaticParam(&mSideDirType_s, "SideDirType");
}

bool FlyingEnemySideKeepMove::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02616870u, this, heap);
}

void FlyingEnemySideKeepMove::leave_() { botw::abi::call<void>(0x0261818cu, this); }

bool FlyingEnemySideKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bfbcu, 0x1048bfc0u, 0x100f7de4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bfacu, 0x1048bfb0u, 0x100f7dd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f7dc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f7db4u>>(type);
}

BOTW_EXPORT(0x026197f0, &FlyingEnemySideKeepMove::loadParams_);

BOTW_EXPORT(0x02619318, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0261681cu>);
BOTW_EXPORT(0x0261936c, &FlyingEnemySideKeepMove::init_);
BOTW_EXPORT(0x026197ec, &FlyingEnemySideKeepMove::leave_);
BOTW_EXPORT(0x0261992c, &FlyingEnemySideKeepMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
