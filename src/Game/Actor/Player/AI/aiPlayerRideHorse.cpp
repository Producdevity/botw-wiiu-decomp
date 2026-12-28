// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerRideHorse.h"

#include <atomic>
#include <bit>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using RideHorseTargetType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101e12e8u>;

struct RideHorseActionParams {
    be<u32> field0{};
    be<u32> field4{};
    be<u32> field8{};
    be<u32> fieldC{};
    be<s32> field10{};
    u8 flag14{};
    u8 pad15[3]{};
    be<u32> field18{};
    be<u32> field1C{};
    be<u32> field20{};
    be<u32> field24{};
    u8 flag28{};
    u8 pad29[3]{};
};
BOTW_CHECK_SIZE(RideHorseActionParams, 0x2c);

struct RideHorseGuestSafeString {
    gptr<const char> mStringTop{};
    be<u32> mVtable{};
};
BOTW_CHECK_SIZE(RideHorseGuestSafeString, 0x08);

struct RideHorseMatrix34 {
    be<u32> m[3][4]{};
};
BOTW_CHECK_SIZE(RideHorseMatrix34, 0x30);

void atomicOrFlagWord(be<u32>& target, u32 bits) {
    static_assert(sizeof(target) == sizeof(u32));
    static_assert(alignof(be<u32>) >= std::atomic_ref<u32>::required_alignment);
    const u32 bits_be = std::bit_cast<u32>(be<u32>(bits));
    std::atomic_ref<u32>(*reinterpret_cast<u32*>(&target))
        .fetch_or(bits_be, std::memory_order_acq_rel);
}

bool safeStringEqualsGuest(const void* lhs, u32 lhs_vptr_off, const void* rhs, u32 rhs_vptr_off) {
#if BOTW_GUEST_LAYOUT
    virtualCall<void>(lhs, lhs_vptr_off, 2u);
    virtualCall<void>(lhs, lhs_vptr_off, 2u);
    virtualCall<void>(rhs, rhs_vptr_off, 2u);
    const u8* a = rawPtr(fieldAt<gptr<const u8>>(lhs, 0x0u));
    const u8* b = rawPtr(fieldAt<gptr<const u8>>(rhs, 0x0u));
    if (a == b)
        return true;
    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = a[i];
        if (ca != b[i])
            return false;
        if (ca == nul)
            return true;
    }
    return false;
#else
    (void)lhs;
    (void)lhs_vptr_off;
    (void)rhs;
    (void)rhs_vptr_off;
    return false;
#endif
}

bool matchesRideHorseAsName(const void* player, u32 guest_name_addr) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<RideHorseGuestSafeString> target;
    target->mStringTop = gptr<const char>::from_raw(guest_name_addr);
    target->mVtable = 0x10263910u;
    void* as_str =
        botw::abi::call<void*>(0x0370e458u, rawPtr(fieldAt<gptr<void>>(player, 0x394u)), 1u, 1u);
    return safeStringEqualsGuest(as_str, 0x4u, target.ptr(), 0x4u);
#else
    (void)player;
    (void)guest_name_addr;
    return false;
#endif
}

bool matchesAnyRideHorseAsName(const void* player) {
    return matchesRideHorseAsName(player, 0x101e18acu) ||
           matchesRideHorseAsName(player, 0x101e18b4u) ||
           matchesRideHorseAsName(player, 0x101e18d8u) ||
           matchesRideHorseAsName(player, 0x101e18e8u) ||
           matchesRideHorseAsName(player, 0x101e18fcu);
}

bool matchesEventStrings(const void* event_mgr) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<RideHorseGuestSafeString> name_a;
    name_a->mStringTop = gptr<const char>::from_raw(0x101e18ccu);
    name_a->mVtable = 0x10263910u;
    if (!safeStringEqualsGuest(static_cast<const u8*>(event_mgr) + 0x8u, 0x4u, name_a.ptr(), 0x4u))
        return false;
    botw::GuestLocal<RideHorseGuestSafeString> name_b;
    name_b->mStringTop = gptr<const char>::from_raw(0x101e18c0u);
    name_b->mVtable = 0x10263910u;
    return safeStringEqualsGuest(static_cast<const u8*>(event_mgr) + 0x54u, 0x4u, name_b.ptr(),
                                 0x4u);
#else
    (void)event_mgr;
    return false;
#endif
}

void* resolveRideHorseFromLink(const void* link_base) {
    const u32 link_key = static_cast<u32>(fieldAt<be<u32>>(link_base, 0x0u));
    const void* link_slot = static_cast<const u8*>(link_base) + 0x8u;
    if (botw::abi::call<u32>(0x0378dbbcu, link_slot, link_key) != 0u)
        return nullptr;
    void* obj = botw::abi::call<void*>(0x0378de50u, link_slot, 0u, link_key);
    return dynamicCast<RideHorseTargetType>(obj, 0xe8u);
}

void copyActorPosBits(const void* actor, sead::Vector3f* out_pos) {
    fieldAt<be<u32>>(out_pos, 0x0u) = fieldAt<be<u32>>(actor, 0x204u);
    fieldAt<be<u32>>(out_pos, 0x4u) = fieldAt<be<u32>>(actor, 0x214u);
    fieldAt<be<u32>>(out_pos, 0x8u) = fieldAt<be<u32>>(actor, 0x224u);
}

} // namespace

void PlayerRideHorse::leave_() {
    void* player = rawPtr(mActor);
    fieldAt<u8>(player, 0xfc4u) = 0u;
    fieldAt<be<u32>>(player, 0x83cu) =
        static_cast<u32>(fieldAt<be<u32>>(player, 0x83cu)) & 0x7fffffffu;
    fieldAt<be<u32>>(player, 0x844u) = static_cast<u32>(fieldAt<be<u32>>(player, 0x844u)) & ~0x100u;
    fieldAt<be<u32>>(player, 0x840u) = static_cast<u32>(fieldAt<be<u32>>(player, 0x840u)) & ~1u;
    fieldAt<be<u32>>(player, 0x848u) = static_cast<u32>(fieldAt<be<u32>>(player, 0x848u)) | 0x1000u;
    fieldAt<be<u32>>(player, 0x840u) = static_cast<u32>(fieldAt<be<u32>>(player, 0x840u)) | 2u;
    fieldAt<be<u32>>(player, 0x8e0u) = static_cast<u32>(fieldAt<be<u32>>(player, 0x8e0u)) | 0x200u;

    botw::abi::call<void>(0x031729b8u, rawPtr(botw::global_at<gptr<void>, 0x1046ce48u>()), 0u);

    const u32 c_163c_bits = static_cast<u32>(botw::global_at<be<u32>, 0x101e163cu>());
    const u32 c_1608_bits = static_cast<u32>(botw::global_at<be<u32>, 0x101e1608u>());
    const f32 c_18a8 = static_cast<f32>(botw::global_at<be<f32>, 0x101e18a8u>());

    botw::GuestLocal<sead::Vector3f> up_vec;
    fieldAt<be<u32>>(up_vec.ptr(), 0x0u) = c_1608_bits;
    fieldAt<be<u32>>(up_vec.ptr(), 0x4u) = c_163c_bits;
    fieldAt<be<u32>>(up_vec.ptr(), 0x8u) = c_1608_bits;
    botw::abi::call<void>(0x02d68cecu, player, up_vec.ptr(), c_18a8);

    player = rawPtr(mActor);
    const u32 action_arg = botw::abi::call<u32>(0x02da588cu, player);
    botw::GuestLocal<RideHorseActionParams> action_params{};
    action_params->field0 = 1u;
    action_params->field4 = 0u;
    action_params->field8 = c_163c_bits;
    action_params->fieldC = c_163c_bits;
    action_params->field10 = -1;
    action_params->flag14 = 0u;
    action_params->field18 = 1u;
    action_params->field1C = 1u;
    action_params->field20 = 0u;
    action_params->field24 = 1u;
    action_params->flag28 = 0u;
    botw::abi::call<void>(0x0294cbccu, player, action_arg, action_params.ptr());

    botw::GuestLocal<LocalStorage<8>> as_out{};
    fieldAt<be<u32>>(as_out.ptr(), 0x0u) = botw::global_at<be<u32>, 0x101e1270u>();
    fieldAt<be<u32>>(as_out.ptr(), 0x4u) = botw::global_at<be<u32>, 0x101e1274u>();
    const u32 as_ok = botw::abi::call<u32>(
        0x03712d8cu, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)), 1u, 1u, as_out.ptr());
    if ((as_ok & 0xffu) == 1u && matchesAnyRideHorseAsName(rawPtr(mActor))) {
        botw::abi::call<void>(0x02d4b3d4u, rawPtr(mActor), 1u);
        botw::abi::call<void>(0x02d4b63cu, rawPtr(mActor),
                              static_cast<f32>(botw::global_at<be<f32>, 0x101e160cu>()));
    }

    if ((static_cast<u16>(fieldAt<be<u16>>(rawPtr(mActor), 0x1f8cu)) & 1u) == 0u) {
        if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)))
            botw::abi::call<void>(0x0344a064u, phys);
    } else {
        const be<s32>* hp = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86u);
        if (hp == nullptr || static_cast<s32>(*hp) <= 0) {
            if (void* sub3a0 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x3a0u))) {
                botw::abi::call<void>(0x034c44a4u, sub3a0, fieldAt<be<u32>>(sub3a0, 0xd0u));
            }
        }

        const void* owner = virtualCall<const void*>(rawPtr(mActor), 0xe8u, 129u);
        if (void* horse = resolveRideHorseFromLink(owner)) {
            virtualCall<void>(horse, 0xe8u, 132u);
            void* bone_str = botw::abi::call<void*>(0x0331d954u);
            virtualCall<void>(bone_str, 0x4u, 2u);
            botw::GuestLocal<RideHorseGuestSafeString> bone_key;
            fieldAt<be<u32>>(bone_key.ptr(), 0x0u) = fieldAt<be<u32>>(bone_str, 0x0u);
            bone_key->mVtable = 0x10263910u;

            void* model = rawPtr(fieldAt<gptr<void>>(horse, 0x330u));
            const s32 bone_packed = botw::abi::call<s32>(0x03985f28u, model, bone_key.ptr());
            model = rawPtr(fieldAt<gptr<void>>(horse, 0x330u));
            const u32 unit_idx = static_cast<u32>(bone_packed >> 16);
            void* unit = nullptr;
            if (unit_idx < static_cast<u32>(fieldAt<be<u32>>(model, 0x1cu)))
                unit = rawPtr(fieldAt<gptr<gptr<void>>>(model, 0x24u)[unit_idx]);
            void* unit_inner = rawPtr(fieldAt<gptr<void>>(unit, 0x0u));

            botw::GuestLocal<RideHorseMatrix34> mtx;
            virtualCallThis<void>(unit_inner, 0x74u, 13u, unit_inner, mtx.ptr(),
                                  static_cast<s32>(static_cast<s16>(bone_packed)));
            void* cur_player = rawPtr(mActor);
            fieldAt<be<u32>>(cur_player, 0x1238u) = mtx->m[0][3];
            fieldAt<be<u32>>(cur_player, 0x123cu) = mtx->m[1][3];
            fieldAt<be<u32>>(cur_player, 0x1240u) = mtx->m[2][3];
        }

        void* event_mgr =
            botw::abi::call<void*>(0x031cb9ecu, rawPtr(botw::global_at<gptr<void>, 0x1046d3acu>()));
        const bool event_exempt = event_mgr != nullptr && matchesEventStrings(event_mgr);

        void* ride_mgr = rawPtr(botw::global_at<gptr<void>, 0x104637c0u>());
        bool force_dismount = (ride_mgr != nullptr && fieldAt<u8>(ride_mgr, 0xffu) != 0u &&
                               botw::abi::call<u32>(0x02a32e08u, ride_mgr, rawPtr(mActor)) != 0u) ||
                              !event_exempt;
        if (!force_dismount && botw::abi::call<u32>(0x02d33698u, rawPtr(mActor)) == 0u) {
            const be<s32>* hp2 = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86u);
            if (hp2 == nullptr || static_cast<s32>(*hp2) > 0)
                force_dismount = true;
        }

        if (force_dismount) {
            botw::abi::call<void>(0x0330556cu, reinterpret_cast<u8*>(rawPtr(mActor)) + 0x1f74u);
            if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
                void* cur_player = rawPtr(mActor);
                const f32 scale = static_cast<f32>(botw::global_at<be<f32>, 0x101e16f0u>());
                botw::GuestLocal<sead::Vector3f> scaled_vel;
                scaled_vel->x = static_cast<f32>(fieldAt<be<f32>>(cur_player, 0x25cu)) * scale;
                scaled_vel->y = static_cast<f32>(fieldAt<be<f32>>(cur_player, 0x260u)) * scale;
                scaled_vel->z = static_cast<f32>(fieldAt<be<f32>>(cur_player, 0x264u)) * scale;
                botw::abi::call<void>(0x0344ae90u, phys, scaled_vel.ptr());

                void* cur_ride_mgr = rawPtr(botw::global_at<gptr<void>, 0x104637c0u>());
                if (cur_ride_mgr != nullptr && fieldAt<u8>(cur_ride_mgr, 0xffu) != 0u) {
                    botw::abi::call<void>(0x0344ae90u, phys, ptrFromGuest<const void>(0x10549dd0u));
                }
                botw::abi::call<void>(0x0344a064u, phys);
            }

            fieldAt<be<u32>>(rawPtr(mActor), 0x850u) =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(mActor), 0x850u)) | 8u;
            botw::abi::call<void>(0x03713120u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)),
                                  0x42u, 0x1bu, 0u, 0u);
            void* cur_player = rawPtr(mActor);
            void* zora_str = botw::abi::call<void*>(0x02d331b4u, cur_player, 1u);
            if (safeStringEqualsGuest(static_cast<u8*>(cur_player) + 0x91cu, 0x4u, zora_str,
                                      0x4u) &&
                rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x914u)) == nullptr) {
                botw::abi::call<void>(0x02d98a3cu, rawPtr(mActor));
            }
        } else {
            if (void* horse =
                    resolveRideHorseFromLink(reinterpret_cast<u8*>(rawPtr(mActor)) + 0x1f74u)) {
                if (void* flag_obj = virtualCall<void*>(horse, 0xe8u, 132u)) {
                    atomicOrFlagWord(fieldAt<be<u32>>(flag_obj, 0x8u), 2u);
                    if (virtualCall<u32>(rawPtr(mActor), 0xe8u, 374u) == 0u)
                        atomicOrFlagWord(fieldAt<be<u32>>(flag_obj, 0x8u), 0x40u);
                }
            }
            const be<s32>* hp3 = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86u);
            if (hp3 != nullptr && static_cast<s32>(*hp3) < 1) {
                if (void* phys = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)))
                    botw::abi::call<void>(0x0344a064u, phys);
            }
        }
    }

    botw::abi::call<void>(0x02da33b0u, rawPtr(mActor));
    fieldAt<be<u32>>(rawPtr(mActor), 0x19f0u) = c_1608_bits;

    if (void* comp = virtualCall<void*>(rawPtr(mActor), 0xe8u, 262u)) {
        botw::GuestLocal<sead::Vector3f> pos;
        copyActorPosBits(rawPtr(mActor), pos.ptr());
        u32 flag = 0u;
        if (fieldAt<u8>(this, 0x71u) != 0u && vcallSelf<u32, 0x24u>(this) != 0u)
            flag = 1u;
        botw::abi::call<void>(0x0335d6b0u, comp, flag, pos.ptr());
    }
    fieldAt<u8>(this, 0x71u) = 0u;
}

void PlayerRideHorse::loadParams_() {
    getStaticParam(&mDoForbidTime_s, "DoForbidTime");
    getStaticParam(&mThrowPowerY_s, "ThrowPowerY");
    getStaticParam(&mThrowPowerF_s, "ThrowPowerF");
    getStaticParam(&mBackDismountSpeed_s, "BackDismountSpeed");
    getStaticParam(&mWaistAngleApplyRateFoward_s, "WaistAngleApplyRateFoward");
    getStaticParam(&mWaistAngleApplyRateBack_s, "WaistAngleApplyRateBack");
    getStaticParam(&mMoveNoise_s, "MoveNoise");
    getStaticParam(&mSwordAttackNoise_s, "SwordAttackNoise");
    getStaticParam(&mAimAngleAddApplyAngle_s, "AimAngleAddApplyAngle");
    getStaticParam(&mAimAngleAdd_s, "AimAngleAdd");
    getStaticParam(&mAimAngleAddApplySpeed_s, "AimAngleAddApplySpeed");
    getStaticParam(&mLowerAngleWaitTime_s, "LowerAngleWaitTime");
    getDynamicParam(&mHasToPlayRidingOnAS_d, "HasToPlayRidingOnAS");
    getStaticParam(&mLynelRodeoCutNum_s, "LynelRodeoCutNum");
}

BOTW_EXPORT(0x02d29afc, &PlayerRideHorse::leave_);
BOTW_EXPORT(0x02d2a6c8, &PlayerRideHorse::loadParams_);

} // namespace uking::ai
