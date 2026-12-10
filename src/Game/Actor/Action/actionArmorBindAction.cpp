// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArmorBindAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ArmorBindAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fbc0u, 0x104928f8u, 0x10299690u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10299670u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10299660u>>(type);
}

void ArmorBindAction::leave_() {
    botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
    u32 val_2 = detail::readField<u32>(this, 0x14);
    detail::writeField<u32>(this, 0x10, static_cast<u32>(0u));
    if (val_2 == 0) {
        return;
    }
    auto* gval_3 = detail::readGlobalPtr(0x10486328u);
    if (gval_3 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x1048632cu));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_5 = botw::abi::call<u32>(0x03289108u, detail::ptrOf(mActor));
        if (res_5 == 0) {
            return;
        }
        u32 val_6 = detail::readField<u32>(this, 0x14);
        botw::abi::call<void>(0x037988acu, res_5, val_6);
        u32 val_7 = detail::readField<u32>(this, 0x14);
        botw::abi::call<void>(0x037988acu, res_5, (val_7 + 0x74u));
        return;
    } else {
        detail::writeGlobal<u32>(0x10486328u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x1048632cu, static_cast<u32>(0x102996a0u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_8 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x1048632cu));
        if (res_8 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_9 = botw::abi::call<u32>(0x03289108u, detail::ptrOf(mActor));
        if (res_9 == 0) {
            return;
        }
        u32 val_10 = detail::readField<u32>(this, 0x14);
        botw::abi::call<void>(0x037988acu, res_9, val_10);
        u32 val_11 = detail::readField<u32>(this, 0x14);
        botw::abi::call<void>(0x037988acu, res_9, (val_11 + 0x74u));
        return;
    }
}

BOTW_EXPORT(0x0325fd38, &ArmorBindAction::leave_);
BOTW_EXPORT(0x0325fe4c, &ArmorBindAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
