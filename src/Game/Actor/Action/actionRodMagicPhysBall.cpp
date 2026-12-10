// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRodMagicPhysBall.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void RodMagicPhysBall::loadParams_() {
    botw::abi::call<void>(0x021405e4u, this); // base::loadParams_
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getStaticParam(&mChemicalType_s, "ChemicalType");
    getStaticParam(&mBgCheckHeight_s, "BgCheckHeight");
}

bool RodMagicPhysBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a374u, 0x1048a370u, 0x100968e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c60u, 0x10487c64u, 0x100968c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c40u, 0x10487c44u, 0x100968b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x100968a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10096890u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10096880u>>(type);
}

void RodMagicPhysBall::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0xf4);
    if (val_1 == 0) {
        botw::abi::call<void>(0x021405e0u, this);
        return;
    }
    botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
    botw::abi::call<void>(0x021405e0u, this);
}

BOTW_EXPORT(0x0238f574, &RodMagicPhysBall::leave_);
BOTW_EXPORT(0x0238f5bc, &RodMagicPhysBall::loadParams_);

BOTW_EXPORT(0x0238fa60, &RodMagicPhysBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
