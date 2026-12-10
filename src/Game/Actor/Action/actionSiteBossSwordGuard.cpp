// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordGuard.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SiteBossSwordGuard::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7e8u, 0x1048a7ecu, 0x100a53bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489250u, 0x1048924cu, 0x100a53acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x100a539cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a538cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a537cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a536cu>>(type);
}

void SiteBossSwordGuard::loadParams_() { botw::abi::tail_call<void>(0x0226b3ccu, this); }

void SiteBossSwordGuard::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10487aa4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            botw::GuestCString key_2_cs("ShieldChemical");
            botw::GuestLocal<sead::SafeString> key_2(key_2_cs.cstr());
            u32 res_3 = botw::abi::call<u32>(0x03799dd4u, detail::ptrOf(mActor), key_2.ptr());
            if (res_3 == 0) {
                return;
            }
            botw::abi::call<void>(0x03197fb8u, res_3, 1u);
            botw::abi::call<void>(0x031983c8u, res_3, 0u);
            botw::abi::call<void>(0x03199310u, res_3, 0u);
            return;
        } else {
            detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
            botw::GuestCString key_4_cs("ShieldChemical");
            botw::GuestLocal<sead::SafeString> key_4(key_4_cs.cstr());
            u32 res_5 = botw::abi::call<u32>(0x03799dd4u, detail::ptrOf(mActor), key_4.ptr());
            if (res_5 == 0) {
                return;
            }
            botw::abi::call<void>(0x03197fb8u, res_5, 1u);
            botw::abi::call<void>(0x031983c8u, res_5, 0u);
            botw::abi::call<void>(0x03199310u, res_5, 0u);
            return;
        }
    } else {
        detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a5474u));
        if (detail::ptrOf(mActor) == nullptr) {
            botw::GuestCString key_6_cs("ShieldChemical");
            botw::GuestLocal<sead::SafeString> key_6(key_6_cs.cstr());
            u32 res_7 = botw::abi::call<u32>(0x03799dd4u, detail::ptrOf(mActor), key_6.ptr());
            if (res_7 == 0) {
                return;
            }
            botw::abi::call<void>(0x03197fb8u, res_7, 1u);
            botw::abi::call<void>(0x031983c8u, res_7, 0u);
            botw::abi::call<void>(0x03199310u, res_7, 0u);
            return;
        } else {
            detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
            botw::GuestCString key_8_cs("ShieldChemical");
            botw::GuestLocal<sead::SafeString> key_8(key_8_cs.cstr());
            u32 res_9 = botw::abi::call<u32>(0x03799dd4u, detail::ptrOf(mActor), key_8.ptr());
            if (res_9 == 0) {
                return;
            }
            botw::abi::call<void>(0x03197fb8u, res_9, 1u);
            botw::abi::call<void>(0x031983c8u, res_9, 0u);
            botw::abi::call<void>(0x03199310u, res_9, 0u);
            return;
        }
    }
}

BOTW_EXPORT(0x023df89c, &SiteBossSwordGuard::leave_);
BOTW_EXPORT(0x023df960, &SiteBossSwordGuard::loadParams_);
BOTW_EXPORT(0x023dff8c, &SiteBossSwordGuard::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023df3d0,
            &constructActionWithPad<SiteBossSwordGuard, 0x100a5518u, 0x0226abccu, 0x5cu>);

} // namespace uking::action
