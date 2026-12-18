// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeeDamaged.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

bool BeeDamaged::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104879c4u, 0x104879c0u, 0x10024f80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10024f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10024f60u>>(type);
}

bool BeeDamaged::init_(sead::Heap* heap) { return true; }

void BeeDamaged::calc_() {
    if (static_cast<s32>(*mTime_s) > 0) {
        botw::abi::call<void>(0x037924b4u, &mTimerCurrent);
        if (!(static_cast<f32>(mTimerCurrent) > 1.1920928955078125e-07f))
            detail::setFinished(this);
    }

    void* actor = detail::ptrOf(mActor);
    if (detail::readGlobal<u32>(0x104879bcu) == 0u) {
        detail::writeGlobal<u32>(0x104879bcu, 1u);
        detail::writeGlobal<u32>(0x104879c8u, 0x10024ff0u);
    }
    if (actor != nullptr &&
        detail::vcallAt<bool>(actor, 0xe8, 0x0c, detail::globalPtr(0x104879c8u))) {
        detail::writeField<u32>(actor, 0xf8c, 0u);
        detail::writeField<u32>(actor, 0xf90, 2u);
    }

    void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (!body)
        return;

    botw::GuestLocal<sead::Vector3f> impulse{};
    impulse->x = 0.0f;
    impulse->y = static_cast<f32>(*mAddYSpeed_s) * 30.0f;
    impulse->z = 0.0f;
    botw::abi::call<void>(0x0344ae90u, body, impulse.ptr());

    sead::Vector3f target_pos{};
    if (botw::abi::call<bool>(0x0294e318u, detail::ptrOf(mActor))) {
        const auto* p = botw::abi::call<const sead::Vector3f*>(0x0294e940u, detail::ptrOf(mActor));
        target_pos = *p;
    } else {
        target_pos = mHitPos;
    }

    void* cur_actor = detail::ptrOf(mActor);
    botw::GuestLocal<sead::Vector3f> dir{};
    dir->x = static_cast<f32>(target_pos.x) - detail::readField<f32>(cur_actor, 0x204);
    dir->y = 0.0f;
    dir->z = static_cast<f32>(target_pos.z) - detail::readField<f32>(cur_actor, 0x224);

    const f32 len_sq = std::fmaf(static_cast<f32>(dir->x), static_cast<f32>(dir->x),
                                 static_cast<f32>(dir->z) * static_cast<f32>(dir->z));
    if (len_sq > 0.0f) {
        const f32 inv = detail::rsqrtFast(len_sq);
        dir->x = static_cast<f32>(dir->x) * inv;
        dir->y = static_cast<f32>(dir->y) * inv;
        dir->z = static_cast<f32>(dir->z) * inv;
    }

    if (static_cast<f32>(dir->x) == 0.0f && static_cast<f32>(dir->z) == 0.0f) {
        botw::abi::call<void>(0x02b744a0u, body, 0.8999999761581421f);
        return;
    }

    botw::abi::call<void>(0x02b7f8a0u, mTurnCtrl, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b80f50u, mTurnCtrl, dir.ptr(), detail::globalPtr(0x10549de8u), 1u,
                          0.5235987901687622f);
    botw::abi::call<void>(0x02b81480u, mTurnCtrl, body);
}

void BeeDamaged::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mSubActorSpeed_s, "SubActorSpeed");
    getStaticParam(&mAddYSpeed_s, "AddYSpeed");
}

void BeeDamaged::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x104879bcu);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104879c8u));
        if (res_2 == 0) {
            botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
            return;
        }
        detail::writeField<u32>(detail::ptrOf(mActor), 0xf90, static_cast<u32>(0u));
        botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
        return;
    } else {
        detail::writeGlobal<u32>(0x104879bcu, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104879c8u, static_cast<u32>(0x10024ff0u));
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104879c8u));
        if (res_3 == 0) {
            botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
            return;
        }
        detail::writeField<u32>(detail::ptrOf(mActor), 0xf90, static_cast<u32>(0u));
        botw::abi::call<void>(0x02b611d8u, detail::ptrOf(mActor));
        return;
    }
}

BOTW_EXPORT(0x02114838, &BeeDamaged::calc_);
BOTW_EXPORT(0x02114af4, &BeeDamaged::leave_);
BOTW_EXPORT(0x02114eec, &BeeDamaged::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021142fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02114350, &BeeDamaged::init_);
BOTW_EXPORT(0x02114b90, &BeeDamaged::loadParams_);

} // namespace uking::action
