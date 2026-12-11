// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSoundOcclusionTagRemainsWater.h"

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

BOTW_EXPORT(0x023ed054, &constructAction<SoundOcclusionTagRemainsWater, 0x100a7b40u>);
BOTW_EXPORT(0x023ed0b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023ed210, &SoundOcclusionTagRemainsWater::enter_);
BOTW_EXPORT(0x023ed42c, &SoundOcclusionTagRemainsWater::leave_);
BOTW_EXPORT(0x023ed594, &SoundOcclusionTagRemainsWater::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
