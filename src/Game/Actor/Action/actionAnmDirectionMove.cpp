// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDirectionMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AnmDirectionMove::loadParams_() {
    getStaticParam(&mDirection_s, "Direction");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mUsereachableCheck_s, "UsereachableCheck");
    getStaticParam(&mASName_s, "ASName");
}

bool AnmDirectionMove::init_(sead::Heap* heap) { return true; }

void AnmDirectionMove::leave_() {}

bool AnmDirectionMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048753cu, 0x10487538u, 0x10019240u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10019230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10019220u>>(type);
}

void AnmDirectionMove::enter_(ksys::act::ai::InlineParamPack* params) {
    void* ptr_1 = detail::readPtr(this, 0x24);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        u8 val_4 = detail::readField<u8>(detail::ptrOf(mIsChangeable_s), 0x0);
        if (val_4 == 0) {
            detail::writeField<f32>(this, 0x3c, 1.0f);
            u32 val_5 = detail::readField<u32>(detail::ptrOf(mDirection_s), 0x0);
            if (val_5 != 1u) {
                detail::writeField<f32>(this, 0x38, 1.0f);
                detail::writeField<f32>(this, 0x34, 0.0f);
                detail::writeField<f32>(this, 0x30, 0.0f);
                return;
            } else {
                detail::writeField<f32>(this, 0x38, 0.0f);
                detail::writeField<f32>(this, 0x30, 1.0f);
                detail::writeField<f32>(this, 0x34, 0.0f);
                return;
            }
        } else {
            mFlags.set(Flag_Changeable);
            detail::writeField<f32>(this, 0x3c, 1.0f);
            u32 val_7 = detail::readField<u32>(detail::ptrOf(mDirection_s), 0x0);
            if (val_7 != 1u) {
                detail::writeField<f32>(this, 0x38, 1.0f);
                detail::writeField<f32>(this, 0x34, 0.0f);
                detail::writeField<f32>(this, 0x30, 0.0f);
                return;
            } else {
                detail::writeField<f32>(this, 0x38, 0.0f);
                detail::writeField<f32>(this, 0x30, 1.0f);
                detail::writeField<f32>(this, 0x34, 0.0f);
                return;
            }
        }
    } else {
        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
        u32 val_8 = detail::readField<u32>(this, 0x24);
        botw::abi::call<void>(0x037946f0u, this, val_8, 0u, 0u, 0u, -1.0f);
        u8 val_9 = detail::readField<u8>(detail::ptrOf(mIsChangeable_s), 0x0);
        if (val_9 == 0) {
            detail::writeField<f32>(this, 0x3c, 1.0f);
            u32 val_10 = detail::readField<u32>(detail::ptrOf(mDirection_s), 0x0);
            if (val_10 != 1u) {
                detail::writeField<f32>(this, 0x38, 1.0f);
                detail::writeField<f32>(this, 0x34, 0.0f);
                detail::writeField<f32>(this, 0x30, 0.0f);
                return;
            } else {
                detail::writeField<f32>(this, 0x38, 0.0f);
                detail::writeField<f32>(this, 0x30, 1.0f);
                detail::writeField<f32>(this, 0x34, 0.0f);
                return;
            }
        } else {
            mFlags.set(Flag_Changeable);
            detail::writeField<f32>(this, 0x3c, 1.0f);
            u32 val_12 = detail::readField<u32>(detail::ptrOf(mDirection_s), 0x0);
            if (val_12 != 1u) {
                detail::writeField<f32>(this, 0x38, 1.0f);
                detail::writeField<f32>(this, 0x34, 0.0f);
                detail::writeField<f32>(this, 0x30, 0.0f);
                return;
            } else {
                detail::writeField<f32>(this, 0x38, 0.0f);
                detail::writeField<f32>(this, 0x30, 1.0f);
                detail::writeField<f32>(this, 0x34, 0.0f);
                return;
            }
        }
    }
}

BOTW_EXPORT(0x020ce940, &AnmDirectionMove::enter_);
BOTW_EXPORT(0x020ceed0, &AnmDirectionMove::loadParams_);

BOTW_EXPORT(0x020ce8e4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020ce938, &AnmDirectionMove::init_);
BOTW_EXPORT(0x020ceecc, &AnmDirectionMove::leave_);
BOTW_EXPORT(0x020cf0b8, &AnmDirectionMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
