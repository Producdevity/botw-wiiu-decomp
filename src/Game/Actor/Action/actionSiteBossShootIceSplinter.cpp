// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossShootIceSplinter.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SiteBossShootIceSplinter::loadParams_() {
    getStaticParam(&mThrowIdxOffset_s, "ThrowIdxOffset");
    getStaticParam(&mInitVelocity_s, "InitVelocity");
    getStaticParam(&mThrowASName_s, "ThrowASName");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool SiteBossShootIceSplinter::init_(sead::Heap* heap) { return true; }

bool SiteBossShootIceSplinter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a788u, 0x1048a78cu, 0x100a3690u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a3618u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a3608u>>(type);
}

bool SiteBossShootIceSplinter::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0x30);
    if (val_1 == 0) {
        return false;
    }
    u8 val_2 = detail::readField<u8>(this, 0x31);
    if (val_2 != 0) {
        return false;
    }
    u8 val_3 = detail::readField<u8>(this, 0xb);
    if ((val_3 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_4 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_4 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x023d302c, &SiteBossShootIceSplinter::isFinished);
BOTW_EXPORT(0x023d374c, &SiteBossShootIceSplinter::loadParams_);

BOTW_EXPORT(0x023d30ac, &SiteBossShootIceSplinter::init_);
BOTW_EXPORT(0x023d4410, &SiteBossShootIceSplinter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
