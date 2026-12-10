// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGelDisableBodyRot.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkGelDisableBodyRot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b58u, 0x10488b5cu, 0x10054030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10054020u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10054010u>>(type);
}

void ForkGelDisableBodyRot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    auto* gval_2 = detail::readGlobalPtr(0x10486b28u);
    if (gval_2 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486b24u));
        if (res_3 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u8 val_4 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8, static_cast<u8>((val_4 | 1u)));
        return;
    } else {
        detail::writeGlobal<u32>(0x10486b28u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486b24u, static_cast<u32>(0x10054080u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_5 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486b24u));
        if (res_5 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u8 val_6 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8, static_cast<u8>((val_6 | 1u)));
        return;
    }
}

void ForkGelDisableBodyRot::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10486b28u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486b24u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u8 val_3 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                               static_cast<u8>((val_3 & 0xfffffffeu)));
        return;
    } else {
        detail::writeGlobal<u32>(0x10486b28u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486b24u, static_cast<u32>(0x10054080u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486b24u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u8 val_5 = detail::readField<u8>(detail::ptrOf(mActor), 0xfb8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0xfb8,
                               static_cast<u8>((val_5 & 0xfffffffeu)));
        return;
    }
}

BOTW_EXPORT(0x0220c684, &ForkGelDisableBodyRot::enter_);
BOTW_EXPORT(0x0220c720, &ForkGelDisableBodyRot::leave_);
BOTW_EXPORT(0x0220c5c4, &constructAction<ForkGelDisableBodyRot, 0x100540a4u>);
BOTW_EXPORT(0x0220c628, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0220ca78, &ForkGelDisableBodyRot::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
