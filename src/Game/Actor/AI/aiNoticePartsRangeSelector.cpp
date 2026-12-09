#include "Game/Actor/AI/aiNoticePartsRangeSelector.h"

namespace uking::ai {

bool NoticePartsRangeSelector::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02787c90u, this, heap);
}

void NoticePartsRangeSelector::leave_() { botw::abi::call<void>(0x02787fa0u, this); }

bool NoticePartsRangeSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cde8u, 0x1048cdecu, 0x1012cbc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cba8u, 0x1048cbacu, 0x1012cbb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012cba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012cb98u>>(type);
}

bool NoticePartsRangeSelector::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool NoticePartsRangeSelector::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02788ad0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02787c3cu>);
BOTW_EXPORT(0x02788b24, &NoticePartsRangeSelector::init_);
BOTW_EXPORT(0x02788b30, &NoticePartsRangeSelector::leave_);
BOTW_EXPORT(0x0278903c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02789078, &aiPostLeave);
BOTW_EXPORT(0x0278915c, &NoticePartsRangeSelector::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02789084, &NoticePartsRangeSelector::isFinished);
BOTW_EXPORT(0x027890e8, &NoticePartsRangeSelector::isFailed);

} // namespace uking::ai
