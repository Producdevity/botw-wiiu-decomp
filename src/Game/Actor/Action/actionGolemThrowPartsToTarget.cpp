// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGolemThrowPartsToTarget.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool GolemThrowPartsToTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104891d8u, 0x104891d4u, 0x10066078u>,
        sead::RuntimeTypeInfo::TypeNode<0x104891ccu, 0x104891d0u, 0x10066068u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x10066058u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10066048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10066038u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10066028u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10066018u>>(type);
}

bool GolemThrowPartsToTarget::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02264100u, this, heap);
}
void GolemThrowPartsToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02264108u, this, params);
}
void GolemThrowPartsToTarget::calc_() { botw::abi::tail_call<void>(0x02264700u, this); }
void GolemThrowPartsToTarget::leave_() { botw::abi::tail_call<void>(0x022647a4u, this); }

void GolemThrowPartsToTarget::loadParams_() {
    botw::abi::call<void>(0x022647e4u, this);
    getStaticParam(&mShootPitchMin_s, "ShootPitchMin");
    getStaticParam(&mShootPitchMax_s, "ShootPitchMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool GolemThrowPartsToTarget::isFinished() const {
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

BOTW_EXPORT(0x02265880, &GolemThrowPartsToTarget::isFinished);
BOTW_EXPORT(0x02265098, &GolemThrowPartsToTarget::loadParams_);
BOTW_EXPORT(0x02265088, &GolemThrowPartsToTarget::init_);
BOTW_EXPORT(0x0226508c, &GolemThrowPartsToTarget::enter_);
BOTW_EXPORT(0x02265090, &GolemThrowPartsToTarget::calc_);
BOTW_EXPORT(0x02265094, &GolemThrowPartsToTarget::leave_);
BOTW_EXPORT(0x02265034, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02264050u>);
BOTW_EXPORT(0x022658d0, &GolemThrowPartsToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
