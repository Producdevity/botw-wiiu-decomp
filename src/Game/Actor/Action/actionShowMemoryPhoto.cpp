// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShowMemoryPhoto.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ShowMemoryPhoto::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a5fcu, 0x1048a600u, 0x1009e1a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009e190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009e180u>>(type);
}

bool ShowMemoryPhoto::init_(sead::Heap* heap) { return true; }

void ShowMemoryPhoto::loadParams_() { getDynamicParam(&mPhotoNo_d, "PhotoNo"); }

bool ShowMemoryPhoto::oneShot_() {
    if (detail::ptrOf(mPhotoNo_d) == nullptr) {
        return true;
    }
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mPhotoNo_d), 0x0);
    botw::abi::call<void>(0x0307d9e4u, val_1);
    return true;
}

BOTW_EXPORT(0x023b37b0, &ShowMemoryPhoto::oneShot_);
BOTW_EXPORT(0x023b3de0, &ShowMemoryPhoto::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b375c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023b37e4, &ShowMemoryPhoto::init_);
BOTW_EXPORT(0x023b37ec, &ShowMemoryPhoto::loadParams_);

BOTW_EXPORT(0x023b36f0, &constructAction<ShowMemoryPhoto, 0x1009e1ccu>);

} // namespace uking::action
