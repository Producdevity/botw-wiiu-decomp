// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShopFixedItemNum.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ShopFixedItemNum::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a5f4u, 0x1048a5f8u, 0x1009e050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009e040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009e030u>>(type);
}

bool ShopFixedItemNum::init_(sead::Heap* heap) { return true; }

void ShopFixedItemNum::leave_() {}

void ShopFixedItemNum::loadParams_() { getDynamicParam(&mIsSelectAll_d, "IsSelectAll"); }

BOTW_EXPORT(0x023b3634, &ShopFixedItemNum::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b2f08, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023b2f5c, &ShopFixedItemNum::init_);
BOTW_EXPORT(0x023b302c, &ShopFixedItemNum::leave_);
BOTW_EXPORT(0x023b3030, &ShopFixedItemNum::loadParams_);

BOTW_EXPORT(0x023b2e9c, &constructAction<ShopFixedItemNum, 0x1009e080u>);

} // namespace uking::action
