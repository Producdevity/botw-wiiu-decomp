// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyNoiseTarget.h"

#include <cstring>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

void resetNoiseTimer(ksys::act::ai::Ai* self) {
    const u32 min_time = fieldAt<be<u32>>(self, 0x58u);
    const u32 max_time = fieldAt<be<u32>>(self, 0x5cu);
    if (min_time == max_time) {
        fieldAt<be<f32>>(self, 0x54u) = static_cast<f32>(static_cast<s32>(min_time));
    } else {
        const u32 r = globalRandom()->getU32(max_time - min_time);
        fieldAt<be<f32>>(self, 0x54u) = static_cast<f32>(static_cast<s32>(r + min_time));
    }
}

void selectNoiseFallbackChild(ksys::act::ai::Ai* self) {
    if (botw::abi::call<u32>(0x025bf91cu, self) != 0u) {
        botw::abi::call<void>(0x025bfbb8u, self);
    } else if (botw::abi::call<u32>(0x025bfc88u, self) != 0u) {
        botw::abi::call<void>(0x025bfb10u, self);
    } else {
        botw::abi::call<void>(0x025bfd80u, self);
    }
}

} // namespace

bool EnemyNoiseTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd70u, 0x1048bd6cu, 0x100ed1ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ed1bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ed1acu>>(type);
}

bool EnemyNoiseTarget::init_(sead::Heap* heap) { return true; }

void EnemyNoiseTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x025bee94u, this);

    fieldAt<be<u32>>(this, 0x6cu) = botw::global_at<be<u32>, 0x100ed22cu>();
    const s32 lost_time = *rawPtr(mLostTime_s);
    fieldAt<be<s32>>(this, 0x58u) = lost_time;
    fieldAt<be<s32>>(this, 0x5cu) = lost_time;

    void* pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
    fieldAt<be<u32>>(this, 0x60u) = fieldAt<be<u32>>(pos, 0x0u);
    fieldAt<be<u32>>(this, 0x64u) = fieldAt<be<u32>>(pos, 0x4u);
    fieldAt<be<u32>>(this, 0x68u) = fieldAt<be<u32>>(pos, 0x8u);

    botw::abi::call<void>(0x0378da14u, &fieldAt<u8>(this, 0x7cu));

    if (!*rawPtr(mIsTrgChangeUnderWaterState_a)) {
        const void* actor = rawPtr(mActor);
        if (((fieldAt<be<u32>>(actor, 0x364u) >> 25u) & 1u) == 0u &&
            ((fieldAt<be<u32>>(actor, 0x364u) >> 24u) & 1u) == 0u) {
            botw::abi::call<void>(0x025bfe28u, this);
            return;
        }
    }

    if (botw::abi::call<u32>(0x025beed0u, this) != 0u) {
        botw::abi::call<void>(0x025bef2cu, this);
        return;
    }

    if (botw::abi::call<u32>(0x025beffcu, this) != 0u &&
        botw::abi::call<u32>(0x025bf10cu, this) != 0u) {
        botw::GuestLocal<LocalStorage<12u>> handle;
        botw::abi::call<void>(0x0378dca0u, handle.ptr());
        if (botw::abi::call<u32>(0x025bf170u, this, handle.ptr()) != 0u &&
            botw::abi::call<u32>(0x025bf414u, this, handle.ptr()) != 0u) {
            botw::abi::call<void>(0x0378dc60u, &fieldAt<u8>(this, 0x7cu), handle.ptr());
            botw::abi::call<void>(0x025bf480u, this);
            botw::abi::call<void>(0x0378da14u, handle.ptr());
            return;
        }
        if (botw::abi::call<u32>(0x025bf594u, this) != 0u &&
            botw::abi::call<u32>(0x025bf414u, this, &fieldAt<u8>(this, 0x7cu)) != 0u) {
            botw::abi::call<void>(0x025bf480u, this);
            botw::abi::call<void>(0x0378da14u, handle.ptr());
            return;
        }
        botw::abi::call<void>(0x0378da14u, handle.ptr());
    }

    const u32 min_time = fieldAt<be<u32>>(this, 0x58u);
    const u32 max_time = fieldAt<be<u32>>(this, 0x5cu);
    if (min_time == max_time) {
        fieldAt<be<f32>>(this, 0x54u) = static_cast<f32>(static_cast<s32>(min_time));
    } else {
        const u32 r = globalRandom()->getU32(max_time - min_time);
        fieldAt<be<f32>>(this, 0x54u) = static_cast<f32>(static_cast<s32>(r + min_time));
    }

    if (botw::abi::call<u32>(0x025bf91cu, this) != 0u) {
        botw::abi::call<void>(0x025bfbb8u, this);
        return;
    }

    if (botw::abi::call<u32>(0x025bfc88u, this) == 0u) {
        botw::abi::call<void>(0x025bfd80u, this);
        return;
    }
    botw::abi::call<void>(0x025bfb10u, this);
}

void EnemyNoiseTarget::calc_() {
    if (botw::abi::call<u32>(0x025c01c0u, this) != 0u) {
        botw::abi::call<void>(0x0379241cu, &fieldAt<be<f32>>(this, 0x54u),
                              static_cast<f32>(botw::global_at<be<f32>, 0x100ed2ecu>()));
    } else {
        resetNoiseTimer(this);
        void* pos = botw::abi::call<void*>(0x0294e940u, rawPtr(mActor));
        fieldAt<be<u32>>(this, 0x60u) = fieldAt<be<u32>>(pos, 0x0u);
        fieldAt<be<u32>>(this, 0x64u) = fieldAt<be<u32>>(pos, 0x4u);
        fieldAt<be<u32>>(this, 0x68u) = fieldAt<be<u32>>(pos, 0x8u);
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x100ed32cu>(""))) {
        const f32 dist_sq =
            botw::abi::call<f32>(0x03c6fcc8u, &fieldAt<u8>(this, 0x60u), &fieldAt<u8>(this, 0x70u));
        const f32 max_dist = *rawPtr(mUnReachableToRepathDist_s);
        if (dist_sq > max_dist * max_dist) {
            botw::abi::call<void>(0x025c0210u, this);
            botw::abi::call<void>(0x025c0264u, this);
            fieldAt<u8>(this, 0x88u) = 1u;
        }
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    const f32 zero = botw::global_at<be<f32>, 0x100ed22cu>();
    bool run_epilogue = true;

    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        const bool is_move_child = aiIsCurrentChildRaw(this, rodataStr<0x100ed2f0u>("")) ||
                                   aiIsCurrentChildRaw(this, rodataStr<0x100ed2f8u>(""));
        if (is_move_child) {
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x54u)) > zero)) {
                setFailed();
            } else if (aiIsChildFailed(child)) {
                botw::abi::call<void>(0x025bef2cu, this);
            } else {
                botw::abi::call<void>(0x025bfb10u, this);
            }
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x100ed308u>(""))) {
            if (botw::abi::call<u32>(0x025beed0u, this) != 0u) {
                botw::abi::call<void>(0x025bef2cu, this);
            } else if (botw::abi::call<u32>(0x025beffcu, this) != 0u &&
                       botw::abi::call<u32>(0x025bf10cu, this) != 0u &&
                       botw::abi::call<u32>(0x025bf594u, this) != 0u) {
                botw::abi::call<void>(0x025bf480u, this);
            } else {
                selectNoiseFallbackChild(this);
            }
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x100ed314u>(""))) {
            if (aiIsChildFinished(child)) {
                resetNoiseTimer(this);
                if (botw::abi::call<u32>(0x025beed0u, this) != 0u) {
                    botw::abi::call<void>(0x025bef2cu, this);
                } else {
                    selectNoiseFallbackChild(this);
                }
            } else if (botw::abi::call<u32>(0x025bf594u, this) != 0u) {
                botw::abi::call<void>(0x025bf480u, this);
            } else {
                resetNoiseTimer(this);
                if (botw::abi::call<u32>(0x025beed0u, this) != 0u) {
                    botw::abi::call<void>(0x025bef2cu, this);
                } else {
                    selectNoiseFallbackChild(this);
                }
            }
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x100ed300u>(""))) {
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x54u)) > zero)) {
                setFailed();
            } else if (botw::abi::call<u32>(0x025beed0u, this) != 0u) {
                botw::abi::call<void>(0x025bef2cu, this);
            } else {
                botw::abi::call<void>(0x025bfd80u, this);
            }
        } else {
            setFinished();
        }
    } else if (aiIsChildChangeable(child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x100ed32cu>(""))) {
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x54u)) > zero)) {
                setFailed();
            } else if (fieldAt<u8>(this, 0x88u) != 0u) {
                f32 check_dist = zero;
                void* sub = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
                if (sub != nullptr) {
                    check_dist = static_cast<f32>(fieldAt<be<f32>>(sub, 0x25cu)) *
                                 static_cast<f32>(fieldAt<be<f32>>(sub, 0x260u));
                }
                if (botw::abi::call<u32>(0x02b64e60u, rawPtr(mActor), &fieldAt<u8>(this, 0x60u), 0u,
                                         0xffffffffu, check_dist) != 0u ||
                    botw::abi::call<u32>(0x025c0264u, this) != 0u) {
                    botw::abi::call<void>(0x025bfd80u, this);
                }
            }
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x100ed300u>(""))) {
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x54u)) > zero)) {
                setFailed();
            } else if (botw::abi::call<u32>(0x025beed0u, this) != 0u) {
                botw::abi::call<void>(0x025bef2cu, this);
            } else if (botw::abi::call<u32>(0x025bf91cu, this) != 0u) {
                botw::abi::call<void>(0x025bfbb8u, this);
            } else if (botw::abi::call<u32>(0x025bfc88u, this) != 0u) {
                if (botw::abi::call<u32>(0x025beffcu, this) != 0u &&
                    botw::abi::call<u32>(0x025bf10cu, this) != 0u &&
                    botw::abi::call<u32>(0x025bf594u, this) != 0u) {
                    botw::abi::call<void>(0x025bf480u, this);
                    run_epilogue = false;
                }
            } else {
                botw::abi::call<void>(0x025bfd80u, this);
            }
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x100ed2f0u>("")) ||
                   aiIsCurrentChildRaw(this, rodataStr<0x100ed2f8u>(""))) {
            if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0x54u)) > zero)) {
                setFailed();
            } else if (botw::abi::call<u32>(0x025beffcu, this) != 0u &&
                       botw::abi::call<u32>(0x025bf10cu, this) != 0u &&
                       botw::abi::call<u32>(0x025bf594u, this) != 0u) {
                botw::abi::call<void>(0x025bf480u, this);
                run_epilogue = false;
            }
        } else if (aiIsCurrentChildRaw(this, rodataStr<0x100ed314u>(""))) {
            if (botw::abi::call<u32>(0x025bf10cu, this) == 0u ||
                botw::abi::call<u32>(0x0378da88u, &fieldAt<u8>(this, 0x7cu)) == 0u) {
                if (botw::abi::call<u32>(0x025bf594u, this) != 0u) {
                    void* target_actor =
                        botw::abi::call<void*>(0x0378de50u, &fieldAt<u8>(this, 0x7cu), 0u, 0u);
                    if (botw::global_at<be<u32>, 0x10485cd8u>() == 0u) {
                        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100ed1dcu;
                    }
                    if (target_actor != nullptr &&
                        virtualCall<u32>(target_actor, 0xe8u, 0u,
                                         botw::global_ptr_at<u8, 0x10485cdcu>()) == 0u) {
                        target_actor = nullptr;
                    }
                    botw::GuestLocal<sead::SafeString> target_key(rodataStr<0x100ed33cu>(""));
                    botw::GuestLocal<ksys::act::ai::GhsPmf> acquire_setter{};
                    acquire_setter->delta = 0;
                    acquire_setter->index = -1;
                    acquire_setter->fn_or_vptr_off = 0x030ec370u;
                    child->setDynamicParamImpl<0x025c1750u>(target_actor, target_key.ptr(),
                                                            acquire_setter.ptr());
                } else {
                    resetNoiseTimer(this);
                    if (botw::abi::call<u32>(0x025beed0u, this) != 0u) {
                        botw::abi::call<void>(0x025bef2cu, this);
                    } else {
                        selectNoiseFallbackChild(this);
                    }
                }
            }
        }
    }

    if (!run_epilogue)
        return;

    botw::GuestLocal<sead::SafeString> pos_key(rodataStr<0x100ed320u>(""));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pos_setter{};
    pos_setter->delta = 0;
    pos_setter->index = -1;
    pos_setter->fn_or_vptr_off = 0x025c1444u;
    child->setDynamicParamImpl<0x025c1604u>(&fieldAt<u8>(this, 0x60u), pos_key.ptr(),
                                            pos_setter.ptr());
}

void EnemyNoiseTarget::loadParams_() {
    getStaticParam(&mLostTime_s, "LostTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRerouteTimeMin_s, "RerouteTimeMin");
    getStaticParam(&mRerouteTimeMax_s, "RerouteTimeMax");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mShieldIdx_s, "ShieldIdx");
    getStaticParam(&mSearchShieldDist_s, "SearchShieldDist");
    getStaticParam(&mNoShieldSearchDist_s, "NoShieldSearchDist");
    getStaticParam(&mUnReachableToRepathDist_s, "UnReachableToRepathDist");
    getStaticParam(&mNoShieldEquipWpIdx_s, "NoShieldEquipWpIdx");
    getStaticParam(&mTooFarPathDist_s, "TooFarPathDist");
    getAITreeVariable(&mIsTrgChangeUnderWaterState_a, "IsTrgChangeUnderWaterState");
}

void EnemyNoiseTarget::leave_() { botw::abi::call<void>(0x025bee94u, this); }

BOTW_EXPORT(0x025c18e4, &EnemyNoiseTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025bee8c, &EnemyNoiseTarget::init_);
BOTW_EXPORT(0x025bfed0, &EnemyNoiseTarget::enter_);
BOTW_EXPORT(0x025c0654, &EnemyNoiseTarget::calc_);
BOTW_EXPORT(0x025c1038, &EnemyNoiseTarget::loadParams_);

BOTW_EXPORT(0x025c1034, &EnemyNoiseTarget::leave_);

} // namespace uking::ai
