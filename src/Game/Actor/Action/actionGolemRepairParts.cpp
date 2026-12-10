// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGolemRepairParts.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool GolemRepairParts::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104891a8u, 0x104891acu, 0x10065b3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x10065ac4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10065ab4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10065aa4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10065a94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10065a84u>>(type);
}

void GolemRepairParts::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02345624u, this);
    detail::vcallAt<void>(detail::fieldPtr(this, 0x18), 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x18);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
    botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 4u, detail::fieldPtr(this, 0x94));
    u8 val_2 = detail::readField<u8>(this, 0xb);
    detail::writeField<u8>(this, 0xb, static_cast<u8>((val_2 & 0xfffffffbu)));
    botw::abi::call<void>(0x02262f2cu, this);
}

void GolemRepairParts::leave_() {
    botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x94));
    botw::abi::call<void>(0x023fec98u, this);
}

bool GolemRepairParts::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x02263118, &GolemRepairParts::enter_);
BOTW_EXPORT(0x022635e8, &GolemRepairParts::leave_);
BOTW_EXPORT(0x022639dc, &GolemRepairParts::isFinished);
BOTW_EXPORT(0x02263a2c, &GolemRepairParts::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
