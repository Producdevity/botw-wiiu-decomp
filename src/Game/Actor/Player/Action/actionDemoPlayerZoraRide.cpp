// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionDemoPlayerZoraRide.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DemoPlayerZoraRide::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcf8u, 0x10490eb0u, 0x101c7f78u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c7f68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c7f48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c7f38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c7f28u>>(type);
}

void DemoPlayerZoraRide::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x844);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x844, static_cast<u32>((val_1 & 0xfffffeffu)));
    botw::abi::tail_call<void>(0x0379884cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02c5f474, &DemoPlayerZoraRide::leave_);
BOTW_EXPORT(0x02c5f770, &DemoPlayerZoraRide::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
