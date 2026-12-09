// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRodMagicPhysBallDivision.h"

namespace uking::action {

void RodMagicPhysBallDivision::loadParams_() {
    botw::abi::call<void>(0x0238f5bcu, this); // uking::action::RodMagicPhysBall::loadParams_
    getStaticParam(&mDivNum_s, "DivNum");
    getStaticParam(&mDivDist_s, "DivDist");
    getStaticParam(&mDivAngle_s, "DivAngle");
    getStaticParam(&mChildName_s, "ChildName");
}

bool RodMagicPhysBallDivision::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a37cu, 0x1048a378u, 0x10096bd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a374u, 0x1048a370u, 0x10096bc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c60u, 0x10487c64u, 0x10096ba0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c40u, 0x10487c44u, 0x10096b90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x10096b80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10096b70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10096b60u>>(type);
}

void RodMagicPhysBallDivision::leave_() { botw::abi::tail_call<void>(0x0238f574u, this); }

BOTW_EXPORT(0x0239093c, &RodMagicPhysBallDivision::leave_);
BOTW_EXPORT(0x02390940, &RodMagicPhysBallDivision::loadParams_);

BOTW_EXPORT(0x02390b94, &RodMagicPhysBallDivision::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
