// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStick.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct StickActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<void> mAiParam{};
};
BOTW_CHECK_OFFSET(StickActorView, mAiParam, 0x39c);

} // namespace

void Stick::leave_() {
    void* handle =
        (mStickMode == 3) ? static_cast<void*>(mAltHandle) : static_cast<void*>(mDefaultHandle);
    botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor), handle);
}

void Stick::loadParams_() {
    if (!reinterpret_cast<const StickActorView*>(detail::ptrOf(mActor))->mAiParam)
        return;
    getDynamicParam(&mStickPos_d, "StickPos");
    getDynamicParam(&mStickPosDiv_d, "StickPosDiv");
    getDynamicParam(&mStickActor_d, "StickActor");
    getDynamicParam(&mStickBodyName_d, "StickBodyName");
}

bool Stick::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a984u, 0x1048a980u, 0x100a99d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a99b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a99a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a9990u>>(type);
}

BOTW_EXPORT(0x023fb23c, &Stick::loadParams_);
BOTW_EXPORT(0x023fce7c, &Stick::leave_);
BOTW_EXPORT(0x023fd6c8, &Stick::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
