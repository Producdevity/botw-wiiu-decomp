// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterBulletRevive.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool RemainsWaterBulletRevive::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a284u, 0x1048a280u, 0x10093908u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a27cu, 0x1048a278u, 0x100938f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a274u, 0x1048a270u, 0x100938e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100938d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100938c8u>>(type);
}

bool RemainsWaterBulletRevive::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0237de2cu, this, heap);
}

void RemainsWaterBulletRevive::loadParams_() {
    botw::abi::call<void>(0x0237de70u, this);
    getStaticParam(&mXLinkKey_s, "XLinkKey");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void RemainsWaterBulletRevive::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0237de30u, this);
    botw::abi::call<void>(0x02b62e68u, detail::ptrOf(mActor), 0u, 0u, 0u);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        botw::abi::call<void>(0x0237c150u, this);
        return;
    }
    botw::abi::call<void>(0x03487920u, val_1);
    botw::abi::call<void>(0x0237c150u, this);
}

void RemainsWaterBulletRevive::calc_() {
    botw::abi::call<void>(0x0237de68u, this);
    botw::abi::call<void>(0x0237c22cu, this);
}

void RemainsWaterBulletRevive::leave_() {
    botw::abi::call<void>(0x0237de6cu, this);
    botw::abi::call<void>(0x02b63234u, detail::ptrOf(mActor), 0u, 0u);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0348799cu, val_1);
}

bool RemainsWaterBulletRevive::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x0383f634u, detail::fieldPtr(this, 0x6c));
    if (res_2 == 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x0237c1c8, &RemainsWaterBulletRevive::enter_);
BOTW_EXPORT(0x0237c27c, &RemainsWaterBulletRevive::calc_);
BOTW_EXPORT(0x0237c2b0, &RemainsWaterBulletRevive::leave_);
BOTW_EXPORT(0x0237c888, &RemainsWaterBulletRevive::isFinished);
BOTW_EXPORT(0x0237c300, &RemainsWaterBulletRevive::loadParams_);
BOTW_EXPORT(0x0237bfa8, &RemainsWaterBulletRevive::init_);
BOTW_EXPORT(0x0237bf54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0237ddd8u>);
BOTW_EXPORT(0x0237c748, &RemainsWaterBulletRevive::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
