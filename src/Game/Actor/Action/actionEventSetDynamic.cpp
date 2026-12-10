// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventSetDynamic.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void EventSetDynamic::loadParams_() {
    getAITreeVariable(&mIsChangeToFixedInDemo_a, "IsChangeToFixedInDemo");
}

bool EventSetDynamic::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488518u, 0x1048851cu, 0x100427e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100427d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100427c4u>>(type);
}

bool EventSetDynamic::oneShot_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsChangeToFixedInDemo_a), 0x0);
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_2 == 0) {
        return true;
    }
    if (res_1 == 0) {
        if (val_3 == 0) {
            return true;
        }
        botw::abi::call<void>(0x0348da08u, val_3, 0u, 0u);
        detail::writeField<u8>(detail::ptrOf(mIsChangeToFixedInDemo_a), 0x0, static_cast<u8>(0u));
        return true;
    } else {
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_1), 0xe8);
        detail::writeField<u32>(detail::globalPtr(res_1), 0xe8,
                                static_cast<u32>((val_4 & 0xfffff3ffu)));
        detail::writeField<u8>(detail::ptrOf(mIsChangeToFixedInDemo_a), 0x0, static_cast<u8>(0u));
        return true;
    }
}

BOTW_EXPORT(0x021bd99c, &EventSetDynamic::oneShot_);
BOTW_EXPORT(0x021bd8dc, &constructAction<EventSetDynamic, 0x10042814u>);
BOTW_EXPORT(0x021bd948, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021bda40, &EventSetDynamic::loadParams_);
BOTW_EXPORT(0x021bdb64, &EventSetDynamic::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
