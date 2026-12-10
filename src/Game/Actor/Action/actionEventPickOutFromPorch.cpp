// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPickOutFromPorch.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool EventPickOutFromPorch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488404u, 0x10488408u, 0x1003f830u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003f7b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003f7a8u>>(type);
}

bool EventPickOutFromPorch::init_(sead::Heap* heap) { return true; }

void EventPickOutFromPorch::leave_() {}

void EventPickOutFromPorch::loadParams_() {
    getStaticParam(&mPickOutItemType_s, "PickOutItemType");
    getDynamicParam(&mIsUseCarryBox_d, "IsUseCarryBox");
}

void EventPickOutFromPorch::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x0378c7b0u, detail::fieldPtr(this, 0x18));
    if (res_3 != 0) {
        detail::setFailed(this);
        botw::abi::call<void>(0x0378c840u, detail::fieldPtr(this, 0x18));
        return;
    }
    u32 res_4 = botw::abi::call<u32>(0x0378c788u, detail::fieldPtr(this, 0x18));
    if (res_4 == 0) {
        return;
    }
    u32 res_5 = botw::abi::call<u32>(0x02b78f34u, detail::fieldPtr(this, 0x18));
    if (res_5 != 0) {
        detail::setFinished(this);
        return;
    }
    detail::setFailed(this);
}

BOTW_EXPORT(0x021adfd0, &EventPickOutFromPorch::calc_);
BOTW_EXPORT(0x021ae894, &EventPickOutFromPorch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021add88, &EventPickOutFromPorch::init_);
BOTW_EXPORT(0x021ae0a0, &EventPickOutFromPorch::leave_);
BOTW_EXPORT(0x021ae0a4, &EventPickOutFromPorch::loadParams_);

} // namespace uking::action
