// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordWhirlSlash.h"

namespace uking::action {

bool SiteBossLswordWhirlSlash::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a74cu, 0x1048a750u, 0x100a2c24u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a70cu, 0x1048a710u, 0x100a2c14u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a704u, 0x1048a708u, 0x100a2c04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a2bf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a2be4u>>(type);
}

void SiteBossLswordWhirlSlash::loadParams_() {
    botw::abi::call<void>(0x023c5f48u,
                          this); // uking::action::SiteBossLswordAtkWithChemical::loadParams_
    getStaticParam(&mEmitChangeDist_s, "EmitChangeDist");
    getStaticParam(&mCircleEmitOffset_s, "CircleEmitOffset");
}

BOTW_EXPORT(0x023cf02c, &SiteBossLswordWhirlSlash::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023ceb3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023c46f4u>);
BOTW_EXPORT(0x023cec3c, &SiteBossLswordWhirlSlash::loadParams_);

} // namespace uking::action
