// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWeaponThrow.h"

#include <array>
#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct PlayerWeaponThrowActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x840 - 0x398);
    be<u32> mFlags840{};
    BOTW_PAD(0x844, 0x8dc - 0x844);
    be<u32> mFlags8dc{};
    be<u32> mFlags8e0{};
    BOTW_PAD(0x8e4, 0x1200);
    be<f32> mSpeed1ae4{};
    be<f32> mSpeed1ae8{};
};
BOTW_CHECK_OFFSET(PlayerWeaponThrowActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(PlayerWeaponThrowActorView, mFlags840, 0x840);
BOTW_CHECK_OFFSET(PlayerWeaponThrowActorView, mFlags8dc, 0x8dc);
BOTW_CHECK_OFFSET(PlayerWeaponThrowActorView, mFlags8e0, 0x8e0);
BOTW_CHECK_OFFSET(PlayerWeaponThrowActorView, mSpeed1ae4, 0x1ae4);
BOTW_CHECK_OFFSET(PlayerWeaponThrowActorView, mSpeed1ae8, 0x1ae8);

bool safeStringsEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const char* a = detail::ptrOf(lhs->mStringTop);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const char* b = detail::ptrOf(rhs->mStringTop);
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

f32 invSqrt(f32 value, f32 half, f32 three) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(value)));
    return std::fmaf(-est * est, value, three) * (est * half);
}

bool matchActorState(void* actor, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> target(
        reinterpret_cast<const char*>(detail::globalPtr(str_addr)));
    const auto* cur = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(actor, 0x394), 0u, 0u);
    return safeStringsEqual(cur, target.ptr());
}

void copySafeStringBounded(void* dst_str, const sead::SafeString* src_str) {
    detail::vcallAt<void>(src_str, 0x04, 0x1c);
    const u32 dst_ea = detail::readField<u32>(dst_str, 0x00);
    const u32 src_ea = detail::readField<u32>(src_str, 0x00);
    if (dst_ea == src_ea)
        return;

    detail::vcallAt<void>(src_str, 0x04, 0x1c);
    const char* src_cstr = detail::readPtr<const char>(src_str, 0x00);
    char* dst_cstr = detail::readPtr<char>(dst_str, 0x00);
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    s32 len = 0;
    if (static_cast<u8>(src_cstr[0]) != nul) {
        while (true) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            if (static_cast<u8>(src_cstr[len]) == nul)
                break;
        }
    }
    const s32 capacity = detail::readField<s32>(dst_str, 0x08);
    if (len >= capacity)
        len = static_cast<s32>(static_cast<u32>(capacity) - 1u);
    botw::abi::call<void>(0x04004fd0u, dst_cstr, src_cstr, static_cast<u32>(len), 0u);
    detail::writeField<u8>(dst_cstr, len, nul);
}

struct ThrowEventPayload {
    be<s32> event_type{};
    be<u32> reserved{};
    sead::Vector3f origin{};
    sead::Vector3f end{};
    u8 handle_data[0x20]{};
};
BOTW_CHECK_SIZE(ThrowEventPayload, 0x40);

} // namespace

void PlayerWeaponThrow::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* p0 = reinterpret_cast<PlayerWeaponThrowActorView*>(detail::ptrOf(mActor));
    const u32 bit2 = (static_cast<u32>(p0->mFlags8dc) >> 2) & 1u;
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* p = reinterpret_cast<PlayerWeaponThrowActorView*>(detail::ptrOf(mActor));
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 1u;
    p->mFlags8e0 = static_cast<u32>(p->mFlags8e0) | 0x40000000u;
    if (bit2 != 0) {
        botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101dda44u), 1u, -1.0f);
        p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 4u;
        p->mSpeed1ae8 = 0.0f;
        p->mSpeed1ae4 = 0.0f;
        return;
    }
    if (botw::abi::call<u32>(0x02d82148u, p) != 0) {
        botw::abi::call<void>(0x02d4ad40u, p, detail::globalPtr(0x101dda44u), 1u, -1.0f);
        p->mSpeed1ae4 = 0.0f;
        p->mSpeed1ae8 = 0.0f;
        return;
    }
    botw::abi::call<void>(0x02d4b14cu, p, detail::globalPtr(0x101dda44u), 0u, -1.0f);
    p->mFlags8dc = static_cast<u32>(p->mFlags8dc) | 2u;
}

void PlayerWeaponThrow::leave_() {
    auto* p = reinterpret_cast<PlayerWeaponThrowActorView*>(detail::ptrOf(mActor));
    p->mFlags840 = static_cast<u32>(p->mFlags840) & ~0x100u;

    botw::GuestLocal<sead::SafeString> target(
        reinterpret_cast<const char*>(detail::globalPtr(0x101ddaa4u)));
    const auto* cur =
        botw::abi::call<const sead::SafeString*>(0x0370e458u, detail::ptrOf(p->mSub394), 1u, 1u);
    if (safeStringsEqual(cur, target.ptr()))
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
}

void PlayerWeaponThrow::calc_() {
    if (botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor)) != 0u)
        botw::abi::call<void>(0x02d7a7d4u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x854, detail::readField<u32>(actor, 0x854) | 0x100000u);

    const f32 blend_time = detail::readGlobal<f32>(0x101dda40u);
    actor = detail::ptrOf(mActor);
    if (((detail::readField<u32>(actor, 0x8dc) >> 1) & 1u) != 0u) {
        if (botw::abi::call<u32>(0x02d82148u, actor) != 0u) {
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) & ~2u);
            if (matchActorState(detail::ptrOf(mActor), 0x101dda5cu)) {
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101dda7cu), 1u, blend_time);
            } else {
                const u32 anim_addr =
                    matchActorState(detail::ptrOf(mActor), 0x101dda88u) ? 0x101dda94u : 0x101dda64u;
                botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                                      detail::globalPtr(anim_addr), 1u, blend_time);
            }
        }
    }

    botw::GuestLocal<std::array<be<u32>, 2>> enter_query;
    (*enter_query)[0] = detail::readGlobal<u32>(0x101dd9b4u);
    (*enter_query)[1] = detail::readGlobal<u32>(0x101dd9b8u);
    if (botw::abi::call<u32>(0x0370f4fcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x47u, 0u,
                             enter_query.ptr(), 1u) != 0u) {
        actor = detail::ptrOf(mActor);
        const u32 slot_arg = botw::abi::call<u32>(0x02da588cu, actor);
        const u32 mgr = detail::vcallAt<u32>(actor, 0xe8, 0x314);
        void* target = botw::abi::call<void*>(0x033bccd8u, mgr, slot_arg);
        if (detail::readGlobal<u32>(0x10486440u) == 0u) {
            detail::writeGlobal<u32>(0x10486440u, 1u);
            detail::writeGlobal<u32>(0x104864a4u, 0x101dda0cu);
        }
        if (target != nullptr &&
            detail::vcallAt<u32>(target, 0xe8, 0x0c, detail::globalPtr(0x104864a4u)) != 0u) {
            const f32 zero = detail::readGlobal<f32>(0x101dda3cu);
            const u32 zero_bits = detail::readGlobal<u32>(0x101dda3cu);
            actor = detail::ptrOf(mActor);
            botw::GuestLocal<sead::Vector3f> throw_dir;
            detail::writeField<u32>(throw_dir.ptr(), 0x00, zero_bits);
            detail::writeField<u32>(throw_dir.ptr(), 0x04, zero_bits);
            detail::writeField<u32>(throw_dir.ptr(), 0x08, zero_bits);
            const f32 src_x = detail::readField<f32>(actor, 0x1c18);
            const f32 src_y = detail::readField<f32>(actor, 0x1c1c);
            const f32 src_z = detail::readField<f32>(actor, 0x1c20);
            const f32 diff_x = src_x - detail::readField<f32>(actor, 0x1c60);
            const f32 diff_y = src_y - detail::readField<f32>(actor, 0x1c64);
            const f32 diff_z = src_z - detail::readField<f32>(actor, 0x1c68);
            throw_dir->x = diff_x;
            throw_dir->y = diff_y;
            throw_dir->z = diff_z;
            const f32 yy = diff_y * diff_y;
            const f32 xxyy = std::fmaf(diff_x, diff_x, yy);
            const f32 len_sq = std::fmaf(diff_z, diff_z, xxyy);
            if (len_sq > zero) {
                const f32 half = detail::readGlobal<f32>(0x101dda50u);
                const f32 three = detail::readGlobal<f32>(0x101dda54u);
                const f32 inv = invSqrt(len_sq, half, three);
                throw_dir->z = diff_z * inv;
                throw_dir->x = diff_x * inv;
                throw_dir->y = diff_y * inv;
            }

            const bool is_squat = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x63c) != 0u;
            const f32 speed = is_squat
                                  ? detail::readField<f32>(detail::ptrOf(mSquatThrowSpeedF_s), 0)
                                  : detail::readField<f32>(detail::ptrOf(mThrowSpeedF_s), 0);
            const f32 dir_x = static_cast<f32>(throw_dir->x) * speed;
            const f32 dir_y = static_cast<f32>(throw_dir->y) * speed;
            const f32 dir_z = static_cast<f32>(throw_dir->z) * speed;
            throw_dir->x = dir_x;
            throw_dir->y = dir_y;
            throw_dir->z = dir_z;
            if (botw::abi::call<u32>(0x0249ff68u, target) != 0u) {
                botw::abi::call<void>(0x02da3758u, detail::ptrOf(mActor), throw_dir.ptr());
                actor = detail::ptrOf(mActor);
                const u32 throw_arg = botw::abi::call<u32>(0x02da588cu, actor);
                botw::abi::call<void>(0x0294d96cu, actor, throw_dir.ptr(), throw_arg, 1u, 1u, 0u,
                                      0u);
                void* dst_str = detail::fieldPtr(detail::ptrOf(mActor), 0x91c);
                const auto* src_str = botw::abi::call<const sead::SafeString*>(
                    0x02d331b4u, detail::ptrOf(mActor), 0u);
                copySafeStringBounded(dst_str, src_str);
                botw::abi::call<void>(0x02d97750u, detail::ptrOf(mActor));
                detail::writeField<u32>(detail::ptrOf(mActor), 0x914, 0xffffffffu);
                botw::GuestLocal<sead::SafeString> event_name(
                    reinterpret_cast<const char*>(detail::globalPtr(0x101dda6cu)));
                botw::abi::call<void>(0x03572cd4u, detail::readGlobalPtr(0x10470628u),
                                      event_name.ptr());
                return;
            }

            botw::GuestLocal<ThrowEventPayload> payload;
            payload->event_type = -1;
            payload->reserved = 0u;
            detail::writeField<u32>(payload.ptr(), 0x08, zero_bits);
            detail::writeField<u32>(payload.ptr(), 0x0c, zero_bits);
            detail::writeField<u32>(payload.ptr(), 0x10, zero_bits);
            detail::writeField<u32>(payload.ptr(), 0x14, zero_bits);
            detail::writeField<u32>(payload.ptr(), 0x18, zero_bits);
            detail::writeField<u32>(payload.ptr(), 0x1c, zero_bits);
            void* handle = detail::fieldPtr(payload.ptr(), 0x20);
            botw::abi::call<void>(0x0378dca0u, handle);
            const u32 radius_bits = detail::readGlobal<u32>(0x101dda58u);
            detail::writeField<u32>(payload.ptr(), 0x2c, radius_bits);
            detail::writeField<u32>(payload.ptr(), 0x30, radius_bits);
            detail::writeField<u32>(payload.ptr(), 0x34, 2u);
            detail::writeField<u8>(payload.ptr(), 0x38, 0u);
            detail::writeField<u32>(payload.ptr(), 0x3c, 0u);
            actor = detail::ptrOf(mActor);
            payload->event_type = 9;
            detail::writeField<u32>(payload.ptr(), 0x08, detail::readField<u32>(actor, 0x1c60));
            detail::writeField<u32>(payload.ptr(), 0x0c, detail::readField<u32>(actor, 0x1c64));
            detail::writeField<u32>(payload.ptr(), 0x10, detail::readField<u32>(actor, 0x1c68));
            payload->end.x =
                detail::readField<f32>(actor, 0x1c60) + detail::readField<f32>(actor, 0x1ca8);
            payload->end.y =
                detail::readField<f32>(actor, 0x1c64) + detail::readField<f32>(actor, 0x1cac);
            payload->end.z =
                detail::readField<f32>(actor, 0x1c68) + detail::readField<f32>(actor, 0x1cb0);

            const bool use_custom_radius =
                botw::abi::call<u32>(0x02d71fe8u, actor) != 0u &&
                botw::abi::call<u32>(0x03292a28u,
                                     detail::fieldPtr(detail::ptrOf(mActor), 0x1d94)) != 0u;
            if (use_custom_radius) {
                actor = detail::ptrOf(mActor);
                void* sub39c = detail::readPtr(actor, 0x39c);
                void* sub78 = detail::readPtr(sub39c, 0x78);
                const u32 count = detail::readField<u32>(sub78, 0x240);
                u8* table_entry = detail::readPtr<u8>(sub78, 0x244);
                if (count > 21u)
                    table_entry = detail::fieldPtr<u8>(table_entry, 0x54);
                void* entry_obj = detail::readPtr(table_entry, 0x00);
                detail::writeField<u32>(payload.ptr(), 0x2c,
                                        detail::readField<u32>(entry_obj, 0x8dc));
            }
            actor = detail::ptrOf(mActor);
            const u32 msg_arg = botw::abi::call<u32>(0x02da588cu, actor);
            botw::abi::call<void>(0x0294caa0u, actor, msg_arg, payload.ptr());
            botw::abi::call<void>(0x0378da14u, handle);
            return;
        }
    }

    const bool in_throw_state = matchActorState(detail::ptrOf(mActor), 0x101dda64u) ||
                                matchActorState(detail::ptrOf(mActor), 0x101dda7cu) ||
                                matchActorState(detail::ptrOf(mActor), 0x101dda94u);
    if (in_throw_state) {
        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u,
                                 0u) == 0u) {
            if (detail::readField<u8>(detail::ptrOf(mActor), 0x901) != 0u)
                detail::setFailed(this);
            return;
        }
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101dda74u),
                              1u, blend_time);
    }

    botw::GuestLocal<std::array<be<u32>, 2>> end_query;
    (*end_query)[0] = detail::readGlobal<u32>(0x101dd9acu);
    (*end_query)[1] = detail::readGlobal<u32>(0x101dd9b0u);
    const u32 query_res = botw::abi::call<u32>(
        0x03712d8cu, detail::readPtr(detail::ptrOf(mActor), 0x394), 1u, 1u, end_query.ptr());
    if (static_cast<u8>(query_res) == 1u) {
        if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 1u,
                                 1u) != 0u) {
            detail::setFinished(this);
        }
    } else if (matchActorState(detail::ptrOf(mActor), 0x101dda74u)) {
        detail::setFinished(this);
    } else {
        detail::vcallAt<void>(this, 0x0c, 0x104);
    }

    if (detail::readField<u8>(detail::ptrOf(mActor), 0x901) != 0u)
        detail::setFailed(this);
}

void PlayerWeaponThrow::loadParams_() {
    getStaticParam(&mThrowSpeedY_s, "ThrowSpeedY");
    getStaticParam(&mThrowSpeedF_s, "ThrowSpeedF");
    getStaticParam(&mSquatThrowSpeedF_s, "SquatThrowSpeedF");
}

bool PlayerWeaponThrow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900d4u, 0x10491178u, 0x101dda2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dda1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dd9dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dd9ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dd9bcu>>(type);
}

bool PlayerWeaponThrow::isChangeable() const { return false; }

BOTW_EXPORT(0x02cfa54c, &PlayerWeaponThrow::enter_);
BOTW_EXPORT(0x02cfa6c0, &PlayerWeaponThrow::calc_);
BOTW_EXPORT(0x02cfb1dc, &PlayerWeaponThrow::leave_);
BOTW_EXPORT(0x02cfb304, &PlayerWeaponThrow::loadParams_);

BOTW_EXPORT(0x02cfb68c, &PlayerWeaponThrow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cfb7cc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cfb820, &PlayerWeaponThrow::isChangeable);

} // namespace uking::action
