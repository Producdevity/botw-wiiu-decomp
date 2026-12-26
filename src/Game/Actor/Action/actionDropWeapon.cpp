// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDropWeapon.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DropWeapon::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048804cu, 0x10488048u, 0x100351f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100351e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100351d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100351c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100351b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100351a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10035194u>>(type);
}

void DropWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02344914u, this, params);
}
void DropWeapon::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }

void DropWeapon::loadParams_() {
    botw::abi::call<void>(0x02344994u, this);
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mWeaponDropSpeedXZ_s, "WeaponDropSpeedXZ");
    getStaticParam(&mWeaponDropSpeedY_s, "WeaponDropSpeedY");
    getStaticParam(&mAngleOffsetY_s, "AngleOffsetY");
    getStaticParam(&mChemReset_s, "ChemReset");
}

void DropWeapon::calc_() {
    botw::abi::call<void>(0x0234498cu, this);
    u32 res_1 = botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 0x46u, 0u, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x02170b74u, this);
}

bool DropWeapon::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x02170d18, &DropWeapon::calc_);
BOTW_EXPORT(0x02171180, &DropWeapon::isFinished);
BOTW_EXPORT(0x02170d70, &DropWeapon::loadParams_);
BOTW_EXPORT(0x02170b70, &DropWeapon::enter_);
BOTW_EXPORT(0x02170d6c, &DropWeapon::leave_);
BOTW_EXPORT(0x021711d0, &DropWeapon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
