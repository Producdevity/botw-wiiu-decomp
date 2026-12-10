// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetWanderPathIndex.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetWanderPathIndex::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a58cu, 0x1048a590u, 0x1009cd50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009cd40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009cd30u>>(type);
}

bool SetWanderPathIndex::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return false;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        if (res_2 == 0) {
            return false;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return false;
        }
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xb34);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xb34,
                                static_cast<u32>((val_3 | 0x400000u)));
        if (detail::fieldPtr(detail::ptrOf(mActor), 0x540) == nullptr) {
            return true;
        }
        u32 val_4 = detail::readField<u32>(detail::fieldPtr(detail::ptrOf(mActor), 0x540), 0x1c);
        if (val_4 == 0) {
            return true;
        }
        botw::abi::call<void>(0x033a613cu, detail::fieldPtr(detail::ptrOf(mActor), 0x540), val_4,
                              0.0f);
        return true;
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x1009cd80u));
        if (detail::ptrOf(mActor) == nullptr) {
            return false;
        }
        u32 res_5 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        if (res_5 == 0) {
            return false;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return false;
        }
        u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0xb34);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xb34,
                                static_cast<u32>((val_6 | 0x400000u)));
        if (detail::fieldPtr(detail::ptrOf(mActor), 0x540) == nullptr) {
            return true;
        }
        u32 val_7 = detail::readField<u32>(detail::fieldPtr(detail::ptrOf(mActor), 0x540), 0x1c);
        if (val_7 == 0) {
            return true;
        }
        botw::abi::call<void>(0x033a613cu, detail::fieldPtr(detail::ptrOf(mActor), 0x540), val_7,
                              0.0f);
        return true;
    }
}

BOTW_EXPORT(0x023abc4c, &SetWanderPathIndex::oneShot_);
BOTW_EXPORT(0x023abb94, &constructAction<SetWanderPathIndex, 0x1009cd9cu>);
BOTW_EXPORT(0x023abbf8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023abe04, &SetWanderPathIndex::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
