// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonItemInCarryBox.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DragonItemInCarryBox::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487fb4u, 0x10487fb8u, 0x10034210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487facu, 0x10487fb0u, 0x10034200u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100341f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100341e0u>>(type);
}

bool DragonItemInCarryBox::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022a7f64u, this, heap);
}
void DragonItemInCarryBox::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022a7f6cu, this, params);
}
void DragonItemInCarryBox::leave_() { botw::abi::tail_call<void>(0x022a8148u, this); }

void DragonItemInCarryBox::loadParams_() {
    botw::abi::call<void>(0x022a82e0u, this);
    getAITreeVariable(&mIsInsideObserverArea_a, "IsInsideObserverArea");
}

void DragonItemInCarryBox::calc_() {
    botw::abi::call<void>(0x022a80b8u, this);
    detail::writeField<u8>(detail::ptrOf(mActor), 0x431, static_cast<u8>(1u));
}

bool DragonItemInCarryBox::handleMessage_(const ksys::Message& message) {
    const auto* msg_type = detail::vcallAt<const be<u32>*>(&message, 0x00, 0x24);
    if (static_cast<u32>(*msg_type) != 0x03000009u)
        return false;
    *detail::ptrOf(mIsInsideObserverArea_a) = true;
    return true;
}

BOTW_EXPORT(0x0216b04c, &DragonItemInCarryBox::calc_);
BOTW_EXPORT(0x0216b088, &DragonItemInCarryBox::loadParams_);
BOTW_EXPORT(0x0216b0dc, &DragonItemInCarryBox::handleMessage_);
BOTW_EXPORT(0x0216b044, &DragonItemInCarryBox::init_);
BOTW_EXPORT(0x0216b048, &DragonItemInCarryBox::enter_);
BOTW_EXPORT(0x0216b084, &DragonItemInCarryBox::leave_);
BOTW_EXPORT(0x0216aff0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022a7f10u>);
BOTW_EXPORT(0x0216b3fc, &DragonItemInCarryBox::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0216af84,
            &constructActionWithPad<DragonItemInCarryBox, 0x1003424cu, 0x022a7ea0u, 0x8u>);

} // namespace uking::action
