// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossCreateIceSplinter.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SiteBossCreateIceSplinter::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIgnitionNum_d, "IgnitionNum");
}

bool SiteBossCreateIceSplinter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6e4u, 0x1048a6e8u, 0x100a0ec8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a0eb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a0ea8u>>(type);
}

void SiteBossCreateIceSplinter::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
    u32 val_1 = detail::readField<u32>(this, 0x10);
    botw::abi::call<void>(0x037946f0u, this, val_1, 1u, 0u, 0u, -1.0f);
    detail::writeField<u8>(this, 0x1c, static_cast<u8>(0u));
    detail::writeField<u32>(this, 0x2c, static_cast<u32>(0u));
}

BOTW_EXPORT(0x023c1b64, &SiteBossCreateIceSplinter::enter_);
BOTW_EXPORT(0x023c1a68, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023c20f4, &SiteBossCreateIceSplinter::loadParams_);
BOTW_EXPORT(0x023c2708, &SiteBossCreateIceSplinter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
