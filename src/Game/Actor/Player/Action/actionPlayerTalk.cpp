// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerTalk.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kTalkQueryGlobalAddr = 0x1046407cu;
constexpr u32 kDefaultTargetPosAddr = 0x10549dd0u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;
constexpr u32 kAngleMaskAddr = 0x1031c9f4u;
constexpr u32 kTurnScaleAddr = 0x1058039cu;
constexpr u32 kRadToUnitScaleAddr = 0x101db100u;
constexpr u32 kIntToDoubleBiasAddr = 0x101db108u;
constexpr u32 kBlendTimeAddr = 0x101db110u;
constexpr u32 kTurnThresholdAddr = 0x101db114u;
constexpr u32 kTimerResetBitsAddr = 0x101db118u;
constexpr u32 kResetUpRateAddr = 0x101db18cu;
constexpr u32 kDefaultStrAddr = 0x101db190u;
constexpr u32 kTalkStrAddr = 0x101db198u;
constexpr u32 kTalkHelloStrAddr = 0x101db1a0u;
constexpr u32 kDemoWaitStrAddr = 0x101db1acu;
constexpr u32 kSwimWaitStrAddr = 0x101db1b8u;
constexpr u32 kDemoTurnStrAddr = 0x101db1c4u;

constexpr u32 kQueryTalkTargetAddr = 0x032bd65cu;
constexpr u32 kAtan2fAddr = 0x04210e90u;
constexpr u32 kAngleToUnitAddr = 0x0421184cu;
constexpr u32 kGetActorAngleAddr = 0x02d5a5d8u;
constexpr u32 kWrapAngleSignedAddr = 0x037cd5acu;
constexpr u32 kSetAsFloatParamAddr = 0x03713060u;
constexpr u32 kSetAsStringParamAddr = 0x0370ee34u;
constexpr u32 kGetAsStringAddr = 0x0370e458u;
constexpr u32 kIsAsFinishedAddr = 0x0370e3bcu;
constexpr u32 kGetAsRotDeltaAddr = 0x0370edecu;
constexpr u32 kRequestAsAddr = 0x02d4ad40u;
constexpr u32 kRequestAsUpperAddr = 0x02d4b14cu;
constexpr u32 kStopUpperAsAddr = 0x02d4b3d4u;
constexpr u32 kFaceTargetAngleAddr = 0x02d4db2cu;
constexpr u32 kRotateYawAddr = 0x02d68564u;
constexpr u32 kAlignUpAxisAddr = 0x02d68cecu;
constexpr u32 kUpdateTalkTailAddr = 0x02d6b514u;
constexpr u32 kUpdateHeldTalkAddr = 0x02d7a668u;
constexpr u32 kGetPhysicsCtrlAddr = 0x037966a8u;
constexpr u32 kResetPhysicsTalkAddr = 0x0344a064u;
constexpr u32 kIsHeldActorSpecialAddr = 0x02d33884u;
constexpr u32 kIsPlayerZoraRideAddr = 0x02da2a88u;
constexpr u32 kGetPlayerRideAsNameAddr = 0x02d331b4u;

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

bool safeStringContainsGuest(const sead::SafeString& lhs, u32 needle_addr) {
    botw::GuestLocal<sead::SafeString> needle(sead::SafeString::fromGuestAddr(needle_addr));
    const u8 nul = *botw::guest_to_host<u8>(kEmptyCharAddr);
    lhs.callAssureTermination();
    const u8* lhs_ptr = botw::guest_to_host<const u8>(lhs.mStringTop.raw());
    s32 lhs_len = 0;
    while (lhs_ptr[lhs_len] != nul) {
        ++lhs_len;
        if (lhs_len > sead::SafeString::kMaxLength) {
            lhs_len = 0;
            break;
        }
    }
    needle->callAssureTermination();
    const u8* needle_ptr = botw::guest_to_host<const u8>(needle->mStringTop.raw());
    s32 needle_len = 0;
    while (needle_ptr[needle_len] != nul) {
        ++needle_len;
        if (needle_len > sead::SafeString::kMaxLength) {
            needle_len = 0;
            break;
        }
    }
    const s32 limit = lhs_len - needle_len;
    if (limit < 0)
        return false;
    for (s32 i = 0; i <= limit; ++i) {
        botw::GuestLocal<sead::SafeString> sub(
            sead::SafeString::fromGuestAddr(lhs.mStringTop.raw() + static_cast<u32>(i)));
        sub->callAssureTermination();
        sub->callAssureTermination();
        const u32 sub_raw = sub->mStringTop.raw();
        needle->callAssureTermination();
        const u32 needle_raw = needle->mStringTop.raw();
        if (sub_raw == needle_raw || needle_len <= 0)
            return true;
        const u8* sub_ptr = botw::guest_to_host<u8>(sub_raw);
        const u8* cmp_ptr = botw::guest_to_host<u8>(needle_raw);
        s32 remaining = needle_len;
        bool matched = false;
        for (s32 k = 0;; ++k) {
            if (sub_ptr[k] != cmp_ptr[k])
                break;
            if (sub_ptr[k] == nul) {
                matched = true;
                break;
            }
            --remaining;
            if (remaining == 0) {
                matched = true;
                break;
            }
        }
        if (matched)
            return true;
    }
    return false;
}

bool matchesRideAsName(const ksys::act::ai::ActionBase* self) {
    if (botw::abi::call<u32>(kIsPlayerZoraRideAddr, detail::ptrOf(self->mActor)) == 0u)
        return false;
    const void* actor = detail::ptrOf(self->mActor);
    const auto* ride_name =
        botw::abi::call<const sead::SafeString*>(kGetPlayerRideAsNameAddr, actor, 1u);
    const auto* actor_name = detail::fieldPtr<const sead::SafeString>(actor, 0x91c);
    return safeStringsEqual(*actor_name, *ride_name);
}

bool currentAsEquals(const void* actor, u32 str_addr, u32 slot_a = 0u, u32 slot_b = 0u) {
    const auto* as_name = botw::abi::call<const sead::SafeString*>(
        kGetAsStringAddr, detail::readPtr<void>(actor, 0x394), slot_a, slot_b);
    return safeStringsEqualGuest(*as_name, str_addr);
}

u32 computeTargetAngle(const void* actor, const std::array<be<u32>, 3>& target_pos) {
    const f32 target_x = std::bit_cast<f32>(static_cast<u32>(target_pos[0]));
    const f32 target_z = std::bit_cast<f32>(static_cast<u32>(target_pos[2]));
    const f32 actor_x = std::bit_cast<f32>(detail::readField<u32>(actor, 0x1238));
    const f32 actor_z = std::bit_cast<f32>(detail::readField<u32>(actor, 0x1240));
    const f32 dx = target_x - actor_x;
    const f32 dz = target_z - actor_z;
    const f32 angle = botw::abi::call<f32>(kAtan2fAddr, dx, dz);
    const f32 scale = std::bit_cast<f32>(detail::readGlobal<u32>(kRadToUnitScaleAddr));
    return static_cast<u32>(botw::abi::call<u64>(kAngleToUnitAddr, angle * scale) & 0xffffffffull);
}

f32 computeDeltaTurnAngle(const void* actor, u32 target_angle) {
    botw::GuestLocal<be<u32>> cur_angle;
    botw::abi::call<void>(kGetActorAngleAddr, actor, cur_angle.ptr());
    const u32 mask = detail::readGlobal<u32>(kAngleMaskAddr);
    botw::GuestLocal<be<u32>> delta((target_angle - static_cast<u32>(*cur_angle)) & mask);
    const s32 wrapped = botw::abi::call<s32>(kWrapAngleSignedAddr, delta.ptr());
    const u64 bits =
        (0x43300000ull << 32) | static_cast<u64>(static_cast<u32>(wrapped) ^ 0x80000000u);
    f64 as_double = 0.0;
    std::memcpy(&as_double, &bits, sizeof(as_double));
    const f64 bias = std::bit_cast<f64>(detail::readGlobal<u64>(kIntToDoubleBiasAddr));
    const f32 scale = std::bit_cast<f32>(detail::readGlobal<u32>(kTurnScaleAddr));
    return static_cast<f32>(as_double - bias) * scale;
}

void requestAsIfDifferent(const ksys::act::ai::ActionBase* self, u32 str_addr, f32 blend_time) {
    if (!currentAsEquals(detail::ptrOf(self->mActor), str_addr)) {
        botw::abi::call<void>(kRequestAsAddr, detail::ptrOf(self->mActor),
                              botw::guest_to_host<const char>(str_addr), 1u, blend_time);
    }
}

void writeResetTimers(void* actor) {
    const u32 reset_bits = detail::readGlobal<u32>(kTimerResetBitsAddr);
    detail::writeField<u32>(actor, 0x1ae4, reset_bits);
    detail::writeField<u32>(actor, 0x1ae8, reset_bits);
}
#endif

} // namespace

bool PlayerTalk::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490084u, 0x10491128u, 0x101db0f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101db0e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101db0d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101db0c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101db0b0u>>(type);
}

void PlayerTalk::loadParams_() {
#if BOTW_GUEST_LAYOUT
    botw::GuestCString name("GreetingType");
    botw::GuestLocal<sead::SafeString> key(name.cstr());
    const auto* fallback = botw::abi::call<const sead::SafeString*>(kGetDefaultString);
    botw::GuestLocal<ksys::act::ai::GhsPmf> getter(ksys::act::ai::GhsPmf{0, -1, 0x030ec1b8u});
    getDynamicParamImpl<0x02ce96e4u, true>(&mGreetingType_d, key.ptr(), getter.ptr(), fallback);
#else
    getDynamicParam(&mGreetingType_d, "GreetingType");
#endif
}

void PlayerTalk::enter_(ksys::act::ai::InlineParamPack* params) {
#if BOTW_GUEST_LAYOUT
    void* actor = detail::ptrOf(mActor);
    const u32 saved_flag_bit = (detail::readField<u32>(actor, 0x8e4) >> 1) & 1u;
    const u32 saved_state = detail::vcallAt<u32>(actor, 0xe8, 0x5e4);
    PlayerAction::enter_(params);

    if (safeStringsEqualGuest(mGreetingType_d, 0x101db144u)) {
        const u8* talk_mgr = detail::readGlobalPtr<u8>(kTalkQueryGlobalAddr);
        const u16 talk_flag = detail::readField<u16>(talk_mgr, 0xe8);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, static_cast<u8>(talk_flag & 1u));
    } else {
        const bool has_greeting = safeStringContainsGuest(mGreetingType_d, 0x101db11cu);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, static_cast<u8>(has_greeting));
    }

    botw::GuestLocal<std::array<be<u32>, 3>> target_pos;
    u8* talk_mgr = detail::readGlobalPtr<u8>(kTalkQueryGlobalAddr);
    if (botw::abi::call<s32>(kQueryTalkTargetAddr, talk_mgr + 0x74, target_pos.ptr()) != 0) {
        actor = detail::ptrOf(mActor);
        const u32 target_angle = computeTargetAngle(actor, *target_pos);
        const f32 turn_angle = computeDeltaTurnAngle(detail::ptrOf(mActor), target_angle);
        botw::abi::call<void>(kSetAsFloatParamAddr,
                              detail::readPtr<void>(detail::ptrOf(mActor), 0x394), 11u, 0u,
                              turn_angle);
    }

    const f32 blend_time = std::bit_cast<f32>(detail::readGlobal<u32>(kBlendTimeAddr));
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c) != 0u) {
        u32 as_addr = 0x101db12cu;
        if (botw::abi::call<u32>(kIsHeldActorSpecialAddr, detail::ptrOf(mActor)) != 0u)
            as_addr = 0x101db158u;
        botw::abi::call<void>(kRequestAsAddr, detail::ptrOf(mActor),
                              botw::guest_to_host<const char>(as_addr), 1u, blend_time);
        if (!matchesRideAsName(this)) {
            const u32 upper_addr = detail::readField<u8>(detail::ptrOf(mActor), 0x12a9) != 0u
                                       ? 0x101db138u
                                       : 0x101db124u;
            botw::abi::call<void>(kRequestAsUpperAddr, detail::ptrOf(mActor),
                                  botw::guest_to_host<const char>(upper_addr), 0u, blend_time);
        }
        actor = detail::ptrOf(mActor);
        detail::writeField<u8>(actor, 0x12a8, 1u);
        writeResetTimers(detail::ptrOf(mActor));
        return;
    }

    if (saved_flag_bit != 0u) {
        actor = detail::ptrOf(mActor);
        detail::writeField<u8>(actor, 0x12a8, 0u);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 2u);
        writeResetTimers(detail::ptrOf(mActor));
        return;
    }

    if (saved_state != 0u) {
        requestAsIfDifferent(this, 0x101db168u, blend_time);
        actor = detail::ptrOf(mActor);
        detail::writeField<u8>(actor, 0x12a8, 0u);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x400u);
        writeResetTimers(detail::ptrOf(mActor));
        return;
    }

    botw::GuestLocal<std::array<be<u32>, 3>> default_pos;
    std::memcpy(default_pos.ptr(), botw::guest_to_host<const void>(kDefaultTargetPosAddr),
                sizeof(*default_pos.ptr()));
    talk_mgr = detail::readGlobalPtr<u8>(kTalkQueryGlobalAddr);
    if (botw::abi::call<s32>(kQueryTalkTargetAddr, talk_mgr + 0x74, default_pos.ptr()) != 0) {
        actor = detail::ptrOf(mActor);
        const u32 target_angle = computeTargetAngle(actor, *default_pos);
        const f32 turn_angle = computeDeltaTurnAngle(detail::ptrOf(mActor), target_angle);
        const f32 threshold = std::bit_cast<f32>(detail::readGlobal<u32>(kTurnThresholdAddr));
        if (std::fabs(turn_angle) > threshold) {
            botw::abi::call<void>(kSetAsFloatParamAddr,
                                  detail::readPtr<void>(detail::ptrOf(mActor), 0x394), 6u, 0u,
                                  turn_angle);
            botw::abi::call<void>(kRequestAsAddr, detail::ptrOf(mActor),
                                  botw::guest_to_host<const char>(0x101db174u), 1u, blend_time);
        }
    }

    if (matchesRideAsName(this)) {
        requestAsIfDifferent(this, 0x101db180u, blend_time);
    } else if (!currentAsEquals(detail::ptrOf(mActor), 0x101db174u)) {
        const u32 next_as =
            detail::readField<u8>(detail::ptrOf(mActor), 0x12a9) != 0u ? 0x101db138u : 0x101db124u;
        requestAsIfDifferent(this, next_as, blend_time);
    }

    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 0u);
    writeResetTimers(detail::ptrOf(mActor));
#else
    (void)params;
#endif
}

void PlayerTalk::calc_() {
#if BOTW_GUEST_LAYOUT
    const f32 blend_time = std::bit_cast<f32>(detail::readGlobal<u32>(kBlendTimeAddr));
    writeResetTimers(detail::ptrOf(mActor));

    void* actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x12a8) != 0u &&
        detail::vcallAt<u32>(actor, 0xe8, 0x58c) == 0u) {
        void* phys = botw::abi::call<void*>(kGetPhysicsCtrlAddr, detail::ptrOf(mActor));
        if (phys != nullptr)
            botw::abi::call<void>(kResetPhysicsTalkAddr, phys);
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 0u);

        botw::GuestLocal<sead::Vector3f> up_axis;
        up_axis->x = 0.0f;
        up_axis->y = 1.0f;
        up_axis->z = 0.0f;
        const f32 up_rate = std::bit_cast<f32>(detail::readGlobal<u32>(kResetUpRateAddr));
        botw::abi::call<void>(kAlignUpAxisAddr, detail::ptrOf(mActor), up_axis.ptr(), up_rate);

        botw::GuestLocal<sead::SafeString> default_str(
            sead::SafeString::fromGuestAddr(kDefaultStrAddr));
        botw::abi::call<void>(kSetAsStringParamAddr,
                              detail::readPtr<void>(detail::ptrOf(mActor), 0x394), 59u,
                              default_str.ptr(), 0u);

        if (matchesRideAsName(this)) {
            requestAsIfDifferent(this, kDemoWaitStrAddr, blend_time);
        } else {
            botw::abi::call<void>(kStopUpperAsAddr, detail::ptrOf(mActor), 1u);
            botw::abi::call<void>(kRequestAsAddr, detail::ptrOf(mActor),
                                  botw::guest_to_host<const char>(kTalkStrAddr), 1u, blend_time);
        }
    }

    botw::GuestLocal<std::array<be<u32>, 3>> target_pos;
    std::memcpy(target_pos.ptr(), botw::guest_to_host<const void>(kDefaultTargetPosAddr),
                sizeof(*target_pos.ptr()));
    u8* talk_mgr = detail::readGlobalPtr<u8>(kTalkQueryGlobalAddr);
    if (botw::abi::call<s32>(kQueryTalkTargetAddr, talk_mgr + 0x74, target_pos.ptr()) != 0) {
        actor = detail::ptrOf(mActor);
        const u32 target_angle = computeTargetAngle(actor, *target_pos);
        botw::GuestLocal<be<u32>> target_angle_local(target_angle);
        if (currentAsEquals(detail::ptrOf(mActor), kSwimWaitStrAddr)) {
            botw::abi::call<void>(kFaceTargetAngleAddr, detail::ptrOf(mActor),
                                  target_angle_local.ptr(), -1, -1, blend_time);
        } else {
            const f32 turn_angle = computeDeltaTurnAngle(detail::ptrOf(mActor), target_angle);
            botw::abi::call<void>(kSetAsFloatParamAddr,
                                  detail::readPtr<void>(detail::ptrOf(mActor), 0x394), 11u, 0u,
                                  turn_angle);
            if (currentAsEquals(detail::ptrOf(mActor), kDemoTurnStrAddr)) {
                const auto* rot_delta = botw::abi::call<const sead::Vector3f*>(
                    kGetAsRotDeltaAddr, detail::readPtr<void>(detail::ptrOf(mActor), 0x394));
                botw::abi::call<void>(kRotateYawAddr, detail::ptrOf(mActor),
                                      static_cast<f32>(rot_delta->y));
                void* yaw_actor = detail::ptrOf(mActor);
                botw::GuestLocal<be<u32>> cur_yaw;
                botw::abi::call<void>(kGetActorAngleAddr, yaw_actor, cur_yaw.ptr());
                detail::writeField<u32>(yaw_actor, 0x1694, static_cast<u32>(*cur_yaw));
                if (botw::abi::call<u32>(kIsAsFinishedAddr,
                                         detail::readPtr<void>(detail::ptrOf(mActor), 0x394), 0u,
                                         0u) != 0u) {
                    if (matchesRideAsName(this)) {
                        botw::abi::call<void>(kRequestAsAddr, detail::ptrOf(mActor),
                                              botw::guest_to_host<const char>(kDemoWaitStrAddr), 1u,
                                              blend_time);
                    } else {
                        const u32 next_as =
                            detail::readField<u8>(detail::ptrOf(mActor), 0x12a9) != 0u
                                ? kTalkHelloStrAddr
                                : kTalkStrAddr;
                        botw::abi::call<void>(kRequestAsAddr, detail::ptrOf(mActor),
                                              botw::guest_to_host<const char>(next_as), 1u,
                                              blend_time);
                    }
                }
            }
        }
    }

    if (detail::readField<u8>(detail::ptrOf(mActor), 0x12a9) != 0u) {
        if (currentAsEquals(detail::ptrOf(mActor), kTalkHelloStrAddr, 1u, 1u) &&
            botw::abi::call<u32>(kIsAsFinishedAddr,
                                 detail::readPtr<void>(detail::ptrOf(mActor), 0x394), 1u,
                                 1u) != 0u) {
            botw::abi::call<void>(kRequestAsUpperAddr, detail::ptrOf(mActor),
                                  botw::guest_to_host<const char>(kTalkStrAddr), 0u, blend_time);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 0u);
        }
        if (currentAsEquals(detail::ptrOf(mActor), kTalkHelloStrAddr, 0u, 0u) &&
            botw::abi::call<u32>(kIsAsFinishedAddr,
                                 detail::readPtr<void>(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) != 0u) {
            botw::abi::call<void>(kRequestAsAddr, detail::ptrOf(mActor),
                                  botw::guest_to_host<const char>(kTalkStrAddr), 1u, blend_time);
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a9, 0u);
        }
    }

    botw::abi::call<void>(kUpdateTalkTailAddr, detail::ptrOf(mActor));
    if (!currentAsEquals(detail::ptrOf(mActor), kDemoTurnStrAddr))
        detail::setFinished(this);
    if (detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c) != 0u)
        botw::abi::call<void>(kUpdateHeldTalkAddr, detail::ptrOf(mActor));
#endif
}

void PlayerTalk::leave_() {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
    if (res_1 != 0) {
        u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
        if (res_2 == 0) {
            return;
        }
        botw::abi::call<void>(0x02d7a66cu, detail::ptrOf(mActor));
        return;
    } else {
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
        u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x58c);
        if (res_3 == 0) {
            return;
        }
        botw::abi::call<void>(0x02d7a66cu, detail::ptrOf(mActor));
        return;
    }
}

bool PlayerTalk::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ce7d98, &PlayerTalk::enter_);
BOTW_EXPORT(0x02ce888c, &PlayerTalk::calc_);
BOTW_EXPORT(0x02ce924c, &PlayerTalk::leave_);
BOTW_EXPORT(0x02ce99dc, &PlayerTalk::isChangeable);
BOTW_EXPORT(0x02ce92c0, &PlayerTalk::loadParams_);
BOTW_EXPORT(0x02ce989c, &PlayerTalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
