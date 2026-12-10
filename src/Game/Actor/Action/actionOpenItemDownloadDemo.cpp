// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenItemDownloadDemo.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void OpenItemDownloadDemo::loadParams_() {
    getDynamicParam(&mItemType_d, "ItemType");
    getDynamicParam(&mIsEquip_d, "IsEquip");
    getDynamicParam(&mIsPowerUp_d, "IsPowerUp");
    getDynamicParam(&mIsPlayerClose_d, "IsPlayerClose");
}

bool OpenItemDownloadDemo::init_(sead::Heap* heap) { return true; }

void OpenItemDownloadDemo::leave_() {}

bool OpenItemDownloadDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a004u, 0x1048a008u, 0x1008c398u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008c388u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008c378u>>(type);
}

void OpenItemDownloadDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x20, static_cast<u8>(0u));
}

BOTW_EXPORT(0x0234d85c, &OpenItemDownloadDemo::enter_);
BOTW_EXPORT(0x0234d9c0, &OpenItemDownloadDemo::loadParams_);

BOTW_EXPORT(0x0234d800, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234d854, &OpenItemDownloadDemo::init_);
BOTW_EXPORT(0x0234d9bc, &OpenItemDownloadDemo::leave_);
BOTW_EXPORT(0x0234e4dc, &OpenItemDownloadDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
