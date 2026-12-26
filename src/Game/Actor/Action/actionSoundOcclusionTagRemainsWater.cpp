// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSoundOcclusionTagRemainsWater.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct SoundMgrOcclusionView {
    BOTW_PAD(0x00, 0x1c);
    gptr<void> mOcclusionMgr{};
};
BOTW_CHECK_OFFSET(SoundMgrOcclusionView, mOcclusionMgr, 0x1c);

void setRemainsWaterOcclusion(u32 flag) {
    auto* mgr = detail::readGlobalPtr<SoundMgrOcclusionView>(0x1047c390u);
    void* sub = detail::ptrOf(mgr->mOcclusionMgr);
    if (sub == nullptr)
        return;
    if (void* obj = botw::abi::call<void*>(0x0355ef40u, sub); obj != nullptr)
        botw::abi::call<void>(0x0356fc30u, obj, flag);
}

} // namespace

void SoundOcclusionTagRemainsWater::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    setRemainsWaterOcclusion(1u);
}

void SoundOcclusionTagRemainsWater::leave_() { setRemainsWaterOcclusion(0u); }

bool SoundOcclusionTagRemainsWater::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a8e0u, 0x1048a8e4u, 0x100a7b1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a7b0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a7afcu>>(type);
}

bool SoundOcclusionTagRemainsWater::init_(sead::Heap* heap) {
    constexpr u32 kSoundMgr = 0x1047c390u;
    constexpr s32 kOcclusionMgr = 0x1c;
    constexpr u32 kFindFreeBox = 0x0355ef40u;
    constexpr u32 kSetBox = 0x03570514u;
    constexpr u32 kSetGroup = 0x035705a4u;
    constexpr u32 kSetEnabled = 0x0356fc30u;
    constexpr u8 kRemainsWaterGroup = 0x10;
    (void)heap;
    const auto* actor = actor::actorView(mActor);
    const sead::Vector3f pos = actor->getPosition();
    auto* mgr = detail::readPtr(detail::readGlobalPtr(kSoundMgr), kOcclusionMgr);
    if (mgr == nullptr)
        return true;
    auto* box = botw::abi::call<void*>(kFindFreeBox, mgr);
    if (box == nullptr)
        return true;
    const auto& scale = actor->mScale;
    botw::GuestLocal<sead::Vector3f> center(sead::Vector3f{pos.x, pos.y + scale.y, pos.z});
    botw::GuestLocal<sead::Vector3f> size(
        sead::Vector3f{scale.x * 2.0f, scale.y * 2.0f, scale.z * 2.0f});
    botw::abi::call<void>(kSetBox, box, center.ptr(), size.ptr());
    botw::GuestLocal<u8> group(kRemainsWaterGroup);
    botw::abi::call<void>(kSetGroup, box, group.ptr());
    botw::abi::call<void>(kSetEnabled, box, 1);
    return true;
}

BOTW_EXPORT(0x023ed054, &constructAction<SoundOcclusionTagRemainsWater, 0x100a7b40u>);
BOTW_EXPORT(0x023ed0b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023ed210, &SoundOcclusionTagRemainsWater::enter_);
BOTW_EXPORT(0x023ed42c, &SoundOcclusionTagRemainsWater::leave_);
BOTW_EXPORT(0x023ed594, &SoundOcclusionTagRemainsWater::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023ed10c, &SoundOcclusionTagRemainsWater::init_);

} // namespace uking::action
