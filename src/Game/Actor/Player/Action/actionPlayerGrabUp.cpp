// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabUp.h"

#include <array>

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

struct GrabSubActionArgs {
    std::array<std::array<be<f32>, 4>, 3> mMtx{};
    be<f32> mFloat30{};
    u8 mFlag34{};
    u8 mFlag35{};
    u8 mFlag36{};
    u8 mPad37{};
};
BOTW_CHECK_SIZE(GrabSubActionArgs, 0x38);
BOTW_CHECK_OFFSET(GrabSubActionArgs, mFloat30, 0x30);
BOTW_CHECK_OFFSET(GrabSubActionArgs, mFlag34, 0x34);

struct GrabTriggerPmf {
    be<u32> mWord0{};
    be<u32> mWord4{};
};
BOTW_CHECK_SIZE(GrabTriggerPmf, 0x08);

struct PlayerGrabUpActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mCtrl394{};
    BOTW_PAD(0x398, 0x4a4);
    be<u32> mFlags83c{};
    BOTW_PAD(0x840, 0x8);
    be<u32> mFlags848{};
    BOTW_PAD(0x84c, 0x90);
    be<u32> mFlags8dc{};
    BOTW_PAD(0x8e0, 0x21);
    u8 mFlag901{};
    BOTW_PAD(0x902, 0x936);
    sead::Vector3f mPos1238{};
    BOTW_PAD(0x1244, 0x64);
    be<u8> mFlag12a8{};
    be<u8> mFlag12a9{};
    be<u8> mFlag12aa{};
    BOTW_PAD(0x12ab, 0x2bd);
    u8 mMtx1568[0x30]{};
    BOTW_PAD(0x1598, 0x52c);
    be<f32> mVal1ac4{};
};
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mCtrl394, 0x394);
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mFlags83c, 0x83c);
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mFlags848, 0x848);
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mFlag901, 0x901);
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mPos1238, 0x1238);
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mFlag12a8, 0x12a8);
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mMtx1568, 0x1568);
BOTW_CHECK_OFFSET(PlayerGrabUpActorView, mVal1ac4, 0x1ac4);

void* getGrabbedActor(void* actor) {
    void* grabbed = botw::abi::call<void*>(0x0378af4cu, actor);
    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
        detail::writeGlobal<u32>(0x10485cdcu, 0x101cf764u);
        detail::writeGlobal<u32>(0x10485cd8u, 1u);
    }
    if (grabbed != nullptr &&
        detail::vcallAt<u32>(grabbed, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x10485cdcu>()) != 0u &&
        grabbed != nullptr) {
        return grabbed;
    }
    return nullptr;
}

void initGrabSubActionArgs(GrabSubActionArgs* args, PlayerGrabUpActorView* p, be<f32> val) {
    botw::abi::call<void>(0x03c6fe5cu, p->mMtx1568, args);
    args->mMtx[0][3] = p->mPos1238.x;
    args->mMtx[1][3] = p->mPos1238.y;
    args->mMtx[2][3] = p->mPos1238.z;
    args->mFlag36 = 0;
    args->mFlag34 = 1;
    args->mFlag35 = 1;
    args->mFloat30 = val;
}

void failGrabUp(PlayerGrabUp* self, PlayerGrabUpActorView* actor) {
    detail::vcallAt<void>(actor, 0xe8, 0x724, 0u);
    self->setFailed();
}

bool triggerGrabEvent(PlayerGrabUpActorView* actor, u32 event_id, u32 word0_addr, u32 word4_addr) {
    botw::GuestLocal<GrabTriggerPmf> pmf;
    pmf->mWord0 = detail::readGlobal<u32>(word0_addr);
    pmf->mWord4 = detail::readGlobal<u32>(word4_addr);
    return botw::abi::call<u32>(0x0370f324u, detail::ptrOf(actor->mCtrl394), event_id, 0u, 0u, 0u,
                                pmf.ptr(), 1u) != 0u;
}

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

void PlayerGrabUp::calc_() {
    const be<f32> float_val = botw::global_at<be<f32>, 0x101cf794u>();
    auto* p = reinterpret_cast<PlayerGrabUpActorView*>(detail::ptrOf(mActor));

    bool trigger_ok = false;
    if (static_cast<u8>(p->mFlag12a8) == 0u) {
        p->mFlag12a8 = 1;
        trigger_ok = triggerGrabEvent(p, 0x45u, 0x101cf724u, 0x101cf728u);
    } else {
        p->mFlags848 = static_cast<u32>(p->mFlags848) & 0xffffbfffu;
        p = reinterpret_cast<PlayerGrabUpActorView*>(detail::ptrOf(mActor));
        if (static_cast<u8>(p->mFlag12a9) == 0u && static_cast<u8>(p->mFlag12aa) != 0u) {
            if (void* grabbed = getGrabbedActor(p); grabbed != nullptr) {
                botw::GuestLocal<sead::SafeString> key(
                    sead::SafeString::fromGuestAddr(0x101cf7a4u));
                void* sub_obj = botw::abi::call<void*>(0x0339bf18u, grabbed, key.ptr());
                p = reinterpret_cast<PlayerGrabUpActorView*>(detail::ptrOf(mActor));
                botw::GuestLocal<GrabSubActionArgs> args;
                initGrabSubActionArgs(args.ptr(), p, float_val);
                if (sub_obj == nullptr) {
                    failGrabUp(this, p);
                } else {
                    const u32 ok = botw::abi::call<u32>(0x03170994u, sub_obj, p, args.ptr(), 1u);
                    p = reinterpret_cast<PlayerGrabUpActorView*>(detail::ptrOf(mActor));
                    if (ok == 0u) {
                        failGrabUp(this, p);
                    } else {
                        botw::abi::call<void>(0x029517e8u, p, grabbed, 0u);
                        reinterpret_cast<PlayerGrabUpActorView*>(detail::ptrOf(mActor))->mFlag12a9 =
                            1;
                    }
                }
            }
            p = reinterpret_cast<PlayerGrabUpActorView*>(detail::ptrOf(mActor));
        }
        if (botw::abi::call<void*>(0x0378af4cu, p) == nullptr)
            setFailed();
        trigger_ok =
            triggerGrabEvent(reinterpret_cast<PlayerGrabUpActorView*>(detail::ptrOf(mActor)), 0x45u,
                             0x101cf724u, 0x101cf728u);
    }

    if (trigger_ok) {
        void* grabbed = getGrabbedActor(detail::ptrOf(mActor));
        botw::GuestLocal<GrabHandleBuf> handle;
        handle->mB0 = 0;
        handle->mU4 = 0;
        botw::abi::call<void>(0x031f9dc0u, handle.ptr(), grabbed);
        handle->mB8 = 0;
        if (static_cast<u32>(handle->mU4) == 0u) {
            void* mgr = detail::ptrOf(*botw::global_ptr_at<gptr<void>, 0x1046ce48u>());
            botw::abi::call<void>(0x03172cc0u, mgr, handle.ptr());
        }
        if (static_cast<u32>(handle->mU4) == 0u) {
            failGrabUp(this, reinterpret_cast<PlayerGrabUpActorView*>(detail::ptrOf(mActor)));
        } else {
            p = reinterpret_cast<PlayerGrabUpActorView*>(detail::ptrOf(mActor));
            botw::GuestLocal<GrabSubActionArgs> args;
            initGrabSubActionArgs(args.ptr(), p, float_val);
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101cf7a4u));
            const u32 ok =
                botw::abi::call<u32>(0x030e7324u, handle.ptr(), key.ptr(), p, args.ptr(), 1u);
            p = reinterpret_cast<PlayerGrabUpActorView*>(detail::ptrOf(mActor));
            if (ok == 0u) {
                failGrabUp(this, p);
            } else if (static_cast<u8>(p->mFlag12aa) == 0u) {
                botw::GuestLocal<GrabHandleBuf> fwd_handle;
                fwd_handle->mB0 = 0;
                fwd_handle->mU4 = 0;
                fwd_handle->mB8 = 0;
                botw::abi::call<void>(0x030dffc0u, fwd_handle.ptr(), handle.ptr());
                botw::abi::call<void>(0x02af78b8u, fwd_handle.ptr(), detail::ptrOf(mActor), 0u);
                botw::abi::call<void>(0x031f9d70u, fwd_handle.ptr(), 2u);
            }
        }
        botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
    }

    p = reinterpret_cast<PlayerGrabUpActorView*>(detail::ptrOf(mActor));
    bool should_finish =
        botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(p->mCtrl394), 0u, 0u) != 0u;
    if (!should_finish) {
        p = reinterpret_cast<PlayerGrabUpActorView*>(detail::ptrOf(mActor));
        if (static_cast<f32>(p->mVal1ac4) > detail::readGlobal<f32>(0x101cf7a0u))
            should_finish = triggerGrabEvent(p, 2u, 0x101cf72cu, 0x101cf730u);
    }
    if (should_finish) {
        if (void* grabbed = getGrabbedActor(detail::ptrOf(mActor)); grabbed != nullptr)
            botw::abi::call<void>(0x02951a88u, grabbed);
        p = reinterpret_cast<PlayerGrabUpActorView*>(detail::ptrOf(mActor));
        if (p->mFlag901 != 0u && botw::abi::call<u32>(0x02d93df0u, p) == 0u)
            botw::abi::call<void>(0x02d941e8u, detail::ptrOf(mActor), static_cast<f32>(float_val));
        setFinished();
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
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
BOTW_EXPORT(0x02c922e8, &PlayerGrabUp::calc_);
BOTW_EXPORT(0x02c92818, &PlayerGrabUp::leave_);
BOTW_EXPORT(0x02c92af4, &PlayerGrabUp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c92c34, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c920fc, &constructActionWithPad<PlayerGrabUp, 0x101cf7c0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
