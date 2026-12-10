// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCAnchorWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void NPCAnchorWait::loadParams_() {
    getDynamicParam(&mIsRainAnchor_d, "IsRainAnchor");
    getDynamicParam(&mIsStartSameAS_d, "IsStartSameAS");
    getDynamicParam(&mASName_d, "ASName");
}

bool NPCAnchorWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c70u, 0x10489c74u, 0x10081908u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100818c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100818b8u>>(type);
}

bool NPCAnchorWait::init_(sead::Heap* heap) {
    (void)heap;
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u32>(this, 0x20, static_cast<u32>(0u));
            return true;
        } else {
            u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_2 != 0) {
                detail::writePtr(this, 0x20, detail::ptrOf(mActor));
                return true;
            }
            detail::writeField<u32>(this, 0x20, static_cast<u32>(0u));
            return true;
        }
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x100818f8u));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u32>(this, 0x20, static_cast<u32>(0u));
            return true;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_3 != 0) {
                detail::writePtr(this, 0x20, detail::ptrOf(mActor));
                return true;
            }
            detail::writeField<u32>(this, 0x20, static_cast<u32>(0u));
            return true;
        }
    }
}

void NPCAnchorWait::leave_() {
    mIsWaiting = false;
    if (auto* ctrl = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c))
        botw::abi::call<void>(0x03467dd8u, ctrl);
}

BOTW_EXPORT(0x0230c0d8, &NPCAnchorWait::init_);
BOTW_EXPORT(0x0230c72c, &NPCAnchorWait::leave_);
BOTW_EXPORT(0x0230c774, &NPCAnchorWait::loadParams_);
BOTW_EXPORT(0x0230cf8c, &NPCAnchorWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
