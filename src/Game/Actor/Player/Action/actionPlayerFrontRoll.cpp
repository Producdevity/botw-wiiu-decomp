// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerFrontRoll.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Player/Action/actionPlayerAction.h"

#include <array>
#include <cmath>
#include <cstring>

namespace uking::action {

namespace {

const char* frontRollRodataStr(u32 guest_addr, const char* fallback) {
#if BOTW_GUEST_LAYOUT
    (void)fallback;
    return detail::globalPtr<const char>(guest_addr);
#else
    (void)guest_addr;
    return fallback;
#endif
}

void copyRawF32Field(void* base, s32 offset, const be<f32>& src) {
#if BOTW_GUEST_LAYOUT
    std::memcpy(detail::fieldPtr<u8>(base, offset), &src, sizeof(u32));
#else
    (void)base;
    (void)offset;
    (void)src;
#endif
}

void copySafeStringFrontRoll(sead::BufferedSafeString& dst, const sead::SafeString& src) {
#if BOTW_GUEST_LAYOUT
    const u32 dst_addr = dst.mStringTop.raw();
    src.callAssureTermination();
    const u32 src_addr = src.mStringTop.raw();
    if (dst_addr == src_addr)
        return;
    src.callAssureTermination();
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    const auto* scan = detail::globalPtr<const u8>(src_addr);
    s32 len = 0;
    if (*scan != nul) {
        while (true) {
            ++len;
            if (len > sead::SafeString::kMaxLength) {
                len = 0;
                break;
            }
            ++scan;
            if (*scan == nul)
                break;
        }
    }
    const s32 buf_size = static_cast<s32>(dst.mBufferSize);
    if (len >= buf_size)
        len = static_cast<s32>(static_cast<u32>(buf_size) - 1u);
    botw::abi::call<void>(0x04004fd0u, dst_addr, src_addr, static_cast<u32>(len), 0u);
    *detail::globalPtr<u8>(dst_addr + static_cast<u32>(len)) = nul;
#else
    dst.assignCopy(src);
#endif
}

bool checkFrontRollExtraCond(void* actor) {
    if (botw::abi::call<s32>(0x02de4280u, detail::readPtr<u8>(actor, 0x1298), 13) == 0)
        return true;
    if (detail::vcallAt<s32>(actor, 0xe8, 0x654) != 0)
        return true;
    if (((detail::readField<u32>(actor, 0x840) >> 13) & 1u) != 0u)
        return true;
    return detail::vcallAt<s32>(actor, 0xe8, 0x594) != 0;
}

void applyRollAngleAndAS(void* actor) {
    const u32 ang = botw::abi::call<u32>(0x037cd5acu, detail::fieldPtr<u8>(actor, 0x12ec));
    const f32 deg = static_cast<f32>(static_cast<s32>(ang)) * detail::readGlobal<f32>(0x1058039cu);
    botw::abi::call<void>(0x03713060u, detail::readPtr<u8>(actor, 0x394), 9u, 0u, deg);
    botw::abi::call<void>(0x02d4ad40u, actor, frontRollRodataStr(0x101cef18u, "FrontRoll"), 1u,
                          -1.0f);
    detail::writeField<f32>(actor, 0x12b8, 1.0f);
}

u32 calcTargetAngle2D(f32 dx, f32 dz) {
    if (dz == 0.0f && dx == 0.0f)
        return 0u;
    if (!(dz < 0.0f)) {
        if (!(dx < 0.0f)) {
            if (!(dz < dx))
                return static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, dx / dz));
            return 0x40000000u - static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, dz / dx));
        }
        if (!(dz < -dx))
            return static_cast<u32>(-botw::abi::call<s32>(0x030ab9a0u, -(dx / dz)));
        return 0xc0000000u + static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, -(dz / dx)));
    }
    if (!(dx < 0.0f)) {
        if (!(-dz < dx))
            return 0x80000000u - static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, -(dx / dz)));
        return 0x40000000u + static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, -(dz / dx)));
    }
    if (!(dz > dx))
        return 0x80000000u + static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, dx / dz));
    return 0xc0000000u - static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, dz / dx));
}

} // namespace

void PlayerFrontRoll::enter_(ksys::act::ai::InlineParamPack* params) {
    void* actor = detail::ptrOf(mActor);
    const bool had_bit_12 = ((detail::readField<u32>(actor, 0x8dc) >> 12) & 1u) != 0u;
    reinterpret_cast<PlayerAction*>(this)->enter_(params);

    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 4u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 8u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 4u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x10000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x200u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x40000000u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e0, detail::readField<u32>(actor, 0x8e0) | 0x80u);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8e4, detail::readField<u32>(actor, 0x8e4) | 0x80000000u);

    botw::GuestLocal<ksys::act::ai::GhsPmf> enter_pmf(
        botw::global_at<ksys::act::ai::GhsPmf, 0x101cee98u>());
    const u8 set_res = botw::abi::call<u8>(
        0x03712d8cu, detail::readPtr<u8>(detail::ptrOf(mActor), 0x394), 2u, 0u, enter_pmf.ptr());
    if (set_res == 1u) {
        if (detail::vcallAt<s32>(detail::ptrOf(mActor), 0xe8, 0x65c) != 0) {
            if (u8* g = detail::readGlobalPtr<u8>(0x10469978u))
                botw::abi::call<void>(0x02ebccb8u, g);
        }
        botw::abi::call<void>(0x02d4b72cu, detail::ptrOf(mActor), -1.0f);
        auto* src_str = botw::abi::call<sead::SafeString*>(0x02d331b4u, detail::ptrOf(mActor), 0u);
        auto* dst_str = detail::fieldPtr<sead::BufferedSafeString>(detail::ptrOf(mActor), 0x948);
        if (dst_str)
            copySafeStringFrontRoll(*dst_str, *src_str);
    }

    if (u8* rb = botw::abi::call<u8*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x0344a830u, rb,
                              detail::readField<u32>(detail::ptrOf(mActor), 0x1704));
    }

    const f32 energy_dec = static_cast<f32>(*detail::ptrOf(mEnergyDec_s));
    botw::abi::call<void>(0x02d908b4u, detail::ptrOf(mActor), energy_dec);

    actor = detail::ptrOf(mActor);
    if (checkFrontRollExtraCond(actor) && botw::abi::call<s32>(0x02d8a680u, actor) == 0 &&
        (((detail::readField<u32>(detail::ptrOf(mActor), 0x840) >> 8) & 1u) == 0u ||
         detail::readField<u8>(detail::ptrOf(mActor), 0x901) != 0u) &&
        !had_bit_12) {
        actor = detail::ptrOf(mActor);
        botw::abi::call<void>(0x02d66930u, actor, detail::fieldPtr<u8>(actor, 0x16a0));
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x1694, detail::readField<u32>(actor, 0x16a0));
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
        applyRollAngleAndAS(detail::ptrOf(mActor));
    } else {
        actor = detail::ptrOf(mActor);
        if (checkFrontRollExtraCond(actor)) {
            botw::GuestLocal<sead::SafeString> empty_key(
                sead::SafeString::fromGuestAddr(0x101cef10u));
            botw::abi::call<void>(0x0370ee34u, detail::readPtr<u8>(detail::ptrOf(mActor), 0x394),
                                  0x30u, empty_key.ptr(), 0u);
        }

        botw::GuestLocal<be<u32>> stick_ang(0u);
        botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), stick_ang.ptr());
        const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
        botw::GuestLocal<be<u32>> diff(
            (detail::readField<u32>(detail::ptrOf(mActor), 0x16a0) - static_cast<u32>(*stick_ang)) &
            mask);
        botw::GuestLocal<be<u32>> thresh(mask & 0x20000000u);
        const s32 roll_dir =
            botw::abi::call<s32>(0x02d69d4cu, detail::ptrOf(mActor), diff.ptr(), thresh.ptr());
        detail::writeField<u8>(detail::ptrOf(mActor), 0x90c, static_cast<u8>(roll_dir));

        if (roll_dir == 0) {
            detail::writeField<u32>(detail::ptrOf(mActor), 0x12ec, 0u);
            botw::GuestLocal<be<u32>> out(0u);
            botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), out.ptr());
            detail::writeField<u32>(detail::ptrOf(mActor), 0x1694, static_cast<u32>(*out));
            detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
            applyRollAngleAndAS(detail::ptrOf(mActor));
        } else {
            const u8 dir_byte = detail::readField<u8>(detail::ptrOf(mActor), 0x90c);
            if (dir_byte == 2u) {
                const u32 offset_ang = mask & 0x40000000u;
                detail::writeField<u32>(detail::ptrOf(mActor), 0x12ec, offset_ang);
                botw::GuestLocal<be<u32>> out(offset_ang);
                botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), out.ptr());
                detail::writeField<u32>(detail::ptrOf(mActor), 0x1694,
                                        (static_cast<u32>(*out) + offset_ang) & mask);
                detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
                applyRollAngleAndAS(detail::ptrOf(mActor));
            } else if (dir_byte == 3u) {
                const u32 offset_ang = mask & 0xc0000000u;
                detail::writeField<u32>(detail::ptrOf(mActor), 0x12ec, offset_ang);
                botw::GuestLocal<be<u32>> out(offset_ang);
                botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), out.ptr());
                detail::writeField<u32>(detail::ptrOf(mActor), 0x1694,
                                        (static_cast<u32>(*out) - (mask & 0x40000000u)) & mask);
                detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
                applyRollAngleAndAS(detail::ptrOf(mActor));
            } else {
                detail::writeField<u32>(detail::ptrOf(mActor), 0x12ec, 0x80000000u);
                botw::GuestLocal<be<u32>> out(0x80000000u);
                botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), out.ptr());
                detail::writeField<u32>(detail::ptrOf(mActor), 0x1694,
                                        (static_cast<u32>(*out) + 0x80000000u) & mask);
                detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(0u));
                applyRollAngleAndAS(detail::ptrOf(mActor));
            }
        }
    }

    actor = detail::ptrOf(mActor);
    detail::writeField<f32>(actor, 0x12cc, 1.0f);
    detail::writeField<f32>(actor, 0x12c8, 0.0f);
    detail::writeField<f32>(actor, 0x12d0, 0.0f);
}

void PlayerFrontRoll::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x900) != 0u && detail::readField<u8>(actor, 0x12a8) != 0u) {
        u8* env_mgr = detail::readGlobalPtr<u8>(0x1046ce48u);
        if (botw::abi::call<s32>(0x031726fcu, env_mgr, 1u) == 0) {
            botw::GuestLocal<std::array<u8, 0x0c>> link_buf{};
            if (botw::abi::call<s32>(0x031727e4u, detail::readGlobalPtr<u8>(0x1046ce48u), 1u, 0u,
                                     link_buf.ptr()->data()) != 0) {
                u8* sub = botw::abi::call<u8*>(0x030e3a9cu, link_buf.ptr()->data());
                actor = detail::ptrOf(mActor);
                const f32 dx =
                    detail::readField<f32>(sub, 0x0c) - detail::readField<f32>(actor, 0x1238);
                const f32 dz =
                    detail::readField<f32>(sub, 0x2c) - detail::readField<f32>(actor, 0x1240);
                const u32 ang = calcTargetAngle2D(dx, dz);
                botw::GuestLocal<be<u32>> a1(ang);
                botw::GuestLocal<be<u32>> a2(ang);
                botw::abi::call<void>(0x02d66930u, detail::ptrOf(mActor), a1.ptr());
                botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), a2.ptr());
                const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
                actor = detail::ptrOf(mActor);
                detail::writeField<u32>(
                    actor, 0x1694,
                    (static_cast<u32>(*a2) + detail::readField<u32>(actor, 0x12ec)) & mask);
            }
            botw::abi::call<void>(0x031f9d70u, link_buf.ptr()->data(), 2u);
        }
    }

    actor = detail::ptrOf(mActor);
    u8* vec_out = botw::abi::call<u8*>(0x0370eda4u, detail::readPtr<u8>(actor, 0x394));
    const f32 len = botw::abi::call<f32>(0x03c6fcf0u, vec_out);
    actor = detail::ptrOf(mActor);
    const f32 speed_1ae4 = len * detail::readField<f32>(actor, 0x12b8);
    detail::writeField<f32>(actor, 0x1ae4, speed_1ae4);
    detail::writeField<f32>(actor, 0x1ae8, speed_1ae4);

    botw::GuestLocal<be<u32>> ang_in(detail::readField<u32>(detail::ptrOf(mActor), 0x1694));
    botw::GuestLocal<be<u32>> ang_diff;
    botw::abi::call<void>(0x02d817bcu, detail::ptrOf(mActor), ang_diff.ptr(), ang_in.ptr());
    const u32 ang_s32 = botw::abi::call<u32>(0x037cd5acu, ang_diff.ptr());
    f32 ang_deg =
        static_cast<f32>(static_cast<s32>(ang_s32)) * detail::readGlobal<f32>(0x1058039cu);
    if (ang_deg > 180.0f)
        ang_deg -= 360.0f;

    const f32 dec_by_ang = static_cast<f32>(*detail::ptrOf(mSpeedDecByAngle_s));
    const f32 neg_delta = -(dec_by_ang * ang_deg);
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    u8* world_mgr = detail::readGlobalPtr<u8>(0x1047c258u);
    u8* dt_ptr =
        detail::readPtr<u8>(world_mgr, 0xc0 + static_cast<s32>((slot < 3u ? slot : 0u) * 4u));
    const f32 dt = detail::readField<f32>(dt_ptr, 0);
    f32 cur_spd = std::fmaf(neg_delta, dt, detail::readField<f32>(detail::ptrOf(mActor), 0x12b8));
    if (cur_spd < 0.0f) {
        cur_spd = 0.0f;
    } else if (cur_spd > 1.0f) {
        cur_spd = 1.0f;
    }
    detail::writeField<f32>(detail::ptrOf(mActor), 0x12b8, cur_spd);

    if (botw::abi::call<s32>(0x0370e3bcu, detail::readPtr<u8>(detail::ptrOf(mActor), 0x394), 0u,
                             0u) != 0) {
        setFinished();
    } else {
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf(
            botw::global_at<ksys::act::ai::GhsPmf, 0x101ceea0u>());
        const s32 res =
            botw::abi::call<s32>(0x0370f324u, detail::readPtr<u8>(detail::ptrOf(mActor), 0x394), 2u,
                                 0u, 0u, 0u, pmf.ptr(), 1u);
        if (res != 0 || detail::readField<u8>(this, 0x10) != 0u) {
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x8dc,
                                    detail::readField<u32>(actor, 0x8dc) | 0x8000000u);
            if (botw::abi::call<s32>(0x02d69ce8u, detail::ptrOf(mActor)) != 0) {
                actor = detail::ptrOf(mActor);
                detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 1u);
            }
            detail::writeField<u8>(this, 0x10, static_cast<u8>(1u));
        }
    }

    botw::abi::call<void>(0x02da383cu, detail::ptrOf(mActor));
    actor = detail::ptrOf(mActor);
    if (((detail::readField<u32>(actor, 0x840) >> 8) & 1u) != 0u &&
        detail::readField<u8>(actor, 0x901) == 0u) {
        botw::abi::call<void>(0x02d9cfecu, actor);
        actor = detail::ptrOf(mActor);
    }

    if (detail::vcallAt<s32>(actor, 0xe8, 0x59c) != 0) {
        botw::abi::call<void>(0x02d8ba7cu, detail::ptrOf(mActor), 0u);
        if (botw::abi::call<s32>(0x02d8a680u, detail::ptrOf(mActor)) != 0)
            botw::abi::call<void>(0x02d9cfecu, detail::ptrOf(mActor));
    }

    if (u8* rb = botw::abi::call<u8*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::GuestLocal<sead::Vector3f> vel;
        if (botw::abi::call<s32>(0x0344a538u, rb, vel.ptr()) != 0) {
            void* a = detail::ptrOf(mActor);
            copyRawF32Field(a, 0x12c8, vel->x);
            copyRawF32Field(a, 0x12cc, vel->y);
            copyRawF32Field(a, 0x12d0, vel->z);
        }
        botw::abi::call<void>(0x02d89598u, detail::ptrOf(mActor), 0u,
                              detail::readField<f32>(detail::ptrOf(mActor), 0x12cc));
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

void PlayerFrontRoll::loadParams_() {
    getStaticParam(&mEnergyDec_s, "EnergyDec");
    getStaticParam(&mSpeedDecByAngle_s, "SpeedDecByAngle");
}

bool PlayerFrontRoll::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff08u, 0x10490fa8u, 0x101ceee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ceed8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ceec8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ceeb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ceea8u>>(type);
}

void PlayerFrontRoll::leave_() {
    detail::writeField<u8>(detail::ptrOf(mActor), 0xfc4, static_cast<u8>(0u));
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x1700);
    botw::abi::call<void>(0x0344a830u, res_1, val_2);
}

bool PlayerFrontRoll::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c8ea48, &PlayerFrontRoll::enter_);
BOTW_EXPORT(0x02c8f180, &PlayerFrontRoll::calc_);
BOTW_EXPORT(0x02c8f8d0, &PlayerFrontRoll::leave_);
BOTW_EXPORT(0x02c8fdfc, &PlayerFrontRoll::isChangeable);
BOTW_EXPORT(0x02c8f920, &PlayerFrontRoll::loadParams_);

BOTW_EXPORT(0x02c8fc68, &PlayerFrontRoll::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c8fda8, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c8e9d8, &constructActionWithPad<PlayerFrontRoll, 0x101cef54u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
