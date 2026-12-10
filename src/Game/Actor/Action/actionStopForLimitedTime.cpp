// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStopForLimitedTime.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool StopForLimitedTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a9a0u, 0x1048a9a4u, 0x100aa348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aa338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aa328u>>(type);
}

bool StopForLimitedTime::init_(sead::Heap* heap) { return true; }

void StopForLimitedTime::leave_() {}

void StopForLimitedTime::loadParams_() {
    getStaticParam(&mKeepActRotation_s, "KeepActRotation");
    getStaticParam(&mEnableStaticCompoundRotate_s, "EnableStaticCompoundRotate");
    getStaticParam(&mIsSetEndByTime_s, "IsSetEndByTime");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
    getDynamicParam(&mDynStopPos_d, "DynStopPos");
}

void StopForLimitedTime::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::writeField<f32>(this, 0x2c, 0.0f);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        void* ptr_2 = detail::readPtr(this, 0x1c);
        const u8 gval_3 = detail::readGlobal<u8>(0x10263a00u);
        u8 val_4 = detail::readField<u8>(ptr_2, 0x0);
        if (static_cast<u32>(val_4) == static_cast<u32>(gval_3)) {
            return;
        }
        detail::vcallAt<void>(&mASKeyName_s, 0x4, 0x1c, params);
        u32 val_5 = detail::readField<u32>(this, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, val_5, 0u, 0u, 0u, -1.0f);
        return;
    } else {
        botw::abi::call<void>(0x03489a80u, val_1, detail::fieldPtr(detail::ptrOf(mActor), 0x1f8),
                              1.1920929e-07f);
        void* ptr_6 = detail::readPtr(this, 0x1c);
        const u8 gval_7 = detail::readGlobal<u8>(0x10263a00u);
        u8 val_8 = detail::readField<u8>(ptr_6, 0x0);
        if (static_cast<u32>(val_8) == static_cast<u32>(gval_7)) {
            return;
        }
        detail::vcallAt<void>(&mASKeyName_s, 0x4, 0x1c);
        u32 val_9 = detail::readField<u32>(this, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, val_9, 0u, 0u, 0u, -1.0f);
        return;
    }
}

BOTW_EXPORT(0x02400108, &StopForLimitedTime::enter_);
BOTW_EXPORT(0x02400b70, &StopForLimitedTime::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02400c2c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02400100, &StopForLimitedTime::init_);
BOTW_EXPORT(0x024003fc, &StopForLimitedTime::leave_);
BOTW_EXPORT(0x02400400, &StopForLimitedTime::loadParams_);

} // namespace uking::action
