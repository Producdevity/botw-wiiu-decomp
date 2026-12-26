// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabReady.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct GrabReadyHandleView {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 3);
    be<u32> mVal4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 3);
};
BOTW_CHECK_SIZE(GrabReadyHandleView, 0x0c);

struct GrabReadyActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mAsCtrl{};
    BOTW_PAD(0x398, 0x544);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x95c);
    be<f32> mBaseY123c{};
    BOTW_PAD(0x1240, 0x68);
    be<u8> mFlag12a8{};
};
BOTW_CHECK_OFFSET(GrabReadyActorView, mAsCtrl, 0x394);
BOTW_CHECK_OFFSET(GrabReadyActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(GrabReadyActorView, mBaseY123c, 0x123c);
BOTW_CHECK_OFFSET(GrabReadyActorView, mFlag12a8, 0x12a8);

} // namespace

void PlayerGrabReady::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p1 = reinterpret_cast<GrabReadyActorView*>(detail::ptrOf(mActor));
    p1->mFlags8dc = static_cast<u32>(p1->mFlags8dc) | 1u;
    auto* p2 = reinterpret_cast<GrabReadyActorView*>(detail::ptrOf(mActor));
    p2->mFlags8dc = static_cast<u32>(p2->mFlags8dc) | 0x20u;
    auto* p3 = reinterpret_cast<GrabReadyActorView*>(detail::ptrOf(mActor));
    p3->mFlag12a8 = 0;
    botw::abi::call<void>(0x02d9310cu, detail::ptrOf(mActor));
    botw::GuestLocal<GrabReadyHandleView> handle;
    handle->mFlag0 = 0;
    handle->mVal4 = 0;
    handle->mFlag8 = 0;
    auto* mgr = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046ce48u)));
    botw::abi::call<void>(0x03172cc0u, mgr, handle.ptr());
    botw::GuestLocal<sead::Vector3f> pos;
    botw::abi::call<void>(0x030e4cdcu, handle.ptr(), pos.ptr());
    botw::GuestLocal<sead::Vector3f> aabbMin;
    botw::GuestLocal<sead::Vector3f> aabbMax;
    botw::abi::call<void>(0x030e1e64u, handle.ptr(), aabbMin.ptr(), aabbMax.ptr());
    f32 extent = static_cast<f32>(aabbMax->x) - static_cast<f32>(aabbMin->x);
    const f32 dy = static_cast<f32>(aabbMax->y) - static_cast<f32>(aabbMin->y);
    if (extent < dy) {
        extent = dy;
    }
    const f32 dz = static_cast<f32>(aabbMax->z) - static_cast<f32>(aabbMin->z);
    if (extent < dz) {
        extent = dz;
    }
    f32 halfExtent = extent * 0.5f;
    const f32 scale = botw::abi::call<f32>(0x030e86a4u, handle.ptr());
    halfExtent *= scale;
    botw::GuestLocal<sead::Vector3f> startPos;
    botw::GuestLocal<sead::Vector3f> endPos;
    startPos->x = pos->x;
    startPos->y = pos->y;
    startPos->z = pos->z;
    endPos->x = pos->x;
    endPos->y = static_cast<f32>(pos->y) - (halfExtent + 0.1f);
    endPos->z = pos->z;
    const u32 hit = botw::abi::call<u32>(0x02d85374u, detail::ptrOf(mActor), startPos.ptr(),
                                         endPos.ptr(), pos.ptr(), 0u);
    auto* p4 = reinterpret_cast<GrabReadyActorView*>(detail::ptrOf(mActor));
    f32 targetY = pos->y;
    if (hit == 0) {
        targetY -= halfExtent;
        pos->y = targetY;
    }
    const f32 heightDiff = targetY - static_cast<f32>(p4->mBaseY123c);
    botw::abi::call<void>(0x03713060u, detail::ptrOf(p4->mAsCtrl), 16u, 0u, heightDiff);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cf27cu), -1.0f,
                          1u);
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
}

bool PlayerGrabReady::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff10u, 0x10490fb0u, 0x101cf260u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cf250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cf240u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cf230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cf220u>>(type);
}

void PlayerGrabReady::calc_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8);
    if (val_1 == 0) {
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
        u32 res_3 = botw::abi::call<u32>(0x0370e3bcu, val_2, 0x0u, 0x0u);
        if (res_3 == 0) {
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            return;
        }
        detail::setFinished(this);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        return;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
        if (res_4 != 0) {
            u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
            u32 res_6 = botw::abi::call<u32>(0x0370e3bcu, val_5, 0x0u, 0x0u);
            if (res_6 == 0) {
                botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                return;
            }
            detail::setFinished(this);
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            return;
        } else {
            detail::setFailed(this);
            u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
            u32 res_8 = botw::abi::call<u32>(0x0370e3bcu, val_7, 0x0u, 0x0u);
            if (res_8 == 0) {
                botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                return;
            }
            detail::setFinished(this);
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            return;
        }
    }
}

BOTW_EXPORT(0x02c90a10, &PlayerGrabReady::enter_);
BOTW_EXPORT(0x02c90bcc, &PlayerGrabReady::calc_);
BOTW_EXPORT(0x02c90f34, &PlayerGrabReady::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c91074, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c909ac, &constructActionWithPad<PlayerGrabReady, 0x101cf298u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
