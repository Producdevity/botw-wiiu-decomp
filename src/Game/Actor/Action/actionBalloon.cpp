// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBalloon.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void Balloon::loadParams_() {
    botw::abi::call<void>(0x02102ec4u, this); // uking::action::BalloonBase::loadParams_
    getStaticParam(&mLength_s, "Length");
    getStaticParam(&mRopeActorName_s, "RopeActorName");
    getMapUnitParam(&mRopeHungActOffset_m, "RopeHungActOffset");
}

bool Balloon::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487854u, 0x10487858u, 0x10021240u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048784cu, 0x10487850u, 0x10021230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10021210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10021200u>>(type);
}

void Balloon::calc_() { botw::abi::tail_call<void>(0x02102254u, this); }
void Balloon::leave_() { botw::abi::tail_call<void>(0x02102d60u, this); }

bool Balloon::init_(sead::Heap* heap) {
    (void)heap;
    u32 res_1 = botw::abi::call<u32>(0x021019fcu, this);
    if (res_1 == 0) {
        return false;
    }
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x214);
    botw::abi::call<void>(0x021019f4u, this, fval_2);
    botw::abi::call<void>(0x0210340cu, this, 0.1f);
    u32 res_3 = botw::abi::call<u32>(0x0294ba8cu);
    if (res_3 != 0) {
        return true;
    }
    u32 res_4 = botw::abi::call<u32>(0x02101040u, this);
    if (res_4 != 0) {
        return true;
    }
    return false;
}

BOTW_EXPORT(0x02101274, &Balloon::init_);
BOTW_EXPORT(0x021013fc, &Balloon::calc_);
BOTW_EXPORT(0x02101400, &Balloon::leave_);
BOTW_EXPORT(0x02101404, &Balloon::loadParams_);

BOTW_EXPORT(0x021015fc, &Balloon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
