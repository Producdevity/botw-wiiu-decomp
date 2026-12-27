// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRideHorse.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct RideHorseLinkHandle {
    u8 flag{};
    u8 pad0[3]{};
    be<u32> proc{};
    u8 extra{};
    u8 pad1[3]{};
};

struct RideHorseRawSafeString {
    be<u32> cstr{};
    be<u32> vtbl{};
};

} // namespace

bool RideHorse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a35cu, 0x1048a358u, 0x10096450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10096430u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10096420u>>(type);
}

bool RideHorse::init_(sead::Heap* heap) { return true; }

void RideHorse::loadParams_() {
    getStaticParam(&mJumpHeightOffset_s, "JumpHeightOffset");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mFarRotSpeed_s, "FarRotSpeed");
    getStaticParam(&mNearRotSpeed_s, "NearRotSpeed");
    getStaticParam(&mRideRotSpeed_s, "RideRotSpeed");
    getStaticParam(&mLoopASInterpolateTime_s, "LoopASInterpolateTime");
    getStaticParam(&mPredictedRidePosOffset_s, "PredictedRidePosOffset");
    getStaticParam(&mPreRideSklRootOffset_s, "PreRideSklRootOffset");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void RideHorse::calc_() {
    if (detail::vcallAt<u32>(this, 0xc, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0xc, 0x24) != 0u) {
        return;
    }

    void* actor_ctrl = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!actor_ctrl) {
        detail::setFailed(this);
        return;
    }

    void* target_link = detail::ptrOf(mTargetActor_d);
    botw::GuestLocal<RideHorseLinkHandle> link_handle{};
    if (detail::readField<s32>(target_link, 0x4) == -1) {
        botw::abi::call<void>(0x031f9dc0u, link_handle.ptr(), nullptr);
    } else {
        void* proc_mgr = detail::readPtr(target_link, 0x0);
        void* lock = botw::abi::call<void*>(0x0378d87cu, proc_mgr);
        void* found =
            botw::abi::call<void*>(0x0378d8dcu, proc_mgr, detail::readField<s32>(target_link, 0x4),
                                   detail::readField<u8>(target_link, 0x8));
        if (found) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x10096440u);
            }
            if (detail::vcallAt<u32>(found, 0xe8, 0xc, detail::globalPtr(0x10485cdcu)) == 0u)
                found = nullptr;
            botw::abi::call<void>(0x031f9dc0u, link_handle.ptr(), found);
        }
        if (lock)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    if (botw::abi::call<u32>(0x032eee7cu, link_handle.ptr()) == 0u) {
        detail::setFailed(this);
        botw::abi::call<void>(0x031f9d70u, link_handle.ptr(), 2u);
        return;
    }

    void* horse = botw::abi::call<void*>(0x030e13c4u, link_handle.ptr());
    botw::GuestLocal<detail::LocalStorage<0x20u>> seat_info{};
    botw::abi::call<void>(0x039886b4u, seat_info.ptr());

    void* seat_name = detail::globalPtr(0x10549fecu);
    if (horse)
        seat_name = botw::abi::call<void*>(0x0331d954u, detail::addOffset(horse, 0x100));
    detail::vcallAt<void>(seat_name, 0x4, 0x1c);

    botw::GuestLocal<RideHorseRawSafeString> name_str{};
    name_str->cstr = detail::readField<u32>(seat_name, 0x0);
    name_str->vtbl = 0x10263910u;
    botw::abi::call<void>(0x030e5d30u, link_handle.ptr(), seat_info.ptr(), name_str.ptr());

    botw::GuestLocal<detail::LocalStorage<0x30u>> mtx{};
    botw::abi::call<void>(0x0238b81cu, this, mtx.ptr(), link_handle.ptr(), seat_info.ptr());
    botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x38), detail::ptrOf(mActor));

    const u32 state = detail::readField<u32>(this, 0x34);
    if (state == 0u) {
        if (botw::abi::call<u32>(0x0238b264u, this, actor_ctrl, link_handle.ptr(), mtx.ptr()) != 0u)
            botw::abi::call<void>(0x0238b930u, this);
    } else if (state < 3u) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x110));
        botw::abi::call<void>(0x0238bb1cu, this, actor_ctrl, link_handle.ptr());
        if (botw::abi::call<u32>(0x0238bc18u, this, target_link) != 0u) {
            botw::abi::call<void>(0x0238be1cu, this, target_link, mtx.ptr());
            botw::abi::call<void>(0x0238c2e8u, this, actor_ctrl, link_handle.ptr());
        } else if (botw::abi::call<u32>(0x02c1b6c0u, detail::ptrOf(mActor), 0u) != 0u) {
            botw::abi::call<void>(0x0238c2ecu, this);
        } else if (horse && detail::readField<u8>(horse, 0x100) == 0u) {
            if (botw::abi::call<u32>(0x0238c314u, this, mtx.ptr()) != 0u) {
                botw::abi::call<void>(0x0238c37cu, this, target_link);
            } else {
                botw::GuestLocal<sead::Vector3f> vel{};
                botw::abi::call<void>(0x02b6659cu, vel.ptr(), detail::ptrOf(mActor));
                const f32 scale = detail::readGlobal<f32>(0x1009647cu);
                const f32 sx = static_cast<f32>(vel->x) * scale;
                const f32 sy = static_cast<f32>(vel->y) * scale;
                const f32 sz = static_cast<f32>(vel->z) * scale;
                void* actor = detail::ptrOf(mActor);
                const f32 dot = std::fmaf(sz, detail::readField<f32>(actor, 0x264),
                                          sx * detail::readField<f32>(actor, 0x25c) +
                                              sy * detail::readField<f32>(actor, 0x260));
                if (dot >= detail::readGlobal<f32>(0x10096414u))
                    botw::abi::call<void>(0x0238c410u, this);
            }
        } else {
            botw::abi::call<void>(0x0344bafcu, actor_ctrl);
        }
    } else if (state == 3u) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x110));
        botw::abi::call<void>(0x0238c438u, this, actor_ctrl, link_handle.ptr());
        if (botw::abi::call<u32>(0x0238bc18u, this, target_link) != 0u) {
            botw::abi::call<void>(0x0238be1cu, this, target_link, mtx.ptr());
            botw::abi::call<void>(0x0238c2e8u, this, actor_ctrl, link_handle.ptr());
        } else if (botw::abi::call<u32>(0x02c1b6c0u, detail::ptrOf(mActor), 0u) != 0u) {
            botw::abi::call<void>(0x0238c2ecu, this);
        } else if (!horse || detail::readField<u8>(horse, 0x100) != 0u) {
            botw::abi::call<void>(0x0344bafcu, actor_ctrl);
        } else if (botw::abi::call<u32>(0x0238c314u, this, mtx.ptr()) != 0u) {
            botw::abi::call<void>(0x0238c37cu, this, target_link);
        }
    } else if (state == 4u) {
        botw::abi::call<void>(0x0238c2e8u, this, actor_ctrl, link_handle.ptr());
        if (botw::abi::call<u32>(0x0238c4c8u, this) != 0u)
            botw::abi::call<void>(0x0238c4ccu, this);
    } else if (state == 5u) {
        botw::abi::call<void>(0x0238c4f4u, this, actor_ctrl, link_handle.ptr());
        if (botw::abi::call<u32>(0x0238c578u, this) != 0u) {
            detail::setFinished(this);
            mFlags.set(Flag_Changeable);
        }
    } else if (state == 6u) {
        botw::abi::call<void>(0x0238c5d8u, this, actor_ctrl, link_handle.ptr());
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u)
            detail::setFailed(this);
    }

    botw::abi::call<void>(0x039883bcu, seat_info.ptr(), 2u);
    botw::abi::call<void>(0x031f9d70u, link_handle.ptr(), 2u);
}

void RideHorse::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
        u32 res_3 = detail::vcallAt<u32>(this, 0xc, 0x2c);
        if (res_3 != 0) {
            return;
        }
        botw::abi::call<void>(0x0238cc60u, this);
        return;
    } else {
        botw::abi::call<void>(0x0344bafcu, res_1);
        botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
        u32 res_5 = detail::vcallAt<u32>(this, 0xc, 0x2c);
        if (res_5 != 0) {
            return;
        }
        botw::abi::call<void>(0x0238cc60u, this);
        return;
    }
}

BOTW_EXPORT(0x0238c67c, &RideHorse::calc_);
BOTW_EXPORT(0x0238cde4, &RideHorse::leave_);
BOTW_EXPORT(0x0238d3fc, &RideHorse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0238aff8, &RideHorse::init_);
BOTW_EXPORT(0x0238ce50, &RideHorse::loadParams_);

} // namespace uking::action
