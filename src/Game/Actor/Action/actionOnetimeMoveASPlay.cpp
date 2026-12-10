// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnetimeMoveASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool OnetimeMoveASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f84u, 0x10489f88u, 0x1008a7e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x1008a7d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1008a7c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1008a7b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008a7a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008a790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008a780u>>(type);
}

void OnetimeMoveASPlay::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }

void OnetimeMoveASPlay::loadParams_() {
    botw::abi::call<void>(0x02344994u, this); // base::loadParams_
    getStaticParam(&mIsChangable_s, "IsChangable");
}

void OnetimeMoveASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02344914u, this, params);
    detail::writeField<f32>(this, 0x28, 0.0f);
    detail::writeField<f32>(this, 0x2c, 0.0f);
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x200);
    detail::writeField<f32>(this, 0x34, fval_1);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x210);
    detail::writeField<f32>(this, 0x38, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x220);
    detail::writeField<f32>(this, 0x3c, fval_3);
    u8 val_4 = detail::readField<u8>(detail::ptrOf(mIsChangable_s), 0x0);
    if (val_4 == 0) {
        return;
    }
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02344300, &OnetimeMoveASPlay::enter_);
BOTW_EXPORT(0x023446b0, &OnetimeMoveASPlay::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02344518, &OnetimeMoveASPlay::leave_);
BOTW_EXPORT(0x0234451c, &OnetimeMoveASPlay::loadParams_);

} // namespace uking::action
