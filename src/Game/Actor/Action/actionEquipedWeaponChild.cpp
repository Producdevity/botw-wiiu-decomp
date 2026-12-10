// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedWeaponChild.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ActorScaleView {
    BOTW_PAD(0x00, 0x274);
    sead::Vector3f mScale;
};
BOTW_CHECK_OFFSET(ActorScaleView, mScale, 0x274);

inline void copyVec3(sead::Vector3f& dst, const sead::Vector3f& src) {
    dst.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(src.x)));
    dst.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(src.y)));
    dst.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(src.z)));
}

} // namespace

void EquipedWeaponChild::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x03261774u, this, params);
    auto* actor = reinterpret_cast<ActorScaleView*>(detail::ptrOf(mActor));
    copyVec3(mSavedScale, actor->mScale);
    botw::GuestLocal<sead::Vector3f> new_scale{};
    botw::abi::call<void>(0x03268b04u, this, new_scale.ptr());
    actor = reinterpret_cast<ActorScaleView*>(detail::ptrOf(mActor));
    copyVec3(actor->mScale, *new_scale);
}

void EquipedWeaponChild::leave_() {
    botw::abi::call<void>(0x0326182cu, this);
    auto* actor = reinterpret_cast<ActorScaleView*>(detail::ptrOf(mActor));
    copyVec3(actor->mScale, mSavedScale);
}

void EquipedWeaponChild::loadParams_() {
    botw::abi::call<void>(0x032613e4u, this); // base::loadParams_
    getStaticParam(&mIsChangeScale_s, "IsChangeScale");
}

bool EquipedWeaponChild::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd40u, 0x1049291cu, 0x1029ab94u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x1029ab84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029ab64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029ab54u>>(type);
}

BOTW_EXPORT(0x03268c80, &EquipedWeaponChild::enter_);
BOTW_EXPORT(0x03268cf0, &EquipedWeaponChild::leave_);
BOTW_EXPORT(0x03268d38, &EquipedWeaponChild::loadParams_);

BOTW_EXPORT(0x03268ed4, &EquipedWeaponChild::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
