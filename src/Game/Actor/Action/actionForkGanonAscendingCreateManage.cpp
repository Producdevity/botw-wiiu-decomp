// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonAscendingCreateManage.h"

namespace uking::action {

bool ForkGanonAscendingCreateManage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488af0u, 0x10488af4u, 0x10052f6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10052f3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10052f2cu>>(type);
}

void ForkGanonAscendingCreateManage::enter_(ksys::act::ai::InlineParamPack* params) {}

void ForkGanonAscendingCreateManage::loadParams_() {
    getStaticParam(&mMaxNum_s, "MaxNum");
    getStaticParam(&mCreateGrudgeName_s, "CreateGrudgeName");
}

bool ForkGanonAscendingCreateManage::hasUpdateForPreDeleteCb() { return true; }

BOTW_EXPORT(0x022075e4, &ForkGanonAscendingCreateManage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02207394, &ForkGanonAscendingCreateManage::enter_);
BOTW_EXPORT(0x0220740c, &ForkGanonAscendingCreateManage::loadParams_);

BOTW_EXPORT(0x022076c8, &ForkGanonAscendingCreateManage::hasUpdateForPreDeleteCb);

} // namespace uking::action
