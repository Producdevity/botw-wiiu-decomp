// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <array>

#include "Game/Actor/AI/aiDungeonRotateTag4WaterApp.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void DungeonRotateTag4WaterApp::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<std::array<be<f32>, 10>> levels;
    (*levels)[0] = static_cast<f32>(*rawPtr(mLv0_s));
    (*levels)[1] = static_cast<f32>(*rawPtr(mLv1_s));
    (*levels)[2] = static_cast<f32>(*rawPtr(mLv2_s));
    (*levels)[3] = static_cast<f32>(*rawPtr(mLv3_s));
    (*levels)[4] = static_cast<f32>(*rawPtr(mLv4_s));
    (*levels)[5] = static_cast<f32>(*rawPtr(mLv5_s));
    (*levels)[6] = static_cast<f32>(*rawPtr(mLv6_s));
    (*levels)[7] = static_cast<f32>(*rawPtr(mLv7_s));
    (*levels)[8] = static_cast<f32>(*rawPtr(mLv8_s));
    (*levels)[9] = static_cast<f32>(*rawPtr(mLv9_s));
    *rawPtr(mTargetRadMax_a) = static_cast<f32>(*rawPtr(mLv9_s));
    *rawPtr(mTargetRadMin_a) = static_cast<f32>(*rawPtr(mLv0_s));
    botw::abi::call<void>(0x0307b6e4u, levels.ptr());
    botw::abi::call<void>(0x0258898cu, this);
    botw::abi::call<void>(0x02588af8u, this);
}

void DungeonRotateTag4WaterApp::loadParams_() {
    getStaticParam(&mLv0_s, "Lv0");
    getStaticParam(&mLv1_s, "Lv1");
    getStaticParam(&mLv2_s, "Lv2");
    getStaticParam(&mLv3_s, "Lv3");
    getStaticParam(&mLv4_s, "Lv4");
    getStaticParam(&mLv5_s, "Lv5");
    getStaticParam(&mLv6_s, "Lv6");
    getStaticParam(&mLv7_s, "Lv7");
    getStaticParam(&mLv8_s, "Lv8");
    getStaticParam(&mLv9_s, "Lv9");
    getAITreeVariable(&mTargetRad_a, "TargetRad");
    getAITreeVariable(&mTargetRadMax_a, "TargetRadMax");
    getAITreeVariable(&mTargetRadMin_a, "TargetRadMin");
}

void DungeonRotateTag4WaterApp::leave_() {}

bool DungeonRotateTag4WaterApp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb88u, 0x1048bb8cu, 0x100e5f7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e5f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e5f5cu>>(type);
}

BOTW_EXPORT(0x02588b08, &DungeonRotateTag4WaterApp::enter_);
BOTW_EXPORT(0x02588d20, &DungeonRotateTag4WaterApp::loadParams_);

BOTW_EXPORT(0x02588910, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02588d1c, &DungeonRotateTag4WaterApp::leave_);
BOTW_EXPORT(0x0258919c, &DungeonRotateTag4WaterApp::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
