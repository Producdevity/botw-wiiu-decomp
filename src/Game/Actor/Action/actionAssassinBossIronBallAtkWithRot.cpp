// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAssassinBossIronBallAtkWithRot.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool AssassinBossIronBallAtkWithRot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487724u, 0x10487728u, 0x1001def4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487708u, 0x1048770cu, 0x1001dee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001ded4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001dec4u>>(type);
}

bool AssassinBossIronBallAtkWithRot::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x020efc48u, this, heap);
    if (res_1 == 0) {
        return false;
    }
    u32 res_2 = detail::vcallAt<u32>(detail::fieldPtr(this, 0x48), 0x8, 0x3c, heap);
    if (res_2 != 0) {
        return true;
    }
    return false;
}

void AssassinBossIronBallAtkWithRot::calc_() {
    botw::abi::call<void>(0x020f0054u, this);
    botw::abi::call<void>(0x020ef3b4u, this);
    detail::vcallAt<void>(detail::fieldPtr(this, 0x48), 0x8, 0x4c);
}

void AssassinBossIronBallAtkWithRot::leave_() {
    botw::abi::call<void>(0x020f053cu, this);
    detail::vcallAt<void>(detail::fieldPtr(this, 0x48), 0x8, 0x54);
}

BOTW_EXPORT(0x020ef2c4, &AssassinBossIronBallAtkWithRot::init_);
BOTW_EXPORT(0x020ef50c, &AssassinBossIronBallAtkWithRot::calc_);
BOTW_EXPORT(0x020ef554, &AssassinBossIronBallAtkWithRot::leave_);
BOTW_EXPORT(0x020ef270, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020efa3cu>);
BOTW_EXPORT(0x020ef7c0, &AssassinBossIronBallAtkWithRot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
