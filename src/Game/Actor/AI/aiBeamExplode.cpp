#include "Game/Actor/AI/aiBeamExplode.h"

namespace uking::ai {

bool BeamExplode::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x028a1f68u, this, heap); }

void BeamExplode::leave_() { botw::abi::call<void>(0x028a249cu, this); }

bool BeamExplode::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b598u, 0x1048b59cu, 0x100d3210u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b590u, 0x1048b594u, 0x100d3200u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d31f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d31e0u>>(type);
}

void BeamExplode::loadParams_() { botw::abi::call<void>(0x028a24a0u, this); }

BOTW_EXPORT(0x0250c780, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028a1f14u>);
BOTW_EXPORT(0x0250c7d4, &BeamExplode::init_);
BOTW_EXPORT(0x0250c8b4, &BeamExplode::leave_);
BOTW_EXPORT(0x0250c9b8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250c9f4, &aiPostLeave);
BOTW_EXPORT(0x0250ca00, &BeamExplode::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0250c8b8, &BeamExplode::loadParams_);

} // namespace uking::ai
