// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossMakeClone.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool PriestBossMakeClone::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d44cu, 0x1048d448u, 0x101407c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10140748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10140738u>>(type);
}

bool PriestBossMakeClone::init_(sead::Heap* heap) { return true; }

void PriestBossMakeClone::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const s32 count = fieldAt<be<s32>>(this, 0x58u);
    for (s32 i = 0; i < count; ++i) {
        auto* clones = rawPtr(fieldAt<gptr<gptr<void>>>(this, 0x60u));
        void* elem = rawPtr(clones[i]);
        virtualCall<void>(elem, 0x0cu, 0u, 2u);
        fieldAt<gptr<void>>(elem, 0x0u) = fieldAt<gptr<void>>(this, 0x64u);
        fieldAt<gptr<void>>(this, 0x64u) = elem;
    }
    fieldAt<be<s32>>(this, 0x58u) = 0;
    fieldAt<sead::Vector3f>(this, 0x30u) = botw::global_at<sead::Vector3f, 0x1050ba8cu>();
    const auto& zero_vec = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<sead::Vector3f>(this, 0x3cu) = zero_vec;
    fieldAt<sead::Vector3f>(this, 0x48u) = zero_vec;
    fieldAt<u8>(this, 0xf0u) = 0u;
    fieldAt<be<u32>>(this, 0x2cu) = 0u;
    fieldAt<be<u32>>(this, 0x54u) = static_cast<u32>(botw::global_at<be<u32>, 0x10140848u>());
    botw::GuestLocal<be<u32>> mode(1u);
    botw::abi::call<void>(0x0282e150u, this, mode.ptr());
}

void PriestBossMakeClone::leave_() {}

void PriestBossMakeClone::loadParams_() {
    getStaticParam(&mRespawnFrame_s, "RespawnFrame");
    getStaticParam(&mBackStepDistance_s, "BackStepDistance");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

BOTW_EXPORT(0x0282fd18, &PriestBossMakeClone::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0282defc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0282df50, &PriestBossMakeClone::init_);
BOTW_EXPORT(0x0282efec, &PriestBossMakeClone::enter_);
BOTW_EXPORT(0x0282f4ec, &PriestBossMakeClone::leave_);
BOTW_EXPORT(0x0282f4f0, &PriestBossMakeClone::loadParams_);

} // namespace uking::ai
