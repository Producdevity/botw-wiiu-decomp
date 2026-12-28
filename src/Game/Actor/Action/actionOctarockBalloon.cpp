// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOctarockBalloon.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionHorseAnimalHelpers.h"

namespace uking::action {

namespace {

constexpr f32 kEpsilon = 1.1920928955078125e-07f;

} // namespace

OctarockBalloon* OctarockBalloon::construct(OctarockBalloon* self, const InitArg* arg) {
    if (self == nullptr) {
        self = static_cast<OctarockBalloon*>(detail::allocObject(0xf8u));
        if (self == nullptr)
            return nullptr;
    }
    botw::abi::call<void>(0x02103a7cu, self, arg);
    detail::setVtable(self, 0x0cu, 0x10089028u);
    self->mTargetScale_s = nullptr;
    self->mStartSignTimer_s = nullptr;
    detail::writeGuestPtr(&self->mStartASName_s, 0x00, horse_detail::kNullCharAddr);
    detail::writeGuestPtr(&self->mStartASName_s, 0x04, horse_detail::kSafeStringVtblAddr);
    detail::writeGuestPtr(&self->mSignASName_s, 0x00, horse_detail::kNullCharAddr);
    detail::writeGuestPtr(&self->mSignASName_s, 0x04, horse_detail::kSafeStringVtblAddr);
    self->mTimerActor = detail::ptrOf(self->mActor);
    self->mTimerElapsed = 0.0f;
    self->mTimerUnusedA = 0.0f;
    self->mTimerUnusedB = 0.0f;
    self->mBaseScale = -1.0f;
    self->mBaseHalfExtents.x = 0.0f;
    self->mBaseHalfExtents.y = 0.0f;
    self->mBaseHalfExtents.z = 0.0f;
    self->mState = 0u;
    return self;
}

void OctarockBalloon::calc_() {
    botw::abi::call<void>(0x02103d8cu, this);
    if (static_cast<f32>(mTimerElapsed) > kEpsilon) {
        botw::abi::call<void>(0x03125264u, &mTimerActor);
    }

    void* actor = detail::ptrOf(mActor);
    const u32 state = static_cast<u32>(mState);
    if (state == 1u) {
        void* part = botw::abi::call<void*>(0x0233ea14u, this);
        void* as_ctrl = detail::readPtr(actor, 0x394);
        if (part != nullptr && as_ctrl != nullptr) {
            f32 scale = static_cast<f32>(*detail::ptrOf(mTargetScale_s));
            if (scale > 0.0f) {
                if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) == 0u) {
                    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_cur;
                    pmf_cur->delta = 0;
                    pmf_cur->index = -1;
                    pmf_cur->fn_or_vptr_off = 0x037162d8u;
                    const f32 cur_frame =
                        botw::abi::call<f32>(0x03712cfcu, as_ctrl, 0u, 0u, pmf_cur.ptr());

                    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_total;
                    pmf_total->delta = 0;
                    pmf_total->index = -1;
                    pmf_total->fn_or_vptr_off = 0x03715f50u;
                    const f32 total_frame =
                        botw::abi::call<f32>(0x03712cfcu, as_ctrl, 0u, 0u, pmf_total.ptr());

                    f32 t = cur_frame / total_frame;
                    const f32 target = static_cast<f32>(*detail::ptrOf(mTargetScale_s));
                    if (t < 0.0f) {
                        scale = std::fmaf(target - 1.0f, 0.0f, 1.0f);
                    } else {
                        if (t > 1.0f)
                            t = 1.0f;
                        scale = std::fmaf(target - 1.0f, t, 1.0f);
                    }
                }
                botw::GuestLocal<sead::Vector3f> scaled;
                scaled->x = static_cast<f32>(mBaseHalfExtents.x) * scale;
                scaled->y = static_cast<f32>(mBaseHalfExtents.y) * scale;
                scaled->z = static_cast<f32>(mBaseHalfExtents.z) * scale;
                botw::abi::call<void>(0x034aa758u, part, scaled.ptr());
                botw::abi::call<void>(0x034aa718u, part, static_cast<f32>(mBaseScale) * scale);
                detail::vcallAt<void>(part, 0x0c, 0x34);
            }
        }
    }

    if (state == 1u) {
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) == 0u)
            return;
        mState = 2u;
    } else if (state != 2u) {
        return;
    }

    if (static_cast<f32>(*detail::ptrOf(mStartSignTimer_s)) <= 0.0f)
        return;
    if (static_cast<f32>(mTimerElapsed) > kEpsilon)
        return;

    const u8 first = static_cast<u8>(mSignASName_s.cstr()[0]);
    if (first == horse_detail::nullByte())
        return;

    mSignASName_s.callAssureTermination();
    botw::abi::call<void>(0x037946f0u, this, mSignASName_s.cstr(), 0u, 0u, 0u, -1.0f);
    mState = 3u;
}

void OctarockBalloon::loadParams_() {
    botw::abi::call<void>(0x02103f64u, this); // uking::action::BalloonRopeBase::loadParams_
    getStaticParam(&mTargetScale_s, "TargetScale");
    getStaticParam(&mStartSignTimer_s, "StartSignTimer");
    getStaticParam(&mStartASName_s, "StartASName");
    getStaticParam(&mSignASName_s, "SignASName");
}

bool OctarockBalloon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f04u, 0x10489f08u, 0x10088f90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487868u, 0x10487864u, 0x10088f80u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048784cu, 0x10487850u, 0x10088f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10088f60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10088f50u>>(type);
}

bool OctarockBalloon::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02103bc8u, this, heap);
}
void OctarockBalloon::leave_() { botw::abi::tail_call<void>(0x02103f08u, this); }

BOTW_EXPORT(0x0233e854, &OctarockBalloon::construct);
BOTW_EXPORT(0x0233ea10, &OctarockBalloon::init_);
BOTW_EXPORT(0x0233f068, &OctarockBalloon::calc_);
BOTW_EXPORT(0x0233f308, &OctarockBalloon::leave_);
BOTW_EXPORT(0x0233f30c, &OctarockBalloon::loadParams_);

BOTW_EXPORT(0x0233e9bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02103b74u>);
BOTW_EXPORT(0x0233f66c, &OctarockBalloon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
