// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterEmitter.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void WaterEmitter::loadParams_() {
    getStaticParam(&mEffectType_s, "EffectType");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mInterval_s, "Interval");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getStaticParam(&mOffset_s, "Offset");
    getStaticParam(&mVelocityDir_s, "VelocityDir");
}

bool WaterEmitter::init_(sead::Heap* heap) { return true; }

void WaterEmitter::leave_() {}

bool WaterEmitter::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af38u, 0x1048af34u, 0x100bab1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bab0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100baafcu>>(type);
}

void WaterEmitter::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* ptr_1 = detail::readPtr(this, 0x20);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        detail::writeField<f32>(this, 0x30, 0.0f);
        detail::writeField<f32>(this, 0x38, 1.0f);
        detail::writeField<f32>(this, 0x34, 0.0f);
        mFlags.set(Flag_Changeable);
        return;
    }
    u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x330);
    if (val_5 == 0) {
        detail::writeField<f32>(this, 0x30, 0.0f);
        detail::writeField<f32>(this, 0x38, 1.0f);
        detail::writeField<f32>(this, 0x34, 0.0f);
        mFlags.set(Flag_Changeable);
        return;
    }
    botw::abi::call<void>(0x0398863cu, detail::fieldPtr(this, 0x40), val_5, &mBindNodeName_s);
    detail::writeField<f32>(this, 0x30, 0.0f);
    detail::writeField<f32>(this, 0x38, 1.0f);
    detail::writeField<f32>(this, 0x34, 0.0f);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x0245bcd4, &WaterEmitter::enter_);
BOTW_EXPORT(0x0245c0ec, &WaterEmitter::loadParams_);

BOTW_EXPORT(0x0245bccc, &WaterEmitter::init_);
BOTW_EXPORT(0x0245c0e8, &WaterEmitter::leave_);
BOTW_EXPORT(0x0245c2e0, &WaterEmitter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
