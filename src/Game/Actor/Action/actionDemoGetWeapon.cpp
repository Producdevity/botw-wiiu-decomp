// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoGetWeapon.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DemoGetWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e48u, 0x10487e4cu, 0x10030614u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e38u, 0x10487e3cu, 0x10030604u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100305f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100305e4u>>(type);
}

bool DemoGetWeapon::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x031124f8u, this, heap);
}
void DemoGetWeapon::loadParams_() { botw::abi::tail_call<void>(0x03112500u, this); }

bool DemoGetWeapon::oneShot_() {
    u32 res_1 = botw::abi::call<u32>(0x03112488u, this);
    if (res_1 == 0) {
        return false;
    }
    auto* gval_2 = detail::readGlobalPtr(0x10486440u);
    if (gval_2 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
            botw::abi::call<void>(0x034c4218u, val_3, 0u, 0u);
            botw::abi::call<void>(0x02158858u, this);
            return true;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104864a4u));
        if (res_4 == 0) {
            u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
            botw::abi::call<void>(0x034c4218u, val_5, 0u, 0u);
            botw::abi::call<void>(0x02158858u, this);
            return true;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
            botw::abi::call<void>(0x034c4218u, val_6, 0u, 0u);
            botw::abi::call<void>(0x02158858u, this);
            return true;
        }
        detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x654, 1u);
        detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x5b4);
        botw::abi::call<void>(0x024a257cu, detail::ptrOf(mActor));
        u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
        botw::abi::call<void>(0x034c4218u, val_7, 0u, 0u);
        botw::abi::call<void>(0x02158858u, this);
        return true;
    } else {
        detail::writeGlobal<u32>(0x10486440u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104864a4u, static_cast<u32>(0x10030644u));
        if (detail::ptrOf(mActor) == nullptr) {
            u32 val_8 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
            botw::abi::call<void>(0x034c4218u, val_8, 0u, 0u);
            botw::abi::call<void>(0x02158858u, this);
            return true;
        }
        u32 res_9 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104864a4u));
        if (res_9 == 0) {
            u32 val_10 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
            botw::abi::call<void>(0x034c4218u, val_10, 0u, 0u);
            botw::abi::call<void>(0x02158858u, this);
            return true;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            u32 val_11 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
            botw::abi::call<void>(0x034c4218u, val_11, 0u, 0u);
            botw::abi::call<void>(0x02158858u, this);
            return true;
        }
        detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x654, 1u);
        detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x5b4);
        botw::abi::call<void>(0x024a257cu, detail::ptrOf(mActor));
        u32 val_12 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
        botw::abi::call<void>(0x034c4218u, val_12, 0u, 0u);
        botw::abi::call<void>(0x02158858u, this);
        return true;
    }
}

BOTW_EXPORT(0x0215889c, &DemoGetWeapon::oneShot_);
BOTW_EXPORT(0x021589a0, &DemoGetWeapon::init_);
BOTW_EXPORT(0x021589a4, &DemoGetWeapon::loadParams_);
BOTW_EXPORT(0x02158804, &ksys::act::ai::ActionBase::destroyBaseDefault<0x03112434u>);
BOTW_EXPORT(0x02158c74, &DemoGetWeapon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021587a0, &constructActionWithPad<DemoGetWeapon, 0x10030668u, 0x031123d0u, 0x0u>);

} // namespace uking::action
