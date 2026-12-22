// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackseatKorokWait.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

BackseatKorokWait* BackseatKorokWait::construct(BackseatKorokWait* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<BackseatKorokWait*>(detail::allocObject(0x3cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1001fdacu);
    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x14, 0u);
    for (s32 off = 0x18; off < 0x38; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    detail::writeField<u8>(self, 0x38, 0u);
    return self;
}

bool BackseatKorokWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487804u, 0x10487808u, 0x1001fd00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001fcf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001fce0u>>(type);
}

void BackseatKorokWait::leave_() {}

void BackseatKorokWait::loadParams_() {
    getStaticParam(&mAppearDist_s, "AppearDist");
    getStaticParam(&mDisappearDist_s, "DisappearDist");
    getStaticParam(&mWaitASName_s, "WaitASName");
    getStaticParam(&mAppearASName_s, "AppearASName");
    getStaticParam(&mDisappearASName_s, "DisappearASName");
    getMapUnitParam(&mPlacementType_m, "PlacementType");
}

bool BackseatKorokWait::init_(sead::Heap* heap) {
    (void)heap;
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        if (res_2 == 0) {
            return true;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        detail::writeField<u32>(detail::ptrOf(mActor), 0xb94, static_cast<u32>(0u));
        return true;
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x1001fd30u));
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        if (res_3 == 0) {
            return true;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return true;
        }
        detail::writeField<u32>(detail::ptrOf(mActor), 0xb94, static_cast<u32>(0u));
        return true;
    }
}

BOTW_EXPORT(0x020f9ac0, &BackseatKorokWait::construct);
BOTW_EXPORT(0x020f9c28, &BackseatKorokWait::init_);
BOTW_EXPORT(0x020fa800, &BackseatKorokWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020f9bd4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020fa614, &BackseatKorokWait::leave_);
BOTW_EXPORT(0x020fa618, &BackseatKorokWait::loadParams_);

} // namespace uking::action
