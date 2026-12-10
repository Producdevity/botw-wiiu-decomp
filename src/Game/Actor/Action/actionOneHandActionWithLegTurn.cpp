// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOneHandActionWithLegTurn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void OneHandActionWithLegTurn::loadParams_() {
    botw::abi::call<void>(0x020f422cu, this); // base::loadParams_
    getStaticParam(&mTraceLRAngleMax_s, "TraceLRAngleMax");
    getStaticParam(&mTraceLRAngleMin_s, "TraceLRAngleMin");
    getStaticParam(&mTraceDistFar_s, "TraceDistFar");
    getStaticParam(&mTraceDistNear_s, "TraceDistNear");
    getStaticParam(&mShoulderBoneName_s, "ShoulderBoneName");
    getStaticParam(&mRotOffsetMin_s, "RotOffsetMin");
    getStaticParam(&mRotOffsetMax_s, "RotOffsetMax");
    getStaticParam(&mBaseTargetPos_s, "BaseTargetPos");
}

bool OneHandActionWithLegTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489140u, 0x10489144u, 0x10089dd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048778cu, 0x10487790u, 0x10089dc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487784u, 0x10487788u, 0x10089db0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10089da0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10089d90u>>(type);
}

bool OneHandActionWithLegTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020f40ccu, this, heap);
}

void OneHandActionWithLegTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x020f40d0u, this);
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mRotOffsetMax_s), 0x0);
    detail::writeField<f32>(this, 0x110, fval_1);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mRotOffsetMax_s), 0x4);
    detail::writeField<f32>(this, 0x114, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mRotOffsetMax_s), 0x8);
    detail::writeField<f32>(this, 0x118, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::ptrOf(mRotOffsetMin_s), 0x0);
    detail::writeField<f32>(this, 0x104, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::ptrOf(mRotOffsetMin_s), 0x4);
    detail::writeField<f32>(this, 0x108, fval_5);
    f32 fval_6 = detail::readField<f32>(detail::ptrOf(mRotOffsetMin_s), 0x8);
    detail::writeField<f32>(this, 0x10c, fval_6);
    f32 fval_7 = detail::readField<f32>(detail::ptrOf(mBaseTargetPos_s), 0x0);
    detail::writeField<f32>(this, 0x11c, fval_7);
    f32 fval_8 = detail::readField<f32>(detail::ptrOf(mBaseTargetPos_s), 0x4);
    detail::writeField<f32>(this, 0x120, fval_8);
    f32 fval_9 = detail::readField<f32>(detail::ptrOf(mBaseTargetPos_s), 0x8);
    detail::writeField<f32>(this, 0x124, fval_9);
    f32 fval_10 = detail::readField<f32>(detail::ptrOf(mTraceDistFar_s), 0x0);
    detail::writeField<f32>(this, 0x1a8, fval_10);
    f32 fval_11 = detail::readField<f32>(detail::ptrOf(mTraceDistNear_s), 0x0);
    u32 val_12 = detail::readField<u32>(this, 0x24);
    detail::writeField<f32>(this, 0x1a4, fval_11);
    f32 fval_13 = detail::readField<f32>(detail::ptrOf(mTraceLRAngleMax_s), 0x0);
    detail::writeField<f32>(this, 0x1a0, fval_13);
    f32 fval_14 = detail::readField<f32>(detail::ptrOf(mTraceLRAngleMin_s), 0x0);
    detail::writeField<u8>(this, 0x1ac, static_cast<u8>(1u));
    detail::writeField<f32>(this, 0x19c, fval_14);
    botw::abi::call<void>(0x02b44dfcu, detail::fieldPtr(this, 0xf8), val_12, &mShoulderBoneName_s);
}

void OneHandActionWithLegTurn::leave_() {
    botw::abi::call<void>(0x02b44e60u, detail::fieldPtr(this, 0xf8));
    botw::abi::call<void>(0x020f4228u, this);
}

BOTW_EXPORT(0x02341e44, &OneHandActionWithLegTurn::enter_);
BOTW_EXPORT(0x0234206c, &OneHandActionWithLegTurn::leave_);
BOTW_EXPORT(0x02341e40, &OneHandActionWithLegTurn::init_);
BOTW_EXPORT(0x023420a4, &OneHandActionWithLegTurn::loadParams_);

BOTW_EXPORT(0x023422dc, &OneHandActionWithLegTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
