// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCameraEdit.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool CameraEdit::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fbf4u, 0x10490554u, 0x101b3890u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101b3880u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101b3870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101b3860u>>(type);
}

void CameraEdit::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (detail::ptrOf(mActor) == nullptr) {
        return;
    }
    auto* gval_1 = detail::readGlobalPtr(0x1049054cu);
    if (gval_1 != nullptr) {
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10490550u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        void* obj_3 = botw::abi::call<void*>(0x02c02cf8u, detail::ptrOf(mActor));
        u32 val_4 = detail::readField<u32>(this, 0x10);
        detail::writeField<u32>(obj_3, 0x0, static_cast<u32>(val_4));
        u32 val_5 = detail::readField<u32>(this, 0x14);
        detail::writeField<u32>(obj_3, 0x4, static_cast<u32>(val_5));
        u32 val_6 = detail::readField<u32>(this, 0x18);
        detail::writeField<u32>(obj_3, 0x8, static_cast<u32>(val_6));
        u32 val_7 = detail::readField<u32>(this, 0x1c);
        detail::writeField<u32>(obj_3, 0xc, static_cast<u32>(val_7));
        u32 val_8 = detail::readField<u32>(this, 0x20);
        detail::writeField<u32>(obj_3, 0x10, static_cast<u32>(val_8));
        u32 val_9 = detail::readField<u32>(this, 0x24);
        detail::writeField<u32>(obj_3, 0x14, static_cast<u32>(val_9));
        u32 val_10 = detail::readField<u32>(this, 0x28);
        detail::writeField<u32>(obj_3, 0x18, static_cast<u32>(val_10));
        return;
    } else {
        detail::writeGlobal<u32>(0x1049054cu, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10490550u, static_cast<u32>(0x101b38b0u));
        u32 res_11 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10490550u));
        if (res_11 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        void* obj_12 = botw::abi::call<void*>(0x02c02cf8u, detail::ptrOf(mActor));
        u32 val_13 = detail::readField<u32>(this, 0x10);
        detail::writeField<u32>(obj_12, 0x0, static_cast<u32>(val_13));
        u32 val_14 = detail::readField<u32>(this, 0x14);
        detail::writeField<u32>(obj_12, 0x4, static_cast<u32>(val_14));
        u32 val_15 = detail::readField<u32>(this, 0x18);
        detail::writeField<u32>(obj_12, 0x8, static_cast<u32>(val_15));
        u32 val_16 = detail::readField<u32>(this, 0x1c);
        detail::writeField<u32>(obj_12, 0xc, static_cast<u32>(val_16));
        u32 val_17 = detail::readField<u32>(this, 0x20);
        detail::writeField<u32>(obj_12, 0x10, static_cast<u32>(val_17));
        u32 val_18 = detail::readField<u32>(this, 0x24);
        detail::writeField<u32>(obj_12, 0x14, static_cast<u32>(val_18));
        u32 val_19 = detail::readField<u32>(this, 0x28);
        detail::writeField<u32>(obj_12, 0x18, static_cast<u32>(val_19));
        return;
    }
}

BOTW_EXPORT(0x02b9fa58, &CameraEdit::enter_);
BOTW_EXPORT(0x02b9ff2c, &CameraEdit::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ba0028, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
