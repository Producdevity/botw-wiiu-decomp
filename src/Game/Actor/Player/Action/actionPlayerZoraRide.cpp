// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerZoraRide.h"

#include <array>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

constexpr u32 kEmptyCharAddr = 0x10263a00u;

#if BOTW_GUEST_LAYOUT
constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kAngleMaskAddr = 0x1031c9f4u;
constexpr u32 kAngleToDegScaleAddr = 0x1058039cu;

constexpr u32 kZeroF32Addr = 0x101dde08u;
constexpr u32 kNegOneF32Addr = 0x101dde0cu;
constexpr u32 kS32ToDoubleBiasAddr = 0x101dde30u;
constexpr u32 kHalfTurnDegAddr = 0x101dde38u;
constexpr u32 kNegHalfTurnDegAddr = 0x101dde3cu;
constexpr u32 kFloatEpsilonAddr = 0x101dde40u;
constexpr u32 kOneF32Addr = 0x101dde44u;
constexpr u32 kMaxAimAngleDegAddr = 0x101e42a0u;

constexpr u32 kStrAnimPairCheckAddr = 0x101dde48u;
constexpr u32 kStrStateAAddr = 0x101dde50u;
constexpr u32 kStrAnimResetAddr = 0x101dde5cu;
constexpr u32 kStrStateBAddr = 0x101dde68u;
constexpr u32 kStrStateCAddr = 0x101dde7cu;
constexpr u32 kStrStateDAddr = 0x101dde8cu;
constexpr u32 kStrStateEAddr = 0x101ddea0u;
constexpr u32 kStrStateFAddr = 0x101ddeb4u;
constexpr u32 kStrStateGAddr = 0x101ddec4u;
constexpr u32 kStrStateHAddr = 0x101dded4u;

constexpr u32 kEventKeysAAddr = 0x101ddd98u;
constexpr u32 kEventKeysBAddr = 0x101ddda0u;
constexpr u32 kEventKeysCAddr = 0x101ddda8u;
constexpr u32 kEventKeysDAddr = 0x101dddb0u;

constexpr u32 kCheckAsStateAddr = 0x0370e3bcu;
constexpr u32 kGetAsNameAddr = 0x0370e458u;
constexpr u32 kSetAsNormFrameAddr = 0x0370e50cu;
constexpr u32 kCheckAsTriggerAddr = 0x0370f324u;
constexpr u32 kCheckAsTagAddr = 0x03712d8cu;
constexpr u32 kSetAsFloatParamAddr = 0x03713060u;
constexpr u32 kAdvanceTimerAddr = 0x037924b4u;
constexpr u32 kWrapSignedAngleAddr = 0x037cd5acu;

constexpr u32 kDispatchActionAddr = 0x0294cbccu;
constexpr u32 kTriggerActionEventAddr = 0x0294d2d4u;
constexpr u32 kDestroyTrivialObjectAddr = 0x02cfe690u;
constexpr u32 kSafeStringEqualsAddr = 0x02cfe6a4u;
constexpr u32 kMakeAnimSafeStringAddr = 0x02cfe78cu;
constexpr u32 kCheckPlayerSpecialAAddr = 0x02d353e0u;
constexpr u32 kCheckPlayerSpecialBAddr = 0x02d43414u;
constexpr u32 kRequestAsAddr = 0x02d4ad40u;
constexpr u32 kRequestAsUpperAddr = 0x02d4b14cu;
constexpr u32 kApplyAsStateIfReadyAddr = 0x02d4b3d4u;
constexpr u32 kRequestAsLowerAddr = 0x02d4b4f8u;
constexpr u32 kStopAsLowerAddr = 0x02d4b63cu;
constexpr u32 kGetYawIndexAddr = 0x02d5a5d8u;
constexpr u32 kCheckSensorCondAddr = 0x02d72a38u;
constexpr u32 kUpdateAimAngleAddr = 0x02d7f180u;
constexpr u32 kCheckPlayerDisabledAddr = 0x02d8a680u;
constexpr u32 kCancelAttentionAddr = 0x02d8ba7cu;
constexpr u32 kOnZoraRideSub6Addr = 0x02d9e5a4u;
constexpr u32 kCheckActionHoldAddr = 0x02da2328u;
constexpr u32 kClearActionNameAddr = 0x02da3470u;
constexpr u32 kGetActionSlotAddr = 0x02da588cu;
constexpr u32 kResolveDefaultYawAddr = 0x02e65d74u;
#endif

struct ZoraRideActionDispatchParams {
    be<u32> flag0{};
    be<u32> mode{};
    be<f32> rateA{};
    be<f32> rateB{};
    be<s32> index{};
    u8 flag14{};
    u8 pad15[0x3]{};
    be<u32> flag18{};
    be<u32> flag1c{};
    be<u32> flag20{};
    be<u32> flag24{};
    u8 flag28{};
    u8 pad29[0x3]{};
};
BOTW_CHECK_SIZE(ZoraRideActionDispatchParams, 0x2c);

// Compares two strings once both are terminated. `lhs_top` is the left text from before the right
// string was terminated. Only the pointer check uses it: the characters are read through the
// string again, since a termination may have moved the text.
bool isTerminatedStringEqual(const void* lhs, const char* lhs_top, const void* rhs) {
    const char* rhs_text = detail::readPtr<const char>(rhs, 0x0);
    if (lhs_top == rhs_text) {
        return true;
    }
    const char* lhs_text = detail::readPtr<const char>(lhs, 0x0);
    const u8 nul = detail::readGlobal<u8>(kEmptyCharAddr);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c1 = static_cast<u8>(lhs_text[i]);
        const u8 c2 = static_cast<u8>(rhs_text[i]);
        if (c1 != c2) {
            return false;
        }
        if (c1 == nul) {
            return true;
        }
    }
    return false;
}

#if BOTW_GUEST_LAYOUT
void initGuestSafeStringWithVtbl(sead::SafeString& out, u32 guest_str_addr) {
    out.mStringTop = gptr<const char>::from_raw(guest_str_addr);
    out.mVtable = gptr<const void>::from_raw(kSafeStringVtable);
}

bool isAnimName(void* actor, u32 layer, u32 sub_layer, u32 target_str_addr) {
    botw::GuestLocal<sead::SafeString> target;
    initGuestSafeStringWithVtbl(*target, target_str_addr);
    void* cur =
        botw::abi::call<void*>(kGetAsNameAddr, detail::readPtr(actor, 0x394), layer, sub_layer);
    detail::vcallAt<void>(cur, 0x4, 0x1c);
    detail::vcallAt<void>(cur, 0x4, 0x1c);
    const char* cur_ptr = detail::readPtr<const char>(cur, 0x0);
    detail::vcallAt<void>(target.ptr(), 0x4, 0x1c);
    return isTerminatedStringEqual(cur, cur_ptr, target.ptr());
}

std::array<be<u32>, 2> loadKeyPair(u32 addr) {
    std::array<be<u32>, 2> keys{};
    keys[0] = detail::readGlobal<u32>(addr);
    keys[1] = detail::readGlobal<u32>(addr + 4u);
    return keys;
}

f32 getSignedAngleDiffDeg(void* actor) {
    botw::GuestLocal<be<u32>> cur_yaw{};
    botw::GuestLocal<be<u32>> base_yaw{};
    botw::abi::call<void>(kGetYawIndexAddr, actor, cur_yaw.ptr());
    botw::abi::call<void>(kResolveDefaultYawAddr, base_yaw.ptr());
    const u32 mask = detail::readGlobal<u32>(kAngleMaskAddr);
    botw::GuestLocal<be<u32>> diff_arg((static_cast<u32>(*cur_yaw) - static_cast<u32>(*base_yaw)) &
                                       mask);
    const s32 signed_diff = botw::abi::call<s32>(kWrapSignedAngleAddr, diff_arg.ptr());
    const u32 biased_lo = static_cast<u32>(signed_diff) ^ 0x80000000u;
    const u64 biased_bits = (0x43300000ull << 32) | biased_lo;
    f64 biased = 0.0;
    std::memcpy(&biased, &biased_bits, sizeof(biased));
    const f32 angle_f = static_cast<f32>(biased - detail::readGlobal<f64>(kS32ToDoubleBiasAddr));
    return angle_f * detail::readGlobal<f32>(kAngleToDegScaleAddr);
}

bool checkTagA(void* actor, u32 layer) {
    botw::GuestLocal<std::array<be<u32>, 2>> keys(loadKeyPair(kEventKeysAAddr));
    return (botw::abi::call<u32>(kCheckAsTagAddr, detail::readPtr(actor, 0x394), layer, 1u,
                                 keys.ptr()) &
            0xffu) == 1u;
}

void updateAimAngle(void* actor, u32 enabled, const PlayerZoraRide* self, f32 zero) {
    const f32 apply_angle = detail::readField<f32>(detail::readPtr(self, 0x18), 0);
    const f32 angle_add = detail::readField<f32>(detail::readPtr(self, 0x1c), 0);
    const f32 apply_speed = detail::readField<f32>(detail::readPtr(self, 0x20), 0);
    botw::abi::call<void>(kUpdateAimAngleAddr, actor, enabled, 0u, apply_angle, angle_add,
                          apply_speed, zero);
}
#endif

void initGuestSafeString(sead::SafeString& out, u32 guest_str_addr) {
#if BOTW_GUEST_LAYOUT
    out.mStringTop = gptr<const char>::from_raw(guest_str_addr);
    out.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#else
    (void)guest_str_addr;
    out.mStringTop = "";
#endif
}

bool matchActorSubName(void* actor, u32 idx) {
    void* ss = botw::abi::call<void*>(0x02d331b4u, actor, idx);
    void* sub_str = detail::fieldPtr(actor, 0x91c);
    detail::vcallAt<void>(sub_str, 0x4, 0x1c);
    detail::vcallAt<void>(sub_str, 0x4, 0x1c);
    const char* sub_top = detail::readPtr<const char>(sub_str, 0x0);
    detail::vcallAt<void>(ss, 0x4, 0x1c);
    return isTerminatedStringEqual(sub_str, sub_top, ss);
}

[[maybe_unused]] void ai_PlayerZoraRide_calc_02d30f5c(ksys::act::ai::Ai* self) {
    if (detail::readField<u8>(self, 0x90) == 0u) {
        void* mgr = botw::abi::call<void*>(0x0378af6cu, detail::ptrOf(self->mActor));
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x101e2670u);
        }
        if (mgr != nullptr &&
            detail::vcallAt<u32>(mgr, 0xe8, 0xc, detail::globalPtr(0x10485cdcu)) != 0u &&
            mgr != nullptr) {
            botw::abi::call<void>(0x0378dce8u, detail::fieldPtr(self, 0x20), mgr, 0u);
            detail::vcallAt<void>(detail::fieldPtr(self, 0x20), 0x14, 0x54,
                                  detail::fieldPtr(self, 0x20));

            botw::GuestLocal<std::array<be<u32>, 12>> mtx{};
            for (u32 i = 0; i < 12u; ++i) {
                (*mtx)[i] = detail::readGlobal<u32>(0x10549864u + i * 4u);
            }
            const u32 col_val = detail::readGlobal<u32>(0x101e2698u);
            (*mtx)[3] = col_val;
            (*mtx)[7] = col_val;
            (*mtx)[11] = col_val;
            botw::abi::call<void>(0x03c6fe5cu, mtx.ptr(), detail::fieldPtr(self, 0x5c));

            detail::writeField<u32>(self, 0x8c, 0u);
            detail::writeField<u16>(self, 0x3c, 0xffffu);
            detail::writeField<u16>(self, 0x3e, 0xffffu);
            detail::writeField<u32>(self, 0x38, 0x101e269cu);
            botw::abi::call<void>(0x03798804u, detail::ptrOf(self->mActor),
                                  detail::fieldPtr(self, 0x20));
            detail::writeField<u8>(self, 0x90, 1u);
        }
    }

    if (botw::abi::call<u32>(0x037b84ecu, self) != 0u) {
        return;
    }

    void* child1 = detail::vcallAt<void*>(self, 0xc, 0xd4);
    detail::vcallAt<void>(child1, 0xc, 0x34);
    void* child2 = detail::vcallAt<void*>(self, 0xc, 0xd4);
    if (detail::vcallAt<u32>(child2, 0xc, 0x2c) != 0u ||
        detail::vcallAt<u32>(child2, 0xc, 0x24) != 0u) {
        botw::GuestLocal<sead::SafeString> key;
        initGuestSafeString(*key, 0x101e26acu);
        if (botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u) {
            botw::abi::call<void>(0x02d30b00u, self, detail::globalPtr(0x101e26a4u), 0u);
            return;
        }
    }

    bool do_sub = false;
    void* actor = detail::ptrOf(self->mActor);
    if (((detail::readField<u32>(actor, 0x844) >> 8) & 1u) != 0u) {
        botw::GuestLocal<std::array<be<u32>, 2>> str18{};
        (*str18)[0] = detail::readGlobal<u32>(0x101e2638u);
        (*str18)[1] = detail::readGlobal<u32>(0x101e263cu);
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(actor, 0x394), 2u, 0u, 1u, 1u,
                                 str18.ptr(), 1u) == 0u) {
            do_sub = true;
        }
    }

    if (!do_sub) {
        if (botw::abi::call<u32>(0x02d30bc8u, self) != 0u) {
            return;
        }
    }

    bool match_5 = false;
    void* g_3798 = detail::readGlobalPtr(0x10463798u);
    if (g_3798 != nullptr) {
        if (matchActorSubName(detail::ptrOf(self->mActor), 6u)) {
            if (botw::abi::call<u32>(0x02de42bcu,
                                     detail::readPtr(detail::ptrOf(self->mActor), 0x1298),
                                     0x22u) != 0u) {
                botw::abi::call<void>(0x02a2cbf4u, g_3798);
                if (botw::abi::call<u32>(0x02a2d920u, g_3798, 2u) != 0u) {
                    botw::abi::call<void>(0x02d9b938u, detail::ptrOf(self->mActor), 5u);
                    match_5 = matchActorSubName(detail::ptrOf(self->mActor), 5u);
                    goto after_match;
                }
                botw::abi::call<void>(0x02d9e74cu, detail::ptrOf(self->mActor));
            }
            match_5 = matchActorSubName(detail::ptrOf(self->mActor), 5u);
        } else {
            match_5 = matchActorSubName(detail::ptrOf(self->mActor), 5u);
        }
    } else {
        match_5 = matchActorSubName(detail::ptrOf(self->mActor), 5u);
    }

after_match:
    if (match_5) {
        botw::GuestLocal<sead::SafeString> key;
        initGuestSafeString(*key, 0x101e26acu);
        if (botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 1u) {
            botw::abi::call<void>(0x02d30b00u, self, detail::globalPtr(0x101e26acu), 0u);
            actor = detail::ptrOf(self->mActor);
            detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x10000u);
            return;
        }
    }

    if (detail::readField<u8>(self, 0x91) != 0u) {
        detail::writeField<u8>(self, 0x91, 0u);
        return;
    }

    if (botw::abi::call<u32>(0x0378af6cu, detail::ptrOf(self->mActor)) == 0u) {
        detail::setFailed(self);
    }
}

} // namespace

void PlayerZoraRide::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);
    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x10000u);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x200u);

    actor = detail::ptrOf(mActor);
    void* sub_390 = detail::readPtr(actor, 0x390);
    const f32 blend = detail::readGlobal<f32>(0x101dde0cu);
    if (((detail::readField<u16>(sub_390, 0xd0) >> 7) & 1u) != 0u) {
        botw::abi::call<void>(0x02d4ad40u, actor, detail::globalPtr(0x101dde14u), 1u, blend);
        return;
    }

    botw::GuestLocal<std::array<u8, 0x10>> actor_ref{};
    const u32 found =
        botw::abi::call<u32>(0x03172cc0u, detail::readGlobalPtr(0x1046ce48u), actor_ref.ptr());
    if (found != 0u) {
        void* sub_a = botw::abi::call<void*>(0x030e3a9cu, actor_ref.ptr());
        const f32 a1 = botw::abi::call<f32>(0x04210e90u, detail::readField<f32>(sub_a, 0x08),
                                            detail::readField<f32>(sub_a, 0x28));
        const f32 rad_to_deg = detail::readGlobal<f32>(0x101dde10u);
        const f32 base_deg = a1 * rad_to_deg;

        void* sub_b = botw::abi::call<void*>(0x030e3a9cu, actor_ref.ptr());
        actor = detail::ptrOf(mActor);
        const f32 dx = detail::readField<f32>(actor, 0x204) - detail::readField<f32>(sub_b, 0x0c);
        const f32 dz = detail::readField<f32>(actor, 0x224) - detail::readField<f32>(sub_b, 0x2c);
        const f32 a2 = botw::abi::call<f32>(0x04210e90u, dx, dz);
        const f32 angle_diff = std::fma(a2, rad_to_deg, -base_deg);

        botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394), 9u, 0u,
                              angle_diff);
    } else {
        botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394), 9u, 0u,
                              detail::readGlobal<f32>(0x101dde08u));
    }

    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101dde20u), 1u,
                          blend);
    detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x9a4);
    botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
}

void PlayerZoraRide::calc_() {
#if BOTW_GUEST_LAYOUT
    void* actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0xfc4) != 0u) {
        if (!isAnimName(actor, 1u, 1u, kStrStateAAddr)) {
            detail::writeField<u8>(detail::ptrOf(mActor), 0xfc4, 0u);
        }
    }

    const f32 neg_one = detail::readGlobal<f32>(kNegOneF32Addr);
    if (isAnimName(detail::ptrOf(mActor), 0u, 0u, kStrStateCAddr)) {
        if (botw::abi::call<u32>(kCheckAsStateAddr, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                 0u, 0u) == 0u) {
            mStatePad[0] = 0u;
            return;
        }
        botw::abi::call<void>(kRequestAsAddr, detail::ptrOf(mActor),
                              detail::globalPtr(kStrAnimResetAddr), 1u, neg_one);
    }

    mStatePad[0] = 1u;
    bool in_state_a = false;
    const f32 zero = detail::readGlobal<f32>(kZeroF32Addr);
    bool skip_sub6 = false;
    if (isAnimName(detail::ptrOf(mActor), 1u, 1u, kStrStateAAddr)) {
        in_state_a = true;
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x844, detail::readField<u32>(actor, 0x844) | 0x100u);
        botw::GuestLocal<std::array<be<u32>, 2>> keys_b(loadKeyPair(kEventKeysBAddr));
        if (botw::abi::call<u32>(kCheckAsTriggerAddr, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                 2u, 0u, 1u, 1u, keys_b.ptr(), 1u) == 0u) {
            skip_sub6 = true;
        }
    } else {
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x844, detail::readField<u32>(actor, 0x844) & ~0x100u);
    }

    if (!skip_sub6) {
        if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x59c) != 0u) {
            botw::abi::call<void>(kCancelAttentionAddr, detail::ptrOf(mActor), 0u);
        }

        if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x59c) != 0u) {
            const bool use_aim_angle =
                botw::abi::call<u32>(kCheckPlayerDisabledAddr, detail::ptrOf(mActor)) != 0u ||
                (((detail::readField<u32>(detail::ptrOf(mActor), 0x840) >> 8) & 1u) != 0u &&
                 detail::readField<u8>(detail::ptrOf(mActor), 0x901) == 0u);

            if (use_aim_angle) {
                const f32 angle_deg = getSignedAngleDiffDeg(detail::ptrOf(mActor));
                const f32 half_turn = detail::readGlobal<f32>(kHalfTurnDegAddr);
                const f32 neg_half_turn = detail::readGlobal<f32>(kNegHalfTurnDegAddr);
                const f32 max_aim_angle = detail::readGlobal<f32>(kMaxAimAngleDegAddr);

                if (mAimLowerActive == 0u) {
                    if (angle_deg < neg_half_turn || angle_deg > max_aim_angle) {
                        mAimLowerActive = 1u;
                        if (isAnimName(detail::ptrOf(mActor), 0u, 1u, kStrStateDAddr)) {
                            botw::abi::call<void>(kStopAsLowerAddr, detail::ptrOf(mActor), neg_one);
                        }
                        botw::abi::call<void>(kSetAsFloatParamAddr,
                                              detail::readPtr(detail::ptrOf(mActor), 0x394), 6u, 0u,
                                              angle_deg);
                        botw::abi::call<void>(kRequestAsLowerAddr, detail::ptrOf(mActor),
                                              detail::globalPtr(kStrStateDAddr), 0u, neg_one);
                    } else {
                        const bool ready =
                            !isAnimName(detail::ptrOf(mActor), 0u, 1u, kStrStateEAddr) ||
                            botw::abi::call<u32>(kCheckAsStateAddr,
                                                 detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                                 1u) != 0u;
                        if (ready) {
                            const f32 ratio =
                                (max_aim_angle - angle_deg) / (max_aim_angle + half_turn);
                            botw::abi::call<void>(kSetAsNormFrameAddr,
                                                  detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                                  1u, ratio);
                            botw::abi::call<void>(kRequestAsLowerAddr, detail::ptrOf(mActor),
                                                  detail::globalPtr(kStrStateFAddr), 0u, neg_one);
                        }
                    }
                } else {
                    const f32 lower_limit = max_aim_angle + neg_half_turn;
                    if (angle_deg > lower_limit && angle_deg < zero) {
                        mAimLowerActive = 0u;
                        if (isAnimName(detail::ptrOf(mActor), 0u, 1u, kStrStateEAddr)) {
                            botw::abi::call<void>(kStopAsLowerAddr, detail::ptrOf(mActor), neg_one);
                        }
                        botw::abi::call<void>(kSetAsFloatParamAddr,
                                              detail::readPtr(detail::ptrOf(mActor), 0x394), 6u, 0u,
                                              angle_deg);
                        botw::abi::call<void>(kRequestAsLowerAddr, detail::ptrOf(mActor),
                                              detail::globalPtr(kStrStateEAddr), 0u, neg_one);
                    } else {
                        const bool ready =
                            !isAnimName(detail::ptrOf(mActor), 0u, 1u, kStrStateDAddr) ||
                            botw::abi::call<u32>(kCheckAsStateAddr,
                                                 detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                                 1u) != 0u;
                        if (ready) {
                            const f32 offset_deg = (-angle_deg >= 0.0f) ? neg_half_turn : half_turn;
                            const f32 ratio = ((max_aim_angle + offset_deg) - angle_deg) /
                                              (max_aim_angle + half_turn);
                            botw::abi::call<void>(kSetAsNormFrameAddr,
                                                  detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                                  1u, ratio);
                            botw::abi::call<void>(kRequestAsLowerAddr, detail::ptrOf(mActor),
                                                  detail::globalPtr(kStrStateGAddr), 0u, neg_one);
                        }
                    }
                }

                const f32 wait_time =
                    detail::readField<f32>(detail::ptrOf(mLowerAngleWaitTime_s), 0);
                mLowerAngleTimer = wait_time;
                mLowerAngleDuration = wait_time;
                mLowerAngleTimerStep = neg_one;
            } else {
                botw::abi::call<void>(kAdvanceTimerAddr, &mLowerAngleTimer);
                const f32 eps = detail::readGlobal<f32>(kFloatEpsilonAddr);
                if (isAnimName(detail::ptrOf(mActor), 0u, 1u, kStrStateFAddr)) {
                    if (!(static_cast<f32>(mLowerAngleTimer) > eps)) {
                        botw::abi::call<void>(kStopAsLowerAddr, detail::ptrOf(mActor), neg_one);
                    }
                } else if (isAnimName(detail::ptrOf(mActor), 0u, 1u, kStrStateGAddr)) {
                    botw::abi::call<void>(kRequestAsLowerAddr, detail::ptrOf(mActor),
                                          detail::globalPtr(kStrStateHAddr), 0u, neg_one);
                } else if (isAnimName(detail::ptrOf(mActor), 0u, 1u, kStrStateHAddr)) {
                    if (!(static_cast<f32>(mLowerAngleTimer) > eps)) {
                        botw::abi::call<void>(kRequestAsLowerAddr, detail::ptrOf(mActor),
                                              detail::globalPtr(kStrStateBAddr), 0u, neg_one);
                        mAimLowerActive = 0u;
                    }
                } else if (isAnimName(detail::ptrOf(mActor), 0u, 1u, kStrStateBAddr)) {
                    if (botw::abi::call<u32>(kCheckAsStateAddr,
                                             detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                             1u) != 0u) {
                        botw::abi::call<void>(kStopAsLowerAddr, detail::ptrOf(mActor), neg_one);
                    }
                }
            }
        } else if (checkTagA(detail::ptrOf(mActor), 0u)) {
            if (isAnimName(detail::ptrOf(mActor), 0u, 1u, kStrStateFAddr)) {
                botw::abi::call<void>(kStopAsLowerAddr, detail::ptrOf(mActor), neg_one);
            } else if (isAnimName(detail::ptrOf(mActor), 0u, 1u, kStrStateGAddr) ||
                       isAnimName(detail::ptrOf(mActor), 0u, 1u, kStrStateHAddr)) {
                actor = detail::ptrOf(mActor);
                if (matchActorSubName(actor, 0u) &&
                    ((detail::readField<u32>(actor, 0x83c) >> 3) & 1u) == 0u) {
                    botw::abi::call<void>(kRequestAsLowerAddr, detail::ptrOf(mActor),
                                          detail::globalPtr(kStrStateBAddr), 0u, neg_one);
                    mAimLowerActive = 0u;
                } else {
                    const f32 angle_deg = getSignedAngleDiffDeg(detail::ptrOf(mActor));
                    botw::abi::call<void>(kSetAsFloatParamAddr,
                                          detail::readPtr(detail::ptrOf(mActor), 0x394), 6u, 0u,
                                          angle_deg);
                    botw::abi::call<void>(kRequestAsLowerAddr, detail::ptrOf(mActor),
                                          detail::globalPtr(kStrStateEAddr), 0u, neg_one);
                }
            } else if (isAnimName(detail::ptrOf(mActor), 0u, 1u, kStrStateBAddr) ||
                       isAnimName(detail::ptrOf(mActor), 0u, 1u, kStrStateEAddr)) {
                if (botw::abi::call<u32>(kCheckAsStateAddr,
                                         detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                         1u) != 0u) {
                    botw::abi::call<void>(kStopAsLowerAddr, detail::ptrOf(mActor), neg_one);
                }
            }
        }

        if (matchActorSubName(detail::ptrOf(mActor), 6u)) {
            botw::abi::call<void>(kOnZoraRideSub6Addr, detail::ptrOf(mActor));
        }
    }

    if (matchActorSubName(detail::ptrOf(mActor), 1u)) {
        bool skip_enter_aim = false;
        if (checkTagA(detail::ptrOf(mActor), 1u)) {
            if (!in_state_a) {
                skip_enter_aim = true;
            } else {
                botw::GuestLocal<std::array<be<u32>, 2>> keys_b(loadKeyPair(kEventKeysBAddr));
                if (botw::abi::call<u32>(kCheckAsTriggerAddr,
                                         detail::readPtr(detail::ptrOf(mActor), 0x394), 0x2du, 0u,
                                         1u, 1u, keys_b.ptr(), 1u) == 0u) {
                    skip_enter_aim = true;
                }
            }
        }

        if (!skip_enter_aim &&
            botw::abi::call<u32>(kCheckActionHoldAddr, detail::ptrOf(mActor)) != 0u) {
            actor = detail::ptrOf(mActor);
            const bool allowed = botw::abi::call<u32>(kCheckPlayerSpecialAAddr, actor) != 0u ||
                                 botw::abi::call<u32>(kCheckPlayerSpecialBAddr, actor) != 0u;
            if (allowed) {
                updateAimAngle(detail::ptrOf(mActor), 1u, this, zero);
                botw::abi::call<void>(kRequestAsUpperAddr, detail::ptrOf(mActor),
                                      detail::globalPtr(kStrStateAAddr), 0u, neg_one);
                botw::abi::call<void>(kRequestAsLowerAddr, detail::ptrOf(mActor),
                                      detail::globalPtr(kStrStateAAddr), 0u, neg_one);

                actor = detail::ptrOf(mActor);
                detail::writeField<u32>(actor, 0x83c,
                                        detail::readField<u32>(actor, 0x83c) | 0x01000000u);
                actor = detail::ptrOf(mActor);
                detail::writeField<u32>(actor, 0x8e0,
                                        detail::readField<u32>(actor, 0x8e0) | 0x02000000u);
                actor = detail::ptrOf(mActor);
                detail::writeField<u32>(actor, 0x8e4,
                                        detail::readField<u32>(actor, 0x8e4) | 0x80000000u);
                actor = detail::ptrOf(mActor);
                detail::writeField<u32>(actor, 0x8e4,
                                        detail::readField<u32>(actor, 0x8e4) & ~0x10u);
            }
        }

        botw::GuestLocal<sead::SafeString> empty_ss;
        initGuestSafeStringWithVtbl(*empty_ss, kEmptyCharAddr);
        botw::GuestLocal<std::array<be<u32>, 2>> keys_c(loadKeyPair(kEventKeysCAddr));
        const f32 one = detail::readGlobal<f32>(kOneF32Addr);
        const bool trigger_c =
            botw::abi::call<u32>(kCheckAsTriggerAddr, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                 3u, empty_ss.ptr(), 1u, 1u, keys_c.ptr(), 1u) != 0u;
        if (trigger_c) {
            botw::abi::call<void>(kClearActionNameAddr, detail::ptrOf(mActor), empty_ss.ptr());
            actor = detail::ptrOf(mActor);
            const u32 slot = botw::abi::call<u32>(kGetActionSlotAddr, actor);
            botw::abi::call<void>(kTriggerActionEventAddr, actor, slot, 0u, empty_ss.ptr(), 0u, 1u,
                                  one, one);
        } else {
            botw::GuestLocal<std::array<be<u32>, 2>> keys_d(loadKeyPair(kEventKeysDAddr));
            if (botw::abi::call<u32>(kCheckAsTriggerAddr,
                                     detail::readPtr(detail::ptrOf(mActor), 0x394), 3u, 0u, 1u, 1u,
                                     keys_d.ptr(), 1u) != 0u) {
                actor = detail::ptrOf(mActor);
                const u32 slot = botw::abi::call<u32>(kGetActionSlotAddr, actor);
                botw::GuestLocal<ZoraRideActionDispatchParams> dispatch{};
                dispatch->flag0 = 1u;
                dispatch->mode = 0u;
                dispatch->rateA = one;
                dispatch->rateB = one;
                dispatch->index = -1;
                dispatch->flag14 = 0u;
                dispatch->flag18 = 1u;
                dispatch->flag1c = 1u;
                dispatch->flag20 = 0u;
                dispatch->flag24 = 1u;
                dispatch->flag28 = 0u;
                botw::abi::call<void>(kDispatchActionAddr, actor, slot, dispatch.ptr());
            }
        }

        updateAimAngle(detail::ptrOf(mActor), 0u, this, zero);
        if (botw::abi::call<u32>(kCheckAsStateAddr, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                 1u, 1u) != 0u) {
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x8e0,
                                    detail::readField<u32>(actor, 0x8e0) & ~0x02000000u);
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x8e4,
                                    detail::readField<u32>(actor, 0x8e4) & ~0x80000000u);
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x10u);
            botw::abi::call<void>(kApplyAsStateIfReadyAddr, detail::ptrOf(mActor), 1u);
            botw::abi::call<void>(kStopAsLowerAddr, detail::ptrOf(mActor), neg_one);
        }
    } else if (isAnimName(detail::ptrOf(mActor), 1u, 1u, kStrStateAAddr)) {
        if (botw::abi::call<u32>(kCheckSensorCondAddr, detail::ptrOf(mActor), 1u, 1u) != 0u) {
            botw::abi::call<void>(kApplyAsStateIfReadyAddr, detail::ptrOf(mActor), 1u);
            botw::abi::call<void>(kStopAsLowerAddr, detail::ptrOf(mActor), neg_one);
        }
    }

    if (checkTagA(detail::ptrOf(mActor), 1u)) {
        actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::SafeString> target_ss;
        void* target = botw::abi::call<void*>(kMakeAnimSafeStringAddr, target_ss.ptr(),
                                              detail::globalPtr(kStrAnimPairCheckAddr), 0u);
        void* cur = botw::abi::call<void*>(kGetAsNameAddr, detail::readPtr(actor, 0x394), 1u, 1u);
        const bool equal = botw::abi::call<u32>(kSafeStringEqualsAddr, cur, target) != 0u;
        botw::abi::call<void>(kDestroyTrivialObjectAddr, target_ss.ptr(), 2u);
        if (equal &&
            botw::abi::call<u32>(kCheckAsStateAddr, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                 1u, 1u) != 0u) {
            botw::abi::call<void>(kApplyAsStateIfReadyAddr, detail::ptrOf(mActor), 1u);
        }
    }
#endif
}

void PlayerZoraRide::loadParams_() {
    getStaticParam(&mLowerAngleWaitTime_s, "LowerAngleWaitTime");
    getStaticParam(&mAimAngleAddApplyAngle_s, "AimAngleAddApplyAngle");
    getStaticParam(&mAimAngleAdd_s, "AimAngleAdd");
    getStaticParam(&mAimAngleAddApplySpeed_s, "AimAngleAddApplySpeed");
}

bool PlayerZoraRide::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900dcu, 0x10491180u, 0x101dddf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ddde8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dddd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dddc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dddb8u>>(type);
}

bool PlayerZoraRide::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cfc63c, &PlayerZoraRide::enter_);
BOTW_EXPORT(0x02cfc8b0, &PlayerZoraRide::calc_);
BOTW_EXPORT(0x02cfea1c, &PlayerZoraRide::isChangeable);
BOTW_EXPORT(0x02cfe3b4, &PlayerZoraRide::loadParams_);

BOTW_EXPORT(0x02cfe888, &PlayerZoraRide::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cfe9c8, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02d30f5c, &ai_PlayerZoraRide_calc_02d30f5c);

} // namespace uking::action
