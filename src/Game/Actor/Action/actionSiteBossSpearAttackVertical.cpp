// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSpearAttackVertical.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SiteBossSpearAttackVertical::loadParams_() {
    botw::abi::call<void>(0x023d76dcu, this); // uking::action::SiteBossSpearAttackBase::loadParams_
    getStaticParam(&mShockWaveAttackPower_s, "ShockWaveAttackPower");
}

bool SiteBossSpearAttackVertical::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a798u, 0x1048a79cu, 0x100a3e5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a794u, 0x1048a790u, 0x100a3e4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a3e3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a3e2cu>>(type);
}

bool SiteBossSpearAttackVertical::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023d6b8cu, this, heap);
}

void SiteBossSpearAttackVertical::leave_() {
    botw::abi::call<void>(0x023d7618u, this);
    u32 val_1 = detail::readField<u32>(this, 0x90);
    if (val_1 != 0) {
        botw::abi::call<void>(0x0378c734u, detail::fieldPtr(this, 0x90));
        return;
    } else {
        u8 val_2 = detail::readField<u8>(this, 0x94);
        if (val_2 == 0) {
            return;
        }
        botw::abi::call<void>(0x0378c734u, detail::fieldPtr(this, 0x90));
        return;
    }
}

BOTW_EXPORT(0x023d8638, &SiteBossSpearAttackVertical::leave_);
BOTW_EXPORT(0x023d81b0, &SiteBossSpearAttackVertical::init_);
BOTW_EXPORT(0x023d8684, &SiteBossSpearAttackVertical::loadParams_);

BOTW_EXPORT(0x023d89ac, &SiteBossSpearAttackVertical::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
