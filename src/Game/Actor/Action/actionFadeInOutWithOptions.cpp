// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFadeInOutWithOptions.h"

#include <array>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool FadeInOutWithOptions::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048860cu, 0x10488610u, 0x100458ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100458dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100458ccu>>(type);
}

bool FadeInOutWithOptions::init_(sead::Heap* heap) { return true; }

void FadeInOutWithOptions::calc_() {
    if (detail::readField<u8>(detail::ptrOf(mToggleHorseOptions_s), 0x0) != 0) {
        botw::abi::call<void>(0x021ce128u, this);
    }
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    void* actor = detail::ptrOf(mActor);
    void* model = detail::readPtr(actor, 0x330);
    if (!model) {
        setFailed();
        return;
    }

    const u32 state = mState;
    if (state == 1u) {
        if (!(static_cast<f32>(mCounter) < static_cast<f32>(mFadeStartFrame))) {
            mState = 2u;
        }
    } else if (state == 2u) {
        const s32 fade_type = detail::readField<s32>(detail::ptrOf(mFadeType_s), 0x0);
        f32 alpha = fade_type == 0 ? static_cast<f32>(mCounter) * static_cast<f32>(mFadeSpeed)
                                   : -std::fmaf(static_cast<f32>(mCounter),
                                                static_cast<f32>(mFadeSpeed), -1.0f);
        if (alpha < 0.0f) {
            alpha = 0.0f;
        } else if (alpha > 1.0f) {
            alpha = 1.0f;
        }
        mAlpha = alpha;
        botw::abi::call<void>(0x037b13acu, actor, alpha);
        botw::abi::call<void>(0x033ed6d4u, detail::readGlobalPtr(0x1046f37cu), model,
                              static_cast<f32>(mAlpha));
        if (!(static_cast<f32>(mCounter) < static_cast<f32>(mFadeFinishFrame))) {
            mState = 3u;
        }
    } else if (state == 3u) {
        if (detail::readField<s32>(detail::ptrOf(mFadeType_s), 0x0) == 0) {
            if (detail::readField<u8>(detail::ptrOf(mToggleAttention_s), 0x0) != 0) {
                botw::abi::call<void>(0x0339bd58u, actor);
            }
            if (detail::readField<u8>(detail::ptrOf(mToggleAwareness_s), 0x0) != 0) {
                botw::abi::call<void>(0x0317f638u, detail::readPtr(actor, 0x38c));
            }
        } else {
            detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) | 0x20u);
            botw::abi::call<void>(0x03986efcu, model, 0u, -1);
            if (detail::readField<u8>(detail::ptrOf(mToggleAttention_s), 0x0) != 0) {
                botw::abi::call<void>(0x0339bd70u, detail::ptrOf(mActor));
            }
            if (detail::readField<u8>(detail::ptrOf(mToggleAwareness_s), 0x0) != 0) {
                botw::abi::call<void>(0x0317be7cu, detail::readPtr(detail::ptrOf(mActor), 0x38c));
            }
            if (detail::readField<u8>(detail::ptrOf(mToggleEffects_s), 0x0) != 0) {
                botw::GuestLocal<be<u32>> flag(1u);
                botw::abi::call<void>(0x0382bd34u, detail::readPtr(detail::ptrOf(mActor), 0x398),
                                      flag.ptr());
            }
            if (detail::readField<u8>(detail::ptrOf(mToggleCollision_s), 0x0) != 0) {
                void* cur_actor = detail::ptrOf(mActor);
                void* key_obj = botw::abi::call<void*>(0x033a4318u);
                detail::vcallAt<void>(key_obj, 0x04, 0x1c);
                void* sub_a = botw::abi::call<void*>(0x037a7ef0u, cur_actor,
                                                     detail::readField<u32>(key_obj, 0x0));
                void* sub_b = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
                if (sub_a && sub_b) {
                    static constexpr std::array<u32, 5> kSeq = {{3u, 4u, 13u, 0u, 1u}};
                    botw::GuestLocal<std::array<be<u32>, 10>> vals;
                    for (u32 i = 0; i < 5u; ++i) {
                        (*vals)[i] = kSeq[i];
                        botw::abi::call<void>(0x034a9eacu, sub_a, &(*vals)[i]);
                    }
                    for (u32 i = 0; i < 5u; ++i) {
                        (*vals)[5u + i] = kSeq[i];
                        botw::abi::call<void>(0x0344ba94u, sub_b, &(*vals)[5u + i]);
                    }
                    botw::abi::call<void>(0x02c1a5fcu, detail::ptrOf(mActor));
                }
            }
        }
        setFinished();
    }

    mCounter = static_cast<f32>(mCounter) + 1.0f;
}

void FadeInOutWithOptions::loadParams_() {
    getStaticParam(&mFadeType_s, "FadeType");
    getStaticParam(&mFadeStartFrame_s, "FadeStartFrame");
    getStaticParam(&mFadeFinishFrame_s, "FadeFinishFrame");
    getStaticParam(&mToggleAttention_s, "ToggleAttention");
    getStaticParam(&mToggleAwareness_s, "ToggleAwareness");
    getStaticParam(&mToggleEffects_s, "ToggleEffects");
    getStaticParam(&mToggleCollision_s, "ToggleCollision");
    getStaticParam(&mToggleHorseOptions_s, "ToggleHorseOptions");
}

void FadeInOutWithOptions::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mFadeType_s), 0x0);
    if (val_1 != 0) {
        return;
    }
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mToggleHorseOptions_s), 0x0);
    if (val_2 == 0) {
        return;
    }
    botw::abi::tail_call<void>(0x021ce5f4u, this);
}

BOTW_EXPORT(0x021ce1b8, &FadeInOutWithOptions::calc_);
BOTW_EXPORT(0x021ce644, &FadeInOutWithOptions::leave_);
BOTW_EXPORT(0x021ce890, &FadeInOutWithOptions::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021cddec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021cde40, &FadeInOutWithOptions::init_);
BOTW_EXPORT(0x021ce668, &FadeInOutWithOptions::loadParams_);

} // namespace uking::action
