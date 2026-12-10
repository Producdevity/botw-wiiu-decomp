// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCloseArmorProcessing.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CloseArmorProcessing::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487cc0u, 0x10487cc4u, 0x1002c764u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002c754u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002c744u>>(type);
}

void CloseArmorProcessing::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x03075eb8u, this, params);
}

void CloseArmorProcessing::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x03075e90u, this);
    if (res_1 != 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02145c3c, &CloseArmorProcessing::calc_);
BOTW_EXPORT(0x02145c38, &CloseArmorProcessing::enter_);
BOTW_EXPORT(0x02145b78, &constructAction<CloseArmorProcessing, 0x1002c788u>);
BOTW_EXPORT(0x02145bdc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02145f34, &CloseArmorProcessing::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
