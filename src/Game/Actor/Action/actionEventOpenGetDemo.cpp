// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventOpenGetDemo.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct GetDemoActorView {
    BOTW_PAD(0x00, 0x04);
    u8 mName[0x08]{};
};
BOTW_CHECK_OFFSET(GetDemoActorView, mName, 0x04);

} // namespace

void EventOpenGetDemo::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0) {
        return;
    }
    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0) {
        return;
    }
    auto* mgr = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1047b054u)));
    if (!mgr) {
        botw::abi::call<void>(0x030ea2e0u, this);
        mFlags.set(Flag_Changeable);
        return;
    }
    if (static_cast<u8>(mIsWaitingClose) != 0) {
        if (botw::abi::call<u32>(0x035fda08u, mgr) == 0) {
            botw::abi::call<void>(0x030ea2ccu, this);
            mFlags.set(Flag_Changeable);
        }
        return;
    }
    if (static_cast<u8>(mIsOpened) != 0) {
        if (botw::abi::call<u32>(0x035fda08u, mgr) != 0) {
            mIsWaitingClose = 1;
        }
        return;
    }
    if (botw::abi::call<u32>(0x035fda08u, mgr) != 0) {
        botw::abi::call<void>(0x035ff004u, mgr);
        return;
    }
    if (*reinterpret_cast<const u8*>(detail::ptrOf(mIsInvalidOpenPouch_d)) != 0) {
        botw::abi::call<void>(0x030786e4u);
    }
    auto* actor = reinterpret_cast<GetDemoActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x035fe7f4u, mgr, actor->mName);
    mIsOpened = 1;
}

bool EventOpenGetDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883ecu, 0x104883f0u, 0x1003f314u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003f304u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003f2f4u>>(type);
}

BOTW_EXPORT(0x021aba50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021abc20, &EventOpenGetDemo::calc_);
BOTW_EXPORT(0x021ac3d4, &EventOpenGetDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
