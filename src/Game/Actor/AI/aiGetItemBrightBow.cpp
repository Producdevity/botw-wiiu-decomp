// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGetItemBrightBow.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GetItemBrightBow::loadParams_() {
    botw::abi::call<void>(0x02651530u, this); // base::loadParams_
    getStaticParam(&mGetRadius_s, "GetRadius");
}

bool GetItemBrightBow::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02651338u, this, heap);
}

void GetItemBrightBow::leave_() { botw::abi::call<void>(0x0265152cu, this); }

bool GetItemBrightBow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c1d4u, 0x1048c1d8u, 0x10100320u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c1ccu, 0x1048c1d0u, 0x10100310u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10100300u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101002f0u>>(type);
}

BOTW_EXPORT(0x02650d9c, &GetItemBrightBow::loadParams_);

BOTW_EXPORT(0x02650d38, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02650d8c, &GetItemBrightBow::init_);
BOTW_EXPORT(0x02650d98, &GetItemBrightBow::leave_);
BOTW_EXPORT(0x02651188, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026511d0, &GetItemBrightBow::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02650ccc, (&constructAiZero<GetItemBrightBow, 0x026512ccu, 0x10100350u, 0x4u>));

} // namespace uking::ai
