// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRestartStageFromGameOver.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct SaveMgrRestartView {
    BOTW_PAD(0x00, 0x1970);
    be<u16> mFlags{};
};
BOTW_CHECK_OFFSET(SaveMgrRestartView, mFlags, 0x1970);

struct StageMgrRestartView {
    BOTW_PAD(0x00, 0x730);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(StageMgrRestartView, mFlags, 0x730);

} // namespace

bool RestartStageFromGameOver::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a330u, 0x1048a334u, 0x10095cc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10095cb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10095ca4u>>(type);
}

void RestartStageFromGameOver::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (auto* save_mgr = detail::readGlobalPtr<SaveMgrRestartView>(0x10467c80u)) {
        save_mgr->mFlags = static_cast<u16>(static_cast<u16>(save_mgr->mFlags) | 0x40u);
    }
    if (auto* stage_mgr = detail::readGlobalPtr<StageMgrRestartView>(0x1046d5b0u)) {
        stage_mgr->mFlags = static_cast<u32>(stage_mgr->mFlags) | 0x80000u;
    }
    botw::abi::call<void>(0x02c2dae4u);
    if (detail::readGlobal<u8>(0x10463e6bu) != 0) {
        if (auto* sub = detail::readGlobalPtr<void>(0x10463f38u)) {
            botw::abi::call<void>(0x02d49b20u, sub);
            botw::abi::call<void>(0x02c2b96cu);
        }
    }
}

BOTW_EXPORT(0x02388b24, &constructAction<RestartStageFromGameOver, 0x10095ce8u>);
BOTW_EXPORT(0x02388b88, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02388be4, &RestartStageFromGameOver::enter_);
BOTW_EXPORT(0x02388fac, &RestartStageFromGameOver::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
