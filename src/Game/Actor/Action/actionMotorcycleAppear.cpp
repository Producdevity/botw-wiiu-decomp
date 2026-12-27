// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMotorcycleAppear.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::action {

bool MotorcycleAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048705cu, 0x10487060u, 0x1000f58cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000f57cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000f56cu>>(type);
}

bool MotorcycleAppear::init_(sead::Heap* heap) { return true; }

void MotorcycleAppear::loadParams_() {
    getStaticParam(&mHideFrames_s, "HideFrames");
    getStaticParam(&mModelWarpEffectFrames_s, "ModelWarpEffectFrames");
    getStaticParam(&mEndFrames_s, "EndFrames");
}

void MotorcycleAppear::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor), 0x1000f5d0u, 0x2u, 0x0u);
    auto* gval_1 = detail::readGlobalPtr(0x10486d90u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<f32>(this, 0x1c, 0.0f);
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486d94u));
        if (res_2 == 0) {
            detail::writeField<f32>(this, 0x1c, 0.0f);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<f32>(this, 0x1c, 0.0f);
            return;
        }
        botw::abi::call<void>(0x0209bd38u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x0209dcc0u, detail::ptrOf(mActor));
        detail::writeField<f32>(this, 0x1c, 0.0f);
        return;
    } else {
        detail::writeGlobal<u32>(0x10486d90u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486d94u, static_cast<u32>(0x1000f5bcu));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<f32>(this, 0x1c, 0.0f);
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486d94u));
        if (res_3 == 0) {
            detail::writeField<f32>(this, 0x1c, 0.0f);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<f32>(this, 0x1c, 0.0f);
            return;
        }
        botw::abi::call<void>(0x0209bd38u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x0209dcc0u, detail::ptrOf(mActor));
        detail::writeField<f32>(this, 0x1c, 0.0f);
        return;
    }
}

void MotorcycleAppear::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10486d90u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486d94u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x364,
                                static_cast<u32>((val_3 & 0xffffffdfu)));
        return;
    } else {
        detail::writeGlobal<u32>(0x10486d90u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486d94u, static_cast<u32>(0x1000f5bcu));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486d94u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x364,
                                static_cast<u32>((val_5 & 0xffffffdfu)));
        return;
    }
}

void MotorcycleAppear::calc_() {
    constexpr actor::RuntimeType kMotorcycleType{0x10486d90u, 0x10486d94u, 0x1000f5bcu};
    auto* motorcycle = actor::dynamicCast<actor::ActorView, kMotorcycleType>(detail::ptrOf(mActor));
    if (motorcycle == nullptr) {
        setFailed();
        return;
    }

    botw::abi::call<void>(0x0209bb5cu, motorcycle, 0.0f);
    detail::writeField<f32>(motorcycle, 0xa3c, 1.0f);
    botw::abi::call<void>(0x0209bb00u, motorcycle, 0.0f);
    botw::abi::call<void>(0x0209bbacu, motorcycle, 0.0f);

    const f32 counter = static_cast<f32>(mCounter);
    const f32 hide_frames = static_cast<f32>(*detail::ptrOf(mHideFrames_s));
    auto* actor = actor::actorView(mActor);
    if (counter < hide_frames) {
        actor->mFlags = static_cast<u32>(actor->mFlags) | 0x20u;
    } else {
        const f32 effect_frames = static_cast<f32>(*detail::ptrOf(mModelWarpEffectFrames_s));
        actor->mFlags = static_cast<u32>(actor->mFlags) & 0xffffffdfu;
        if (counter < hide_frames + effect_frames) {
            f32 fade = 1.0f - (counter - hide_frames) / effect_frames;
            if (fade < 0.0f) {
                fade = 0.0f;
            } else if (fade > 1.0f) {
                fade = 1.0f;
            }
            botw::abi::call<void>(0x037b13c8u, actor, fade);
        } else {
            botw::abi::call<void>(0x037b13c8u, actor, 0.0f);
            setFinished();
            return;
        }
    }

    if (!(counter < static_cast<f32>(*detail::ptrOf(mEndFrames_s)))) {
        setFinished();
    }
    botw::abi::call<void>(0x0379241cu, &mCounter, 1.0f);
}

BOTW_EXPORT(0x02082c1c, &MotorcycleAppear::enter_);
BOTW_EXPORT(0x02082cdc, &MotorcycleAppear::calc_);
BOTW_EXPORT(0x02082f48, &MotorcycleAppear::leave_);
BOTW_EXPORT(0x0208316c, &MotorcycleAppear::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02082bc0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02082c14, &MotorcycleAppear::init_);
BOTW_EXPORT(0x02082fe4, &MotorcycleAppear::loadParams_);

} // namespace uking::action
