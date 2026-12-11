// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonAscendingCreateManage.h"

#include "Game/Actor/Action/actionCommon.h"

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

bool ForkGanonAscendingCreateManage::updateForPreDelete() {
    botw::abi::call<void>(0x02b85c0cu, detail::fieldPtr(this, 0x1c));
    return true;
}

bool ForkGanonAscendingCreateManage::init_(sead::Heap* heap) {
    detail::vcallAt<void>(&mCreateGrudgeName_s, 0x4, 0x1c, heap);
    u32 val_1 = detail::readField<u32>(this, 0x14);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mMaxNum_s), 0x0);
    botw::abi::call<void>(0x02b85948u, detail::fieldPtr(this, 0x1c), heap, val_1, val_2);
    return true;
}

void ForkGanonAscendingCreateManage::calc_() {
    botw::abi::tail_call<void>(0x02b864d8u, detail::fieldPtr(this, 0x1c));
}

BOTW_EXPORT(0x02207330, &ForkGanonAscendingCreateManage::init_);
BOTW_EXPORT(0x02207398, &ForkGanonAscendingCreateManage::calc_);
BOTW_EXPORT(0x022075e4, &ForkGanonAscendingCreateManage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02207394, &ForkGanonAscendingCreateManage::enter_);
BOTW_EXPORT(0x0220740c, &ForkGanonAscendingCreateManage::loadParams_);

BOTW_EXPORT(0x022076a0, &ForkGanonAscendingCreateManage::updateForPreDelete);
BOTW_EXPORT(0x022076c8, &ForkGanonAscendingCreateManage::hasUpdateForPreDeleteCb);

} // namespace uking::action
