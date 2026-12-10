// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventBind.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventBind::loadParams_() {
    getDynamicParam(&mRotOffsetX_d, "RotOffsetX");
    getDynamicParam(&mRotOffsetY_d, "RotOffsetY");
    getDynamicParam(&mRotOffsetZ_d, "RotOffsetZ");
    getDynamicParam(&mTransOffsetX_d, "TransOffsetX");
    getDynamicParam(&mTransOffsetY_d, "TransOffsetY");
    getDynamicParam(&mTransOffsetZ_d, "TransOffsetZ");
    getDynamicParam(&mIsContinueBind_d, "IsContinueBind");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mNodeName_d, "NodeName");
    getAITreeVariable(&mEventBindUnit_a, "EventBindUnit");
}

bool EventBind::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104882ecu, 0x104882f0u, 0x1003c364u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003c324u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003c314u>>(type);
}

bool EventBind::init_(sead::Heap* heap) {
    (void)heap;
    detail::writePtr(detail::ptrOf(mEventBindUnit_a), 0x0, detail::fieldPtr(this, 0xb8));
    return true;
}

void EventBind::leave_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsContinueBind_d), 0x0);
    if (val_1 != 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(this, 0xbc);
    if (val_2 != 0) {
        botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
        detail::writeField<u32>(this, 0xbc, static_cast<u32>(0u));
        return;
    }
    botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x0219ab9c, &EventBind::init_);
BOTW_EXPORT(0x0219ace4, &EventBind::leave_);
BOTW_EXPORT(0x0219ad54, &EventBind::loadParams_);

BOTW_EXPORT(0x0219c6ec, &EventBind::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
