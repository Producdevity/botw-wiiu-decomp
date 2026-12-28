// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalCommon.h"
#include "Game/Actor/AI/aiGolemReaction.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

GolemReaction* GolemReaction::construct(GolemReaction* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<GolemReaction*>(kOperatorNew, 0xb4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10103178u);

    fieldAt<be<u32>>(self, 0x20u) = 0u;
    fieldAt<be<u32>>(self, 0x24u) = 0u;
    fieldAt<be<u32>>(self, 0x28u) = 0u;
    for (u32 off = 0x2cu; off <= 0x84u; off += 8u) {
        fieldAt<be<u32>>(self, off) = 0x10263a00u;
        fieldAt<be<u32>>(self, off + 4u) = 0x10263910u;
    }

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x8cu) = 0u;
    fieldAt<u8>(self, 0x94u) = 1u;
    fieldAt<be<u32>>(self, 0x90u) = 0u;

    const u32 val_2f7c = static_cast<u32>(botw::global_at<be<u32>, 0x10102f7cu>());
    fieldAt<be<u32>>(self, 0x98u) = actor_raw;
    fieldAt<be<u32>>(self, 0x9cu) = val_2f7c;
    fieldAt<be<u32>>(self, 0xa0u) = val_2f7c;
    fieldAt<be<u32>>(self, 0xa4u) = val_2f7c;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xa8u);
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool GolemReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c290u, 0x1048c294u, 0x10102ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10102ed4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10102ec4u>>(type);
}

bool GolemReaction::init_(sead::Heap* heap) { return true; }

void GolemReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    fieldAt<u8>(this, 0x94u) = 1u;
    const f32 val_2f7c = static_cast<f32>(botw::global_at<be<f32>, 0x10102f7cu>());
    const f32 val_2fa8 = static_cast<f32>(botw::global_at<be<f32>, 0x10102fa8u>());
    fieldAt<be<f32>>(this, 0xa0u) = val_2f7c;
    fieldAt<be<f32>>(this, 0x9cu) = val_2f7c;
    fieldAt<be<f32>>(this, 0xa4u) = val_2fa8;

    auto* actor = rawPtr(mActor);
    fieldAt<be<u32>>(actor, 0x364u) =
        static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) | 0x80000000u;

    f32 climbed_time = static_cast<f32>(*rawPtr(mGolemClimbedTime_a));
    if (climbed_time > val_2f7c) {
        const s32 diff = static_cast<s32>(*rawPtr(mClimbLimitTime_s)) -
                         static_cast<s32>(*rawPtr(mClampRestClimbTime_s));
        const f32 min_time = static_cast<f32>(static_cast<f64>(diff));
        if (climbed_time < min_time)
            climbed_time = min_time;
        *rawPtr(mGolemClimbedTime_a) = climbed_time;
    }

    if (const auto* hp = virtualCall<const be<s32>*>(actor, 0xe8u, 86u);
        hp != nullptr && static_cast<s32>(*hp) <= 0) {
        botw::abi::call<void>(0x0265e848u, this);
        return;
    }

    if (botw::abi::call<u32>(0x0265e868u, this) != 0u) {
        if (botw::abi::call<u32>(0x0265e880u, this) != 0u) {
            botw::GuestLocal<u8> flag_right(0u);
            botw::GuestLocal<u8> flag_left(0u);
            botw::abi::call<void>(0x0265e8e8u, this, flag_right.ptr(), flag_left.ptr());
            if (*flag_left != 0u) {
                botw::GuestLocal<sead::SafeString> key_l(
                    sead::SafeString::fromGuestAddr(0x10102ec0u));
                botw::abi::call<void>(0x0265ea68u, this, &mBodyArmLName1_s, &mBodyArmLName2_s,
                                      key_l.ptr(), &mLeftArmTgtBodyName_s, &mChmArmLName_s,
                                      &mArmLMaterialName_s, &mBreakArmLXLinkKey_s);
            }
            if (*flag_right != 0u) {
                botw::GuestLocal<sead::SafeString> key_r(
                    sead::SafeString::fromGuestAddr(0x10102ec1u));
                botw::abi::call<void>(0x0265ea68u, this, &mBodyArmRName1_s, &mBodyArmRName2_s,
                                      key_r.ptr(), &mRightArmTgtBodyName_s, &mChmArmRName_s,
                                      &mArmRMaterialName_s, &mBreakArmRXLinkKey_s);
            }
        }
        botw::abi::call<void>(0x0265ed34u, this);
        return;
    }

    auto* comp = virtualCall<void*>(actor, 0xe8u, 126u);
    using CompType = sead::RuntimeTypeInfo::TypeNode<0x10486254u, 0x10486510u, 0x10102f24u>;
    if (dynamicCast<CompType>(comp, 0x1cu) != nullptr) {
        if (botw::abi::call<u32>(0x0265eff0u, this) != 0u)
            return;
        if (botw::abi::call<u32>(0x0265f0acu, this) != 0u ||
            (botw::abi::call<u32>(0x0265f154u, this) == 0u &&
             botw::abi::call<u32>(0x0265f254u, this) == 0u)) {
            botw::abi::call<void>(0x0265f144u, this);
            return;
        }
    }
    botw::abi::call<void>(0x0265f1ccu, this);
}

void GolemReaction::calc_() {
    if (detail::readField<f32>(this, 0x9c) > detail::readGlobal<f32>(0x10102f9cu))
        botw::abi::call<void>(0x03125264u, detail::fieldPtr(this, 0x98));

    auto* const child = vcallGetCurrentChild();
    if (virtualCall<u32>(child, 0x0Cu, 4u) != 0u || virtualCall<u32>(child, 0x0Cu, 3u) != 0u) {
        botw::GuestLocal<sead::SafeString> key_ffc(sead::SafeString::fromGuestAddr(0x10102ffcu));
        if (botw::abi::call<s32>(0x037b82e8u, this, key_ffc.ptr()) != 0) {
            botw::abi::call<void>(0x0294ba9cu, rawPtr(mActor), 0u);
            return;
        }
        const s32 climb_limit = detail::readField<s32>(detail::ptrOf(mClimbLimitTime_s), 0);
        const f32 climb_limit_f = static_cast<f32>(static_cast<f64>(climb_limit));
        if (climb_limit_f > detail::readField<f32>(detail::ptrOf(mGolemClimbedTime_a), 0)) {
            setRootAiFlag(0u);
            setFinished();
            return;
        }
        botw::abi::call<void>(0x0265f62cu, this);
    }

    if (detail::readField<u8>(this, 0x94) != 0u) {
        detail::writeField<u8>(this, 0x94, 0u);
    } else if (botw::abi::call<s32>(0x0265f63cu, this) != 0) {
        botw::GuestLocal<sead::SafeString> key_ffc(sead::SafeString::fromGuestAddr(0x10102ffcu));
        if (botw::abi::call<s32>(0x037b82e8u, this, key_ffc.ptr()) == 0) {
            if (botw::abi::call<s32>(0x0265e868u, this) != 0) {
                if (botw::abi::call<s32>(0x0265e880u, this) != 0) {
                    botw::GuestLocal<u8> flag_right(0u);
                    botw::GuestLocal<u8> flag_left(0u);
                    botw::abi::call<void>(0x0265e8e8u, this, flag_right.ptr(), flag_left.ptr());
                    if (*flag_left != 0u) {
                        botw::GuestLocal<sead::SafeString> key_l(
                            sead::SafeString::fromGuestAddr(0x10102ec0u));
                        botw::abi::call<void>(0x0265ea68u, this, &mBodyArmLName1_s,
                                              &mBodyArmLName2_s, key_l.ptr(),
                                              &mLeftArmTgtBodyName_s, &mChmArmLName_s,
                                              &mArmLMaterialName_s, &mBreakArmLXLinkKey_s);
                    }
                    if (*flag_right != 0u) {
                        botw::GuestLocal<sead::SafeString> key_r(
                            sead::SafeString::fromGuestAddr(0x10102ec1u));
                        botw::abi::call<void>(0x0265ea68u, this, &mBodyArmRName1_s,
                                              &mBodyArmRName2_s, key_r.ptr(),
                                              &mRightArmTgtBodyName_s, &mChmArmRName_s,
                                              &mArmRMaterialName_s, &mBreakArmRXLinkKey_s);
                    }
                }
            } else {
                botw::GuestLocal<sead::SafeString> key_3014(
                    sead::SafeString::fromGuestAddr(0x10103014u));
                const s32 is_3014 = botw::abi::call<s32>(0x037b82e8u, this, key_3014.ptr());
                const s32 res_f154 = botw::abi::call<s32>(0x0265f154u, this);

                if (is_3014 != 0) {
                    const s32 res_e880 = botw::abi::call<s32>(0x0265e880u, this);
                    const s32 res_f254 = botw::abi::call<s32>(0x0265f254u, this);
                    const s32 res_f0ac = botw::abi::call<s32>(0x0265f0acu, this);

                    if (res_e880 == 0) {
                        if (res_f154 != 0 || (res_f0ac == 0 && res_f254 != 0))
                            botw::abi::call<void>(0x0265f1ccu, this);
                    } else if (botw::abi::call<s32>(0x0265ede0u, this) != 0) {
                        botw::GuestLocal<u8> flag_right(0u);
                        botw::GuestLocal<u8> flag_left(0u);
                        botw::abi::call<void>(0x0265e8e8u, this, flag_right.ptr(), flag_left.ptr());
                        if (*flag_right != 0u)
                            botw::abi::call<void>(0x0265ee88u, this);
                        else if (*flag_left != 0u)
                            botw::abi::call<void>(0x0265ef3cu, this);
                        else
                            botw::abi::call<void>(0x0265f1ccu, this);
                    }
                } else {
                    const s32 res_f254 = botw::abi::call<s32>(0x0265f254u, this);
                    const s32 res_e880 = botw::abi::call<s32>(0x0265e880u, this);
                    const s32 res_f0ac = botw::abi::call<s32>(0x0265f0acu, this);

                    if (res_e880 == 0) {
                        bool do_bomb = false;
                        if (res_f0ac != 0) {
                            botw::GuestLocal<sead::SafeString> key_3004(
                                sead::SafeString::fromGuestAddr(0x10103004u));
                            if (botw::abi::call<s32>(0x037b82e8u, this, key_3004.ptr()) != 0)
                                do_bomb = true;
                        }
                        if (do_bomb) {
                            const s32 climb_limit =
                                detail::readField<s32>(detail::ptrOf(mClimbLimitTime_s), 0);
                            const f32 climb_limit_f =
                                static_cast<f32>(static_cast<f64>(climb_limit));
                            if (climb_limit_f >
                                detail::readField<f32>(detail::ptrOf(mGolemClimbedTime_a), 0))
                                botw::abi::call<void>(0x0265f144u, this);
                            else
                                botw::abi::call<void>(0x0265f62cu, this);
                        } else if (res_f154 != 0) {
                            botw::abi::call<void>(0x0265f1ccu, this);
                        } else if (res_f254 != 0) {
                            botw::GuestLocal<sead::SafeString> key_3024(
                                sead::SafeString::fromGuestAddr(0x10103024u));
                            if (botw::abi::call<s32>(0x037b82e8u, this, key_3024.ptr()) != 1)
                                botw::abi::call<void>(0x0265f1ccu, this);
                        }
                    } else if (botw::abi::call<s32>(0x0265ede0u, this) != 0) {
                        botw::GuestLocal<u8> flag_right(0u);
                        botw::GuestLocal<u8> flag_left(0u);
                        botw::abi::call<void>(0x0265e8e8u, this, flag_right.ptr(), flag_left.ptr());
                        if (*flag_right != 0u)
                            botw::abi::call<void>(0x0265ee88u, this);
                        else if (*flag_left != 0u)
                            botw::abi::call<void>(0x0265ef3cu, this);
                        else if (res_f254 != 0)
                            botw::abi::call<void>(0x0265f1ccu, this);
                    }
                }
            }
        }
    }

    const auto* hp = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86u);
    if (hp != nullptr && static_cast<s32>(*hp) <= 0) {
        botw::GuestLocal<sead::SafeString> key_ffc(sead::SafeString::fromGuestAddr(0x10102ffcu));
        if (botw::abi::call<s32>(0x037b82e8u, this, key_ffc.ptr()) == 0)
            botw::abi::call<void>(0x0265e848u, this);
    }
}

void GolemReaction::loadParams_() {
    getStaticParam(&mClimbLimitTime_s, "ClimbLimitTime");
    getStaticParam(&mClampRestClimbTime_s, "ClampRestClimbTime");
    getStaticParam(&mIgnoreBombTime_s, "IgnoreBombTime");
    getStaticParam(&mRightArmTgtBodyName_s, "RightArmTgtBodyName");
    getStaticParam(&mLeftArmTgtBodyName_s, "LeftArmTgtBodyName");
    getStaticParam(&mBreakArmLXLinkKey_s, "BreakArmLXLinkKey");
    getStaticParam(&mBodyArmLName1_s, "BodyArmLName1");
    getStaticParam(&mBodyArmLName2_s, "BodyArmLName2");
    getStaticParam(&mChmArmLName_s, "ChmArmLName");
    getStaticParam(&mArmLMaterialName_s, "ArmLMaterialName");
    getStaticParam(&mBreakArmRXLinkKey_s, "BreakArmRXLinkKey");
    getStaticParam(&mBodyArmRName1_s, "BodyArmRName1");
    getStaticParam(&mBodyArmRName2_s, "BodyArmRName2");
    getStaticParam(&mChmArmRName_s, "ChmArmRName");
    getStaticParam(&mArmRMaterialName_s, "ArmRMaterialName");
    getAITreeVariable(&mGolemClimbedTime_a, "GolemClimbedTime");
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

BOTW_EXPORT(0x0265e570, &GolemReaction::construct);
BOTW_EXPORT(0x026601b8, &GolemReaction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0265e840, &GolemReaction::init_);
BOTW_EXPORT(0x0265f368, &GolemReaction::enter_);
BOTW_EXPORT(0x0265f6a4, &GolemReaction::calc_);
BOTW_EXPORT(0x0265fc90, &GolemReaction::loadParams_);

} // namespace uking::ai
