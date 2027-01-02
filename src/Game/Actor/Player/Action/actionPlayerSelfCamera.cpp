// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSelfCamera.h"

#include <array>
#include <cmath>

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Player/Action/playerActorView.h"

namespace uking::action {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kEmptyCharAddr = 0x10263a00u;
constexpr u32 kEmptyStrAddr = 0x101d6fe4u;
constexpr u32 kSelfCameraPauseStrAddr = 0x101d6fe8u;
constexpr u32 kWeaponBowStrAddr = 0x101d6ff8u;
constexpr u32 kWeaponRttiVtblAddr = 0x101d6f80u;
constexpr u32 kWeaponRttiGuardAddr = 0x10486440u;
constexpr u32 kWeaponRttiInfoAddr = 0x104864a4u;
constexpr u32 kTurnScaleAddr = 0x1058039cu;
constexpr u32 kAsEventKeyAddr = 0x101d6f28u;

constexpr u32 kFaceTargetAngleAddr = 0x02d4db2cu;
constexpr u32 kWrapAngleSignedAddr = 0x037cd5acu;
constexpr u32 kSetAsFloatParamAddr = 0x03713060u;
constexpr u32 kGetAsFloatParamAddr = 0x03712f44u;
constexpr u32 kSetAsStringParamAddr = 0x0370ee34u;
constexpr u32 kGetAsStringAddr = 0x0370e458u;
constexpr u32 kIsAsFinishedAddr = 0x0370e3bcu;
constexpr u32 kCheckAsStateAddr = 0x03712d8cu;
constexpr u32 kClearHeldEquipAddr = 0x02d97c40u;
constexpr u32 kIsButtonHeldAddr = 0x02de4280u;
constexpr u32 kHasRightWeaponAddr = 0x02da2328u;
constexpr u32 kHasBowAddr = 0x02d89c14u;
constexpr u32 kShowEquipSlotAddr = 0x02d9b938u;
constexpr u32 kGetRightEquipIndexAddr = 0x02da588cu;
constexpr u32 kGetEquipActorAddr = 0x033bccd8u;
constexpr u32 kGetWeaponAsNameAddr = 0x03798bf0u;
constexpr u32 kResetPausePoseAddr = 0x02cca05cu;
constexpr u32 kRequestAsAddr = 0x02d4ad40u;
constexpr u32 kUpdateCameraPoseAAddr = 0x02d96720u;
constexpr u32 kUpdateCameraPoseBAddr = 0x02d97270u;
constexpr u32 kShouldEndCameraAddr = 0x02d95cc8u;
constexpr u32 kGetPlayerModeNameAddr = 0x02d331b4u;
constexpr u32 kUpdateSwimCameraAddr = 0x02d8ba7cu;
constexpr u32 kUpdateCameraTailAddr = 0x02d6b514u;

bool safeStringsEqual(const sead::SafeString& lhs, const sead::SafeString& rhs) {
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    const u32 lhs_raw = lhs.mStringTop.raw();
    rhs.callAssureTermination();
    const u32 rhs_raw = rhs.mStringTop.raw();
    if (lhs_raw == rhs_raw)
        return true;
    const u8 nul = *botw::guest_to_host<u8>(kEmptyCharAddr);
    const u8* lhs_ptr = botw::guest_to_host<u8>(lhs_raw);
    const u8* rhs_ptr = botw::guest_to_host<u8>(rhs_raw);
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        if (lhs_ptr[i] != rhs_ptr[i])
            return false;
        if (lhs_ptr[i] == nul)
            return true;
    }
    return false;
}

bool safeStringsEqualGuest(const sead::SafeString& lhs, u32 rhs_addr) {
    botw::GuestLocal<sead::SafeString> rhs(sead::SafeString::fromGuestAddr(rhs_addr));
    return safeStringsEqual(lhs, *rhs);
}

void setAsWeaponName(void* actor, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> str(sead::SafeString::fromGuestAddr(str_addr));
    botw::abi::call<void>(kSetAsStringParamAddr, detail::readPtr(actor, 0x394), 44u, str.ptr(), 0u);
}

void clearWeaponPose(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(kClearHeldEquipAddr, detail::ptrOf(self->mActor), 0u, 0u);
    setAsWeaponName(detail::ptrOf(self->mActor), kEmptyStrAddr);
}

void applyRightHandWeaponPose(ksys::act::ai::ActionBase* self, bool clear_if_unheld) {
    void* actor = detail::ptrOf(self->mActor);
    if (botw::abi::call<u32>(kIsButtonHeldAddr, detail::readPtr(actor, 0x1298), 13u) != 0u &&
        botw::abi::call<u32>(kHasRightWeaponAddr, detail::ptrOf(self->mActor)) != 0u) {
        botw::abi::call<void>(kShowEquipSlotAddr, detail::ptrOf(self->mActor), 1u);
        void* equip_actor_owner = detail::ptrOf(self->mActor);
        const u32 slot = botw::abi::call<u32>(kGetRightEquipIndexAddr, equip_actor_owner);
        void* equip_mgr = detail::vcallAt<void*>(equip_actor_owner, 0xe8, 0x314);
        void* weapon = botw::abi::call<void*>(kGetEquipActorAddr, equip_mgr, slot);
        if (detail::readGlobal<u32>(kWeaponRttiGuardAddr) == 0u) {
            detail::writeGlobal<u32>(kWeaponRttiGuardAddr, 1u);
            detail::writeGlobal<u32>(kWeaponRttiInfoAddr, kWeaponRttiVtblAddr);
        }
        if (weapon != nullptr &&
            detail::vcallAt<u32>(weapon, 0xe8, 0x0c, detail::globalPtr(kWeaponRttiInfoAddr)) !=
                0u) {
            void* as_list = detail::readPtr(detail::ptrOf(self->mActor), 0x394);
            const void* weapon_name = botw::abi::call<const void*>(kGetWeaponAsNameAddr, weapon);
            botw::abi::call<void>(kSetAsStringParamAddr, as_list, 44u, weapon_name, 0u);
        }
        return;
    }
    if (clear_if_unheld)
        clearWeaponPose(self);
}

void applyBowPose(ksys::act::ai::ActionBase* self, bool clear_if_unheld) {
    void* actor = detail::ptrOf(self->mActor);
    if (botw::abi::call<u32>(kIsButtonHeldAddr, detail::readPtr(actor, 0x1298), 13u) != 0u &&
        botw::abi::call<u32>(kHasBowAddr, detail::ptrOf(self->mActor)) != 0u) {
        botw::abi::call<void>(kShowEquipSlotAddr, detail::ptrOf(self->mActor), 3u);
        setAsWeaponName(detail::ptrOf(self->mActor), kWeaponBowStrAddr);
        return;
    }
    if (clear_if_unheld)
        clearWeaponPose(self);
}

void applyDirectionalPose(ksys::act::ai::ActionBase* self, void* actor, bool clear_if_unheld) {
    const s32 wrapped = botw::abi::call<s32>(kWrapAngleSignedAddr, detail::fieldPtr(actor, 0x169c));
    const f32 angle_deg = static_cast<f32>(wrapped) * detail::readGlobal<f32>(kTurnScaleAddr);
    const f32 abs_angle = std::fabs(angle_deg);
    void* cur_actor = detail::ptrOf(self->mActor);
    void* as_list = detail::readPtr(cur_actor, 0x394);
    if (abs_angle < 45.0f) {
        botw::abi::call<void>(kSetAsFloatParamAddr, as_list, 6u, 0u, 0.0f);
        if (clear_if_unheld)
            clearWeaponPose(self);
    } else if (abs_angle > 135.0f) {
        botw::abi::call<void>(kSetAsFloatParamAddr, as_list, 6u, 0u, 180.0f);
        if (clear_if_unheld)
            clearWeaponPose(self);
    } else if (detail::readField<u32>(cur_actor, 0x169c) < 0x80000000u) {
        botw::abi::call<void>(kSetAsFloatParamAddr, as_list, 6u, 0u, 90.0f);
        applyRightHandWeaponPose(self, clear_if_unheld);
    } else {
        botw::abi::call<void>(kSetAsFloatParamAddr, as_list, 6u, 0u, 270.0f);
        applyBowPose(self, clear_if_unheld);
    }
}
#endif

} // namespace

void PlayerSelfCamera::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params); // uking::action::PlayerAction::enter_
    auto* player = playerView(this);
    player->mFlagsC = static_cast<u32>(player->mFlagsC) | 0x1u;
    player->mFlagsA = static_cast<u32>(player->mFlagsA) | 0x1u;
    player->mFlagsB = static_cast<u32>(player->mFlagsB) | 0x4u;
    player->mFlagsB = static_cast<u32>(player->mFlagsB) | 0x80000u;
    player->mSpeedA = 0.0f;
    player->mSpeedB = 0.0f;
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), -1.0f, 0x101d6fb8u, 1);
    player = playerView(this);
    player->mStateFlagA = 1;
    botw::GuestLocal<be<u32>> out;
    botw::abi::call<void>(0x02e65d74u, out.ptr());
    u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
    playerView(this)->mMaskedFlags = (static_cast<u32>(*out.ptr()) + 0x80000000u) & mask;
}

void PlayerSelfCamera::calc_() {
#if BOTW_GUEST_LAYOUT
    auto* player = playerView(this);
    player->mSpeedA = 0.0f;
    player->mSpeedB = 0.0f;

    void* actor = detail::ptrOf(mActor);
    botw::abi::call<void>(kFaceTargetAngleAddr, actor, detail::fieldPtr(actor, 0x12ec), -1, -1,
                          -1.0f);

    actor = detail::ptrOf(mActor);
    if (detail::readField<f32>(actor, 0x1ac4) > 0.05f) {
        applyDirectionalPose(this, actor, true);
    } else {
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(
            kGetAsStringAddr, detail::readPtr(actor, 0x394), 0u, 0u);
        if (safeStringsEqualGuest(*cur_as, kSelfCameraPauseStrAddr)) {
            botw::GuestLocal<std::array<be<u32>, 2>> param_key{};
            const f32 pose_angle = botw::abi::call<f32>(
                kGetAsFloatParamAddr, detail::readPtr(detail::ptrOf(mActor), 0x394), 6u,
                param_key.ptr(), 0u);
            void* cur_actor = detail::ptrOf(mActor);
            if (pose_angle == 90.0f) {
                if (botw::abi::call<u32>(kIsButtonHeldAddr, detail::readPtr(cur_actor, 0x1298),
                                         13u) != 0u &&
                    botw::abi::call<u32>(kHasRightWeaponAddr, detail::ptrOf(mActor)) != 0u) {
                    botw::abi::call<void>(kShowEquipSlotAddr, detail::ptrOf(mActor), 1u);
                    void* equip_actor_owner = detail::ptrOf(mActor);
                    const u32 slot =
                        botw::abi::call<u32>(kGetRightEquipIndexAddr, equip_actor_owner);
                    void* equip_mgr = detail::vcallAt<void*>(equip_actor_owner, 0xe8, 0x314);
                    void* weapon = botw::abi::call<void*>(kGetEquipActorAddr, equip_mgr, slot);
                    if (detail::readGlobal<u32>(kWeaponRttiGuardAddr) == 0u) {
                        detail::writeGlobal<u32>(kWeaponRttiGuardAddr, 1u);
                        detail::writeGlobal<u32>(kWeaponRttiInfoAddr, kWeaponRttiVtblAddr);
                    }
                    if (weapon != nullptr &&
                        detail::vcallAt<u32>(weapon, 0xe8, 0x0c,
                                             detail::globalPtr(kWeaponRttiInfoAddr)) != 0u) {
                        void* as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
                        const void* weapon_name =
                            botw::abi::call<const void*>(kGetWeaponAsNameAddr, weapon);
                        botw::abi::call<void>(kSetAsStringParamAddr, as_list, 44u, weapon_name, 0u);
                    }
                } else {
                    clearWeaponPose(this);
                }
            } else {
                botw::GuestLocal<std::array<be<u32>, 2>> param_key_b{};
                const f32 pose_angle_b =
                    botw::abi::call<f32>(kGetAsFloatParamAddr, detail::readPtr(cur_actor, 0x394),
                                         6u, param_key_b.ptr(), 0u);
                if (pose_angle_b == 270.0f)
                    applyBowPose(this, true);
            }
        }
    }

    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x70c) == 0u) {
        actor = detail::ptrOf(mActor);
        if (detail::readField<u8>(actor, 0x12a8) != 0u &&
            detail::readField<f32>(actor, 0x1ac4) > 0.05f &&
            !(detail::readField<f32>(actor, 0x1ac8) > 0.05f)) {
            if (detail::readField<u8>(actor, 0x901) != 0u)
                botw::abi::call<void>(kResetPausePoseAddr, this);
            clearWeaponPose(this);
            actor = detail::ptrOf(mActor);
            if (detail::readField<f32>(actor, 0x1ac4) > 0.05f)
                applyDirectionalPose(this, actor, false);
            botw::abi::call<void>(kRequestAsAddr, detail::ptrOf(mActor),
                                  botw::guest_to_host<const char>(kSelfCameraPauseStrAddr), 1u,
                                  -1.0f);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 0u);
        }
    }

    botw::abi::call<void>(kUpdateCameraPoseAAddr, detail::ptrOf(mActor));
    botw::abi::call<void>(kUpdateCameraPoseBAddr, detail::ptrOf(mActor), 0u);
    if (botw::abi::call<u32>(kShouldEndCameraAddr, detail::ptrOf(mActor)) != 0u)
        detail::setFinished(this);

    actor = detail::ptrOf(mActor);
    const auto* swim_mode_name =
        botw::abi::call<const sead::SafeString*>(kGetPlayerModeNameAddr, actor, 3u);
    const auto* cur_mode_name = detail::fieldPtr<const sead::SafeString>(actor, 0x91c);
    if (safeStringsEqual(*cur_mode_name, *swim_mode_name)) {
        botw::abi::call<void>(kUpdateSwimCameraAddr, detail::ptrOf(mActor), 0u);
        if (detail::readField<u32>(detail::ptrOf(mActor), 0x19b4) != 0u)
            detail::setFinished(this);
    }

    bool pause_ready =
        botw::abi::call<u32>(kIsAsFinishedAddr, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                             0u) != 0u;
    if (!pause_ready) {
        botw::GuestLocal<std::array<be<u32>, 2>> event_key{};
        (*event_key)[0] = detail::readGlobal<u32>(kAsEventKeyAddr);
        (*event_key)[1] = detail::readGlobal<u32>(kAsEventKeyAddr + 4u);
        pause_ready =
            botw::abi::call<u32>(kCheckAsStateAddr, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                 0u, 0u, event_key.ptr()) != 0u;
    }
    if (pause_ready)
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);

    botw::abi::call<void>(kUpdateCameraTailAddr, detail::ptrOf(mActor));
#endif
}

bool PlayerSelfCamera::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fff0u, 0x10491090u, 0x101d6fa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d6f90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d6f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d6f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d6f30u>>(type);
}

BOTW_EXPORT(0x02cc9f8c, &PlayerSelfCamera::enter_);
BOTW_EXPORT(0x02cca0e0, &PlayerSelfCamera::calc_);
BOTW_EXPORT(0x02ccaf00, &PlayerSelfCamera::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ccb040, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cc9f28, &constructActionWithPad<PlayerSelfCamera, 0x101d7014u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
