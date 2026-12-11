// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDynamicFireWood.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DynamicFireWood::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104880e8u, 0x104880ecu, 0x10036ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104880e0u, 0x104880e4u, 0x10036ed4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104880d8u, 0x104880dcu, 0x10036ec4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10036eb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10036ea4u>>(type);
}

bool DynamicFireWood::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021d0afcu, this, heap);
}
void DynamicFireWood::leave_() { botw::abi::tail_call<void>(0x021d0cc4u, this); }
void DynamicFireWood::loadParams_() { botw::abi::tail_call<void>(0x021d0cc8u, this); }

bool DynamicFireWood::handleMessage_(const ksys::Message& message) {
    const auto* msg_type = detail::vcallAt<const be<u32>*>(&message, 0x00, 0x24);
    if (static_cast<u32>(*msg_type) == 0x080000beu && static_cast<u8>(mIsActive) == 0) {
        mShouldDelete = 1;
        return true;
    }
    return botw::abi::call<bool>(0x021d0d28u, this, &message);
}

void DynamicFireWood::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x021d0b50u, this);
    detail::writeField<u8>(this, 0x24, static_cast<u8>(0u));
}

void DynamicFireWood::calc_() {
    botw::abi::call<void>(0x021d0c54u, this);
    u8 val_1 = detail::readField<u8>(this, 0x24);
    if (val_1 == 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x43c);
    if (res_2 == 0) {
        detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x1b4, 0u);
        return;
    } else {
        detail::writeField<u32>(detail::globalPtr(res_2), 0x4, static_cast<u32>(1u));
        detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x1b4, 0u);
        return;
    }
}

BOTW_EXPORT(0x0217bbbc, &DynamicFireWood::enter_);
BOTW_EXPORT(0x0217bbf0, &DynamicFireWood::calc_);
BOTW_EXPORT(0x0217bbb8, &DynamicFireWood::init_);
BOTW_EXPORT(0x0217bc64, &DynamicFireWood::leave_);
BOTW_EXPORT(0x0217bc68, &DynamicFireWood::loadParams_);
BOTW_EXPORT(0x0217bc6c, &DynamicFireWood::handleMessage_);
BOTW_EXPORT(0x0217bb64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d0aa8u>);
BOTW_EXPORT(0x0217bddc, &DynamicFireWood::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
