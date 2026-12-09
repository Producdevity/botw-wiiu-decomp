// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChemicalPhysBall.h"

namespace uking::action {

bool ChemicalPhysBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c60u, 0x10487c64u, 0x1002b808u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c40u, 0x10487c44u, 0x1002b7f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x1002b7e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002b7d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002b7c8u>>(type);
}

bool ChemicalPhysBall::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0213ee88u, this, heap);
}

BOTW_EXPORT(0x02140480, &ChemicalPhysBall::init_);
BOTW_EXPORT(0x0214042c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0213ee34u>);
BOTW_EXPORT(0x021407d8, &ChemicalPhysBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
