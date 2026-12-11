// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabUp.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include <math/seadVector.h>

namespace uking::action {

namespace {

struct GrabHandleBuf {
    be<u8> mB0{};
    BOTW_PAD(0x01, 0x03);
    be<u32> mU4{};
    be<u8> mB8{};
    BOTW_PAD(0x09, 0x03);
};

struct GrabWaterView {
    BOTW_PAD(0x00, 0x1c);
    be<f32> mHeight1c{};
};
BOTW_CHECK_OFFSET(GrabWaterView, mHeight1c, 0x1c);

struct PlayerGrabUpActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mCtrl394{};
    BOTW_PAD(0x398, 0x4a4);
    be<u32> mFlags83c{};
    BOTW_PAD(0x840, 0x8);
    be<u32> mFlags848{};
    BOTW_PAD(0x84c, 0x90);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x958);
    sead::Vector3f mPos1238{};
    BOTW_PAD(0x1244, 0x64);
    be<u8> mFlag12a8{};
    be<u8> mFlag12a9{};
    be<u8> mFlag12aa{};
};
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mCtrl394, 0x394);
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mFlags848, 0x848);
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mPos1238, 0x1238);
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mFlag12a8, 0x12a8);

} // namespace

void PlayerGrabUp::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 isGrabbed = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x63c) != 0 ? 1u : 0u;
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p = reinterpret_cast<PlayerGrabUpActorView*>(detail::ptrOf(mActor));
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 0x21u;
    if (isGrabbed != 0) {
        p->mFlags848 = static_cast<u32>(p->mFlags848) | 0x4000u;
        p->mFlag12a8 = 0;
        p->mFlag12aa = 1;
        botw::abi::call<void>(0x02d9310cu, p);
        botw::GuestLocal<GrabHandleBuf> handle;
        handle->mB0 = 0;
        handle->mB8 = 0;
        handle->mU4 = 0;
        auto* mgr =
            detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046ce48u)));
        botw::abi::call<void>(0x03172cc0u, mgr, handle.ptr());
        auto* waterInfo = botw::abi::call<GrabWaterView*>(0x030e3a9cu, handle.ptr());
        botw::abi::call<void>(0x03713060u, detail::ptrOf(p->mCtrl394), 16u, 0u,
                              static_cast<f32>(waterInfo->mHeight1c) -
                                  static_cast<f32>(p->mPos1238.y));
        botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
        p->mFlag12a9 = 0;
        botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101cf798u), 1u, -1.0f);
    } else {
        p->mFlag12a8 = 1;
        p->mFlag12aa = 0;
        p->mFlag12a9 = 0;
        botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101cf798u), 1u, -1.0f);
    }
    p->mFlags83c = static_cast<u32>(p->mFlags83c) | 0x00020000u;
}

bool PlayerGrabUp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff1cu, 0x10490fbcu, 0x101cf784u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cf774u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cf754u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cf744u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cf734u>>(type);
}

void PlayerGrabUp::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x848);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x848, static_cast<u32>((val_1 & 0xffffbfffu)));
}

BOTW_EXPORT(0x02c92160, &PlayerGrabUp::enter_);
BOTW_EXPORT(0x02c92818, &PlayerGrabUp::leave_);
BOTW_EXPORT(0x02c92af4, &PlayerGrabUp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c92c34, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c920fc, &constructActionWithPad<PlayerGrabUp, 0x101cf7c0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
