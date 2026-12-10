// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventOpenGetWeaponDemo.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventOpenGetWeaponDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883f4u, 0x104883f8u, 0x1003f47cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104883ecu, 0x104883f0u, 0x1003f46cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003f45cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003f44cu>>(type);
}

void EventOpenGetWeaponDemo::calc_() {
    botw::abi::call<void>(0x021abc20u, this);
    auto* gval_1 = detail::readGlobalPtr(0x10486440u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104864a4u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5e4);
        if (res_3 == 0) {
            return;
        }
        botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
        return;
    } else {
        detail::writeGlobal<u32>(0x10486440u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104864a4u, static_cast<u32>(0x1003f4acu));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104864a4u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_5 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x5e4);
        if (res_5 == 0) {
            return;
        }
        botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
        return;
    }
}

BOTW_EXPORT(0x021ac548, &EventOpenGetWeaponDemo::calc_);
BOTW_EXPORT(0x021ac4f4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021aba50u>);
BOTW_EXPORT(0x021ac8c0, &EventOpenGetWeaponDemo::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021ac490,
            &constructActionWithPad<EventOpenGetWeaponDemo, 0x1003f4d0u, 0x021ab9dcu, 0x8u>);

} // namespace uking::action
