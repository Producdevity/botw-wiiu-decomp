// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDeletePorchItemIncludeEquip.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void DeletePorchItemIncludeEquip::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFinishedFlag = 0;
    s32 num = static_cast<s32>(*detail::ptrOf(mDeleteNum_d));
    if (num == 0) {
        mFinishedFlag = 1;
        return;
    }
    auto* pm = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x10469978u)));
    if (!pm) {
        return;
    }
    if (num > 0) {
        num = -num;
    }
    if (botw::abi::call<u32>(0x02eb7b64u, pm, &mPorchItemName_d, num, 1u) != 0) {
        mFinishedFlag = 1;
        mRemovedFlag = 1;
        botw::abi::call<void>(0x02eb8180u, pm, &mPorchItemName_d, num, &mRemovedFlag, 0u);
    }
}

void DeletePorchItemIncludeEquip::loadParams_() {
    getDynamicParam(&mDeleteNum_d, "DeleteNum");
    getDynamicParam(&mPorchItemName_d, "PorchItemName");
}

bool DeletePorchItemIncludeEquip::init_(sead::Heap* heap) { return true; }

void DeletePorchItemIncludeEquip::leave_() {}

bool DeletePorchItemIncludeEquip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487de0u, 0x10487de4u, 0x1002f44cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002f43cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002f42cu>>(type);
}

BOTW_EXPORT(0x0215274c, &DeletePorchItemIncludeEquip::loadParams_);

BOTW_EXPORT(0x02152564, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021525b8, &DeletePorchItemIncludeEquip::init_);
BOTW_EXPORT(0x021525c0, &DeletePorchItemIncludeEquip::enter_);
BOTW_EXPORT(0x02152748, &DeletePorchItemIncludeEquip::leave_);
BOTW_EXPORT(0x02153024, &DeletePorchItemIncludeEquip::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
