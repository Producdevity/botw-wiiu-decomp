// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossChemicalPlus.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SiteBossChemicalPlus::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6d4u, 0x1048a6d8u, 0x100a0a00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a09f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a09e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a09d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a09c0u>>(type);
}

bool SiteBossChemicalPlus::init_(sead::Heap* heap) { return true; }

void SiteBossChemicalPlus::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mIsDeleteAllChildDevice_s, "IsDeleteAllChildDevice");
    getStaticParam(&mIsSetCanGuardArrowFlag_s, "IsSetCanGuardArrowFlag");
    getStaticParam(&mChemicalLoopASName_s, "ChemicalLoopASName");
    getStaticParam(&mChmicalPlusASName_s, "ChmicalPlusASName");
}

void SiteBossChemicalPlus::leave_() {
    botw::abi::call<void>(0x023fec98u, this);
    u8 val_1 = detail::readField<u8>(this, 0x30);
    if (val_1 != 0) {
        botw::abi::call<void>(0x02950904u, detail::ptrOf(mActor));
        return;
    }
    botw::abi::call<void>(0x023bfae4u, this);
    botw::abi::call<void>(0x02950904u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x023bfcd8, &SiteBossChemicalPlus::leave_);
BOTW_EXPORT(0x023c00a4, &SiteBossChemicalPlus::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023bf9ec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023bfa40, &SiteBossChemicalPlus::init_);
BOTW_EXPORT(0x023bfd20, &SiteBossChemicalPlus::loadParams_);

} // namespace uking::action
