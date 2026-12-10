// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveToTargetDir.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool MoveToTargetDir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104870b4u, 0x104870b0u, 0x10010158u>,
        sead::RuntimeTypeInfo::TypeNode<0x104870a8u, 0x104870a4u, 0x10010148u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10010138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10010128u>>(type);
}

bool MoveToTargetDir::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022ffa60u, this, heap);
}

void MoveToTargetDir::loadParams_() {
    botw::abi::call<void>(0x022ffbacu, this);
    getDynamicParam(&mFrontDir_d, "FrontDir");
    getDynamicParam(&mDynTargetPos_d, "DynTargetPos");
    getDynamicParam(&mDynStartPos_d, "DynStartPos");
    getMapUnitParam(&mRailMoveSpeed_m, "RailMoveSpeed");
}

void MoveToTargetDir::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022ffa68u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        f32 fval_2 = detail::readField<f32>(detail::ptrOf(mDynTargetPos_d), 0x0);
        detail::writeField<f32>(this, 0x34, fval_2);
        f32 fval_3 = detail::readField<f32>(detail::ptrOf(mDynTargetPos_d), 0x4);
        detail::writeField<f32>(this, 0x38, fval_3);
        f32 fval_4 = detail::readField<f32>(detail::ptrOf(mDynTargetPos_d), 0x8);
        detail::writeField<f32>(this, 0x3c, fval_4);
        return;
    }
    botw::abi::call<void>(0x03489294u, val_1, 2u);
    f32 fval_5 = detail::readField<f32>(detail::ptrOf(mDynTargetPos_d), 0x0);
    detail::writeField<f32>(this, 0x34, fval_5);
    f32 fval_6 = detail::readField<f32>(detail::ptrOf(mDynTargetPos_d), 0x4);
    detail::writeField<f32>(this, 0x38, fval_6);
    f32 fval_7 = detail::readField<f32>(detail::ptrOf(mDynTargetPos_d), 0x8);
    detail::writeField<f32>(this, 0x3c, fval_7);
}

void MoveToTargetDir::leave_() {
    botw::abi::call<void>(0x022ffba8u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x03489294u, val_1, 0u);
}

BOTW_EXPORT(0x02086f90, &MoveToTargetDir::enter_);
BOTW_EXPORT(0x020871d4, &MoveToTargetDir::leave_);
BOTW_EXPORT(0x02086f8c, &MoveToTargetDir::init_);
BOTW_EXPORT(0x02087218, &MoveToTargetDir::loadParams_);
BOTW_EXPORT(0x02086f38, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022ffa0cu>);
BOTW_EXPORT(0x020878a0, &MoveToTargetDir::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
