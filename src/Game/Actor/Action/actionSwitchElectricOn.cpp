// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwitchElectricOn.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SwitchElectricOn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab0cu, 0x1048ab10u, 0x100ae264u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ae254u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ae244u>>(type);
}

bool SwitchElectricOn::init_(sead::Heap* heap) { return true; }

void SwitchElectricOn::calc_() {
    void* actor = detail::ptrOf(mActor);
    const f32 min_val = detail::readGlobal<f32>(0x100ae284u);
    f32 rate = min_val;
    if (void* elec_ctrl = detail::vcallAt<void*>(actor, 0xe8, 0x30c); elec_ctrl != nullptr) {
        const f32 dt = detail::getWorldDelta();
        const f32 elec_req = static_cast<f32>(*detail::ptrOf(mElecReq_s));
        const f32 vol_req = static_cast<f32>(*detail::ptrOf(mVolReq_s));
        const f32 cur_elec = botw::abi::call<f32>(0x03199260u, elec_ctrl, elec_req, vol_req, dt);
        if (cur_elec <= static_cast<f32>(*detail::ptrOf(mMinEnergyRate_s))) {
            mFlags.set(Flag_Changeable);
        }
        const f32 target_vol = static_cast<f32>(*detail::ptrOf(mTargetVol_s));
        const f32 denom = target_vol / detail::readField<f32>(elec_ctrl, 0x44);
        rate = detail::readField<f32>(elec_ctrl, 0x17c) / denom;
    }
    if (detail::readBool(*detail::ptrOf(mUseSklAnm_s))) {
        void* sub394 = detail::readPtr(actor, 0x394);
        botw::GuestLocal<sead::SafeString> key_get(
            botw::global_at<sead::SafeString, 0x100ae23cu>());
        const f32 anm_frame = botw::abi::call<f32>(0x03712cfcu, sub394, 1u, 0u, key_get.ptr());
        f32 target_frame = anm_frame * rate;
        if (target_frame < min_val) {
            target_frame = min_val;
        } else if (target_frame > anm_frame) {
            target_frame = anm_frame;
        }
        botw::GuestLocal<sead::SafeString> key_set(
            botw::global_at<sead::SafeString, 0x100ae234u>());
        botw::abi::call<void>(0x0370e720u, sub394, 1u, 0u, key_set.ptr(), target_frame);
    }
}

void SwitchElectricOn::leave_() {}

void SwitchElectricOn::loadParams_() {
    getStaticParam(&mElecReq_s, "ElecReq");
    getStaticParam(&mVolReq_s, "VolReq");
    getStaticParam(&mTargetVol_s, "TargetVol");
    getStaticParam(&mMinEnergyRate_s, "MinEnergyRate");
    getStaticParam(&mUseSklAnm_s, "UseSklAnm");
}

BOTW_EXPORT(0x024152f8, &SwitchElectricOn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024153b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02414ec8, &SwitchElectricOn::init_);
BOTW_EXPORT(0x02414f70, &SwitchElectricOn::calc_);
BOTW_EXPORT(0x02415140, &SwitchElectricOn::leave_);
BOTW_EXPORT(0x02415144, &SwitchElectricOn::loadParams_);

BOTW_EXPORT(0x02414e34, &constructAction<SwitchElectricOn, 0x100ae2c8u>);

} // namespace uking::action
