// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionVacuumedItemShootToTarget.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool VacuumedItemShootToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048add4u, 0x1048add8u, 0x100b6974u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100b6964u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100b6954u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b6944u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b6934u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b6924u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b6914u>>(type);
}

void VacuumedItemShootToTarget::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }

bool VacuumedItemShootToTarget::init_(sead::Heap* heap) {
    (void)heap;
    return botw::abi::tail_call<bool>(0x02b7e15cu, detail::fieldPtr(this, 0x24));
}

void VacuumedItemShootToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02344914u, this, params);
    u32 res_1 = botw::abi::call<u32>(0x02b7e1d4u, detail::fieldPtr(this, 0x24));
    if (res_1 != 0) {
        void* ptr_2 = detail::readPtr(this, 0x78);
        u8 val_3 = detail::readField<u8>(ptr_2, 0x0);
        detail::writeField<u8>(this, 0x74, static_cast<u8>(val_3));
        return;
    }
    detail::setFailed(this);
}

void VacuumedItemShootToTarget::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    botw::abi::call<void>(0x0234498cu, this);
    u32 res_3 = botw::abi::call<u32>(0x02b7e7bcu, detail::fieldPtr(this, 0x24));
    if (res_3 == 0) {
        return;
    }
    detail::vcallAt<void>(this, 0xc, 0x104);
}

bool VacuumedItemShootToTarget::isFinished() const {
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

BOTW_EXPORT(0x02444e58, &VacuumedItemShootToTarget::init_);
BOTW_EXPORT(0x02444e60, &VacuumedItemShootToTarget::enter_);
BOTW_EXPORT(0x02444ec8, &VacuumedItemShootToTarget::calc_);
BOTW_EXPORT(0x02445088, &VacuumedItemShootToTarget::isFinished);
BOTW_EXPORT(0x02444f50, &VacuumedItemShootToTarget::leave_);
BOTW_EXPORT(0x024450d8, &VacuumedItemShootToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
