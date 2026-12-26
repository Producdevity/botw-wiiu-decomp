// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionThrowWeaponByBodyCenter.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ThrowWeaponByBodyCenter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ac7cu, 0x1048ac80u, 0x100b2254u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ac78u, 0x1048ac74u, 0x100b2244u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100b2234u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b2224u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b2214u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b2204u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b21f4u>>(type);
}

void ThrowWeaponByBodyCenter::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x024285f0u, this, params);
}
void ThrowWeaponByBodyCenter::calc_() { botw::abi::tail_call<void>(0x0242889cu, this); }
void ThrowWeaponByBodyCenter::leave_() { botw::abi::tail_call<void>(0x02428ffcu, this); }

void ThrowWeaponByBodyCenter::loadParams_() {
    botw::abi::call<void>(0x02429000u, this);
    getStaticParam(&mASName_s, "ASName");
}

bool ThrowWeaponByBodyCenter::isFinished() const {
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

BOTW_EXPORT(0x02429fe0, &ThrowWeaponByBodyCenter::isFinished);
BOTW_EXPORT(0x02429b18, &ThrowWeaponByBodyCenter::loadParams_);
BOTW_EXPORT(0x02429b0c, &ThrowWeaponByBodyCenter::enter_);
BOTW_EXPORT(0x02429b10, &ThrowWeaponByBodyCenter::calc_);
BOTW_EXPORT(0x02429b14, &ThrowWeaponByBodyCenter::leave_);
BOTW_EXPORT(0x02429ab0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0242859cu>);
BOTW_EXPORT(0x0242a030, &ThrowWeaponByBodyCenter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
