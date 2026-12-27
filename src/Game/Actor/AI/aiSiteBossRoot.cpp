// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "botw/globals.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

namespace uking::ai {

namespace {

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10157ffcu>;
using SiteBossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x1015800cu>;

struct SiteBossPartSubView {
    BOTW_PAD(0x00, 0x19c);
    be<u32> mFlags19c{};
};
BOTW_CHECK_OFFSET(SiteBossPartSubView, mFlags19c, 0x19c);

struct SiteBossPartView {
    BOTW_PAD(0x00, 0x14);
    gptr<SiteBossPartSubView> mSub{};
    BOTW_PAD(0x18, 0x6e);
    u8 mFlags86{};
    BOTW_PAD(0x87, 0xf9);
    be<f32> mValue180{};
};
BOTW_CHECK_OFFSET(SiteBossPartView, mSub, 0x14);
BOTW_CHECK_OFFSET(SiteBossPartView, mFlags86, 0x86);
BOTW_CHECK_OFFSET(SiteBossPartView, mValue180, 0x180);

struct SiteBossActorView {
    BOTW_PAD(0x00, 0x330);
    gptr<void> mField330{};
    BOTW_PAD(0x334, 0x60);
    gptr<void> mAsCtrl{};
    BOTW_PAD(0x398, 0x164);
    gptr<void> mField4FC{};
    BOTW_PAD(0x500, 0x9c0);
    be<f32> mWeakPointDamageRate{};
    BOTW_PAD(0xec4, 0x04);
    be<s32> mBlownOffAtWeakPointHitNum{};
    BOTW_PAD(0xecc, 0x1c);
    u8 mFlagEE8{};
};
BOTW_CHECK_OFFSET(SiteBossActorView, mField330, 0x330);
BOTW_CHECK_OFFSET(SiteBossActorView, mAsCtrl, 0x394);
BOTW_CHECK_OFFSET(SiteBossActorView, mField4FC, 0x4fc);
BOTW_CHECK_OFFSET(SiteBossActorView, mWeakPointDamageRate, 0xec0);
BOTW_CHECK_OFFSET(SiteBossActorView, mBlownOffAtWeakPointHitNum, 0xec8);
BOTW_CHECK_OFFSET(SiteBossActorView, mFlagEE8, 0xee8);

void configureChemicalPart(void* siteBoss, u32 keyAddr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(keyAddr));
    auto* part = botw::abi::call<SiteBossPartView*>(0x03799dd4u, siteBoss, key.ptr());
    if (!part)
        return;

    botw::abi::call<void>(0x03198230u, part, 1);
    const u32 flags = static_cast<u32>(part->mSub->mFlags19c);
    const bool needsReset =
        ((flags & 0x100u) != 0u && (flags & 0x8u) != 0u && (part->mFlags86 & 4u) == 0u) ||
        static_cast<f32>(part->mValue180) > 0.0f;
    if (needsReset)
        botw::abi::call<void>(0x03199310u, part, 0);
}

void pushRootDemoState(void* actor) {
    if (void* ctrl = rawPtr(fieldAt<gptr<void>>(actor, 0x394u))) {
        botw::GuestCString cs("Root");
        botw::GuestLocal<sead::SafeString> key(cs.cstr());
        botw::abi::call<void>(0x0370e85cu, ctrl, key.ptr());
    }
}

using SpearSiteBossTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x10159b18u>;

struct SpearSoundMgrView {
    gptr<void> handle;
    be<u32> vptr;
};
BOTW_CHECK_OFFSET(SpearSoundMgrView, handle, 0x0);
BOTW_CHECK_OFFSET(SpearSoundMgrView, vptr, 0x4);

template <u32 NameAddr> void activateNamedSensor(ksys::act::Actor* actor, const char* literal) {
    auto* mgr = botw::abi::call<SpearSoundMgrView*>(0x02c19628u);
    virtualCall<void>(mgr, 0x4u, 2);
    void* h = botw::abi::call<void*>(0x037a7f44u, actor, rawPtr(mgr->handle),
                                     rodataStr<NameAddr>(literal));
    if (h != nullptr && botw::abi::call<s32>(0x03485c18u, h) == 0)
        botw::abi::call<void>(0x03485e4cu, h);
}

void initSpearBoneEntry(ksys::act::ai::Ai* self, u32 offset, const char* bone_name) {
    u8* entry = reinterpret_cast<u8*>(self) + offset;
    botw::GuestLocal<sead::SafeString> key(bone_name);
    botw::abi::call<void>(0x03124a4cu, entry, key.ptr());
}

f32 getWorldDeltaTime() {
#if BOTW_GUEST_LAYOUT
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
    const u32 slot = static_cast<u32>(*botw::guest_to_host<be<u32>>(0x1054aba0u + (core_id << 2)));
    void* world_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
    void* slot_ptr = rawPtr(fieldAt<gptr<void>>(world_mgr, 0xc0u + (slot < 3u ? slot : 0u) * 4u));
    return static_cast<f32>(fieldAt<be<f32>>(slot_ptr, 0x0u));
#else
    return 0.0f;
#endif
}

[[maybe_unused]] void siteBossSpearRoot_enter(ksys::act::ai::Ai* self,
                                              ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028c573cu, self, params);
    if (fieldAt<u8>(self, 0xa0u) == 0u) {
        botw::abi::call<void>(0x0339a0c4u, rawPtr(self->mActor));
        fieldAt<u8>(self, 0xa0u) = 1u;
    }

    initSpearBoneEntry(self, 0xa4u, rodataStr<0x10159b90u>("Spine_1"));
    initSpearBoneEntry(self, 0x118u, rodataStr<0x10159b98u>("Spine_2"));
    initSpearBoneEntry(self, 0x18cu, rodataStr<0x10159ba0u>("Spine_3"));
    initSpearBoneEntry(self, 0x200u, rodataStr<0x10159bb0u>("Head"));

    u8* ident = botw::global_ptr_at<u8, 0x10549864u>();
    botw::abi::call<void>(0x03c6fe5cu, ident, reinterpret_cast<u8*>(self) + 0xdcu);
    botw::abi::call<void>(0x03c6fe5cu, ident, reinterpret_cast<u8*>(self) + 0x150u);
    botw::abi::call<void>(0x03c6fe5cu, ident, reinterpret_cast<u8*>(self) + 0x1c4u);
    botw::abi::call<void>(0x03c6fe5cu, ident, reinterpret_cast<u8*>(self) + 0x238u);

    botw::abi::call<void>(0x0379888cu, rawPtr(self->mActor), reinterpret_cast<u8*>(self) + 0x200u,
                          0u);
    botw::abi::call<void>(0x0379888cu, rawPtr(self->mActor), reinterpret_cast<u8*>(self) + 0x18cu,
                          0u);
    botw::abi::call<void>(0x0379888cu, rawPtr(self->mActor), reinterpret_cast<u8*>(self) + 0x118u,
                          0u);
    botw::abi::call<void>(0x0379888cu, rawPtr(self->mActor), reinterpret_cast<u8*>(self) + 0xa4u,
                          0u);

    fieldAt<be<f32>>(self, 0x274u) = 0.0f;
    fieldAt<be<f32>>(self, 0x278u) = 0.0f;
    fieldAt<be<f32>>(self, 0x27cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x280u) = 1.0f;
    fieldAt<be<f32>>(self, 0x284u) = 0.0f;
    fieldAt<be<f32>>(self, 0x288u) = 0.0f;
    fieldAt<be<f32>>(self, 0x28cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x290u) = 1.0f;
    fieldAt<be<f32>>(self, 0x294u) = 0.0f;
    fieldAt<be<f32>>(self, 0x298u) = 0.0f;
    fieldAt<be<f32>>(self, 0x29cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x2a0u) = 1.0f;

    activateNamedSensor<0x10159bc0u>(rawPtr(self->mActor), "SensorSpine1");
    activateNamedSensor<0x10159bd0u>(rawPtr(self->mActor), "SensorSpine3");
    activateNamedSensor<0x10159be0u>(rawPtr(self->mActor), "SensorHead");

    if (void* boss = dynamicCast<SpearSiteBossTypeNode>(rawPtr(self->mActor), 0xe8u)) {
        fieldAt<be<f32>>(boss, 0x1908u) = 0.0f;
        const u8 b = fieldAt<u8>(boss, 0x1906u);
        fieldAt<u8>(boss, 0x1906u) = static_cast<u8>((b & 0xeeu) | 0x0eu);
        fieldAt<be<f32>>(boss, 0x1910u) = 20.0f;
        fieldAt<be<u32>>(boss, 0xf00u) =
            static_cast<u32>(fieldAt<be<u32>>(boss, 0xf00u)) | 0x800000u;
    }

    void* actor = rawPtr(self->mActor);
    const u16 flags_d0 =
        static_cast<u16>(fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(actor, 0x390u)), 0xd0u));
    if (((flags_d0 >> 7) & 1u) == 0u || botw::abi::call<s32>(0x02b7a89cu, actor, 0.5f) != 0)
        return;

    actor = rawPtr(self->mActor);
    if (void* sub3a0 = rawPtr(fieldAt<gptr<void>>(actor, 0x3a0u))) {
        botw::abi::call<void>(0x034c44a4u, sub3a0,
                              static_cast<u32>(fieldAt<be<u32>>(sub3a0, 0xd0u)));
    }

    void* ragdoll_h =
        botw::abi::call<void*>(0x037a7f44u, rawPtr(self->mActor), rodataStr<0x10159ba8u>("Ragdoll"),
                               rodataStr<0x10159bb8u>("Base"));
    if (!ragdoll_h)
        return;

    actor = rawPtr(self->mActor);
    if (!rawPtr(fieldAt<gptr<void>>(actor, 0x330u)))
        return;

    void* boss2 = dynamicCast<SpearSiteBossTypeNode>(actor, 0xe8u);
    if (boss2 && static_cast<s32>(fieldAt<be<s32>>(boss2, 0xedcu)) == 11) {
        botw::GuestLocal<std::array<be<f32>, 12>> mat{};
        (*mat)[0] = 1.0f;
        (*mat)[5] = 1.0f;
        (*mat)[10] = 1.0f;

        const auto& ey = botw::global_at<sead::Vector3f, 0x10549de8u>();
        const f32 ey_x = static_cast<f32>(ey.x);
        const f32 ey_y = static_cast<f32>(ey.y);
        const f32 ey_z = static_cast<f32>(ey.z);

        botw::GuestLocal<sead::Vector3f> start_pos;
        start_pos->x = std::fmaf(ey_x, 5.0f, static_cast<f32>(fieldAt<be<f32>>(actor, 0x204u)));
        start_pos->y = std::fmaf(ey_y, 5.0f, static_cast<f32>(fieldAt<be<f32>>(actor, 0x214u)));
        start_pos->z = std::fmaf(ey_z, 5.0f, static_cast<f32>(fieldAt<be<f32>>(actor, 0x224u)));

        botw::GuestLocal<std::array<u8, 0x98>> ray{};
        botw::GuestLocal<be<s32>> q_type(15);
        botw::abi::call<void>(0x034cc1f8u, ray.ptr()->data(), 0u, q_type.ptr());

        botw::GuestLocal<be<s32>> b9(9);
        botw::abi::call<void>(0x034c9b4cu, ray.ptr()->data(), b9.ptr());
        botw::GuestLocal<be<s32>> b8(8);
        botw::abi::call<void>(0x034c9b4cu, ray.ptr()->data(), b8.ptr());
        botw::GuestLocal<be<s32>> b2(2);
        botw::abi::call<void>(0x034c9b4cu, ray.ptr()->data(), b2.ptr());
        botw::GuestLocal<be<s32>> b0(0);
        botw::abi::call<void>(0x034c9b4cu, ray.ptr()->data(), b0.ptr());
        botw::GuestLocal<be<s32>> b6(6);
        botw::abi::call<void>(0x034c9b4cu, ray.ptr()->data(), b6.ptr());

        botw::GuestLocal<sead::Vector3f> neg_ey;
        neg_ey->x = -ey_x;
        neg_ey->y = -ey_y;
        neg_ey->z = -ey_z;
        botw::abi::call<void>(0x034c9e7cu, ray.ptr()->data(), start_pos.ptr(), neg_ey.ptr(), 10.0f);

        if (botw::abi::call<s32>(0x034cc2ccu, ray.ptr()->data(), 0u) != 0) {
            std::memcpy(&(*mat)[3], &start_pos->x, sizeof(u32));
            std::memcpy(&(*mat)[7], &start_pos->y, sizeof(u32));
            std::memcpy(&(*mat)[11], &start_pos->z, sizeof(u32));
        } else {
            botw::GuestLocal<sead::Vector3f> out_pos;
            botw::abi::call<void>(0x034c9f68u, ray.ptr()->data(), out_pos.ptr());
            out_pos->x = std::fmaf(ey_x, 2.0f, static_cast<f32>(out_pos->x));
            out_pos->y = std::fmaf(ey_y, 2.0f, static_cast<f32>(out_pos->y));
            out_pos->z = static_cast<f32>(out_pos->z) + (ey_z + ey_z);
            std::memcpy(&(*mat)[3], &out_pos->x, sizeof(u32));
            std::memcpy(&(*mat)[7], &out_pos->y, sizeof(u32));
            std::memcpy(&(*mat)[11], &out_pos->z, sizeof(u32));
        }
        botw::abi::call<void>(0x03486cd4u, ragdoll_h, mat.ptr()->data(), 1u);
        botw::abi::call<void>(0x034cc278u, ray.ptr()->data(), 2u);
        return;
    }

    botw::GuestLocal<std::array<u8, 0xb8>> bone_link{};
    botw::abi::call<void>(0x039886b4u, bone_link.ptr()->data());
    botw::GuestLocal<sead::SafeString> bone_name(rodataStr<0x10159b90u>("Spine_1"));
    botw::abi::call<void>(0x0398863cu, bone_link.ptr()->data() + 4u,
                          rawPtr(fieldAt<gptr<void>>(rawPtr(self->mActor), 0x330u)),
                          bone_name.ptr());
    const s16 idx0 = static_cast<s16>(fieldAt<be<s16>>(bone_link.ptr()->data(), 0u));
    const s16 idx1 = static_cast<s16>(fieldAt<be<s16>>(bone_link.ptr()->data(), 2u));

    botw::GuestLocal<std::array<be<f32>, 12>> mat{};
    if (idx0 != -1 && idx1 != -1) {
        void* m330 = rawPtr(fieldAt<gptr<void>>(rawPtr(self->mActor), 0x330u));
        const u32 count = static_cast<u32>(fieldAt<be<u32>>(m330, 0x1cu));
        void* slot_ptr = nullptr;
        if (static_cast<u32>(static_cast<s32>(idx0)) < count) {
            void* arr = rawPtr(fieldAt<gptr<void>>(m330, 0x24u));
            slot_ptr =
                rawPtr(fieldAt<gptr<void>>(arr, static_cast<u32>(static_cast<s32>(idx0)) * 4u));
        }
        void* inner = rawPtr(fieldAt<gptr<void>>(slot_ptr, 0u));
        virtualCall<void>(inner, 0x74u, 13u, mat.ptr()->data());
    } else {
        botw::abi::call<void>(0x03c6fe5cu, reinterpret_cast<u8*>(rawPtr(self->mActor)) + 0x1f8u,
                              mat.ptr()->data());
    }
    botw::abi::call<void>(0x03486cd4u, ragdoll_h, mat.ptr()->data(), 1u);
    botw::abi::call<void>(0x039883bcu, bone_link.ptr()->data(), 2u);
}

[[maybe_unused]] void siteBossSpearRoot_calc(ksys::act::ai::Ai* self) {
    void* actor = rawPtr(self->mActor);
    void* boss = dynamicCast<SpearSiteBossTypeNode>(actor, 0xe8u);
    if (!boss)
        return;

    void* rb = botw::abi::call<void*>(0x037966a8u, actor);
    if (!rb)
        return;

    const u32 flags_f00 = static_cast<u32>(fieldAt<be<u32>>(boss, 0xf00u));
    if (((flags_f00 >> 12) & 1u) != 0u && botw::abi::call<s32>(0x02b7a89cu, boss, 0.5f) != 0) {
        botw::abi::call<void>(0x02488000u, boss, 0x11u, 1u);
        botw::GuestLocal<be<s32>> v4(4), v13(13), v0(0), v8(8), v2(2);
        botw::abi::call<void>(0x0344ba94u, rb, v4.ptr());
        botw::abi::call<void>(0x0344ba94u, rb, v13.ptr());
        botw::abi::call<void>(0x0344ba94u, rb, v0.ptr());
        botw::abi::call<void>(0x0344ba94u, rb, v8.ptr());
        botw::abi::call<void>(0x0344ba94u, rb, v2.ptr());
        if (botw::abi::call<s32>(0x0344a464u, rb) != 3) {
            botw::GuestLocal<be<s32>> v3(3);
            botw::abi::call<void>(0x0344a898u, rb, v3.ptr());
        }
    } else {
        botw::abi::call<void>(0x02488000u, boss, 0x11u, 0u);
    }

    const char* weapon_str = ((static_cast<u32>(fieldAt<be<u32>>(boss, 0xf00u)) >> 13) & 1u) != 0u
                                 ? rodataStr<0x10159c1cu>("NoWeapon")
                                 : rodataStr<0x10159c14u>("default");
    botw::abi::call<void>(0x02487fb4u, boss, weapon_str);
    botw::abi::call<void>(0x028c5f84u, self);

    botw::GuestLocal<std::array<u8, 0x18>> helper_buf{};
    botw::abi::call<void>(0x028d4aacu, self, helper_buf.ptr()->data());
    if (botw::abi::call<s32>(0x02b7a89cu, boss, 0.5f) == 0)
        botw::abi::call<void>(0x028d4c94u, self, helper_buf.ptr()->data());

    const u32 flags_f00_3 = static_cast<u32>(fieldAt<be<u32>>(boss, 0xf00u));
    const u16 flags_ea4 = static_cast<u16>(fieldAt<be<u16>>(boss, 0xea4u));
    if (((flags_f00_3 >> 14) & 1u) != 0u || ((flags_ea4 >> 9) & 1u) != 0u)
        return;

    botw::GuestLocal<sead::Vector3f> target_pos;
    botw::abi::call<void>(0x0379864cu, rawPtr(self->mActor), target_pos.ptr());
    void* actor2 = rawPtr(self->mActor);
    const f32 ax = static_cast<f32>(fieldAt<be<f32>>(actor2, 0x204u));
    const f32 ay = static_cast<f32>(fieldAt<be<f32>>(actor2, 0x214u));
    const f32 az = static_cast<f32>(fieldAt<be<f32>>(actor2, 0x224u));
    const f32 dx = static_cast<f32>(target_pos->x) - ax;
    const f32 dz = static_cast<f32>(target_pos->z) - az;
    const f32 dist_sq = std::fmaf(dx, dx, dz * dz);

    f32 horiz_dist{};
    s32 near_res = 0;
    if (dist_sq > 0.0f) {
        horiz_dist = invSqrt(dist_sq) * dist_sq;
        near_res = botw::abi::call<s32>(0x02b7a89cu, boss, 0.5f);
    } else {
        horiz_dist = 0.0f * dist_sq;
        near_res = botw::abi::call<s32>(0x02b7a89cu, boss, 0.5f);
    }

    const f32 k02 = std::bit_cast<f32>(0x3e4ccccdu);
    if (near_res == 0 && (ay - static_cast<f32>(target_pos->y)) > k02) {
        botw::GuestLocal<be<s32>> v0(0);
        botw::abi::call<void>(0x0344a898u, rb, v0.ptr());
        botw::GuestLocal<sead::Vector3f> vel;
        std::memcpy(vel.ptr(), reinterpret_cast<const u8*>(rb) + 0x40u, sizeof(sead::Vector3f));
        botw::abi::call<void>(0x0344b794u, rb, vel.ptr());
    }

    f32 max_step = horiz_dist * k02;
    const f32 k005 = std::bit_cast<f32>(0x3d4ccccdu);
    f32 min_step = horiz_dist * k005;

    const f32 dt1 = getWorldDeltaTime();
    const f32 pow_val = botw::abi::call<f32>(0x0421067cu, std::bit_cast<f32>(0x3f333333u), dt1);
    const f32 rate = 1.0f - pow_val;

    max_step *= getWorldDeltaTime();
    min_step *= getWorldDeltaTime();

    botw::GuestLocal<sead::Vector3f> diff_vec;
    diff_vec->x = static_cast<f32>(target_pos->x) - ax;
    diff_vec->y = static_cast<f32>(target_pos->y) - ay;
    diff_vec->z = static_cast<f32>(target_pos->z) - az;

    if (!(botw::abi::call<f32>(0x03c6fcf0u, diff_vec.ptr()) > min_step)) {
        botw::abi::call<void>(0x0344ae90u, rb,
                              botw::global_ptr_at<const sead::Vector3f, 0x10549dd0u>());
        return;
    }

    const f32 step = botw::abi::call<f32>(0x03c6fcf0u, diff_vec.ptr()) * rate;
    if (step > max_step) {
        const f32 vx = static_cast<f32>(diff_vec->x);
        const f32 vy = static_cast<f32>(diff_vec->y);
        const f32 vz = static_cast<f32>(diff_vec->z);
        const f32 sq = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
        if (sq > 0.0f) {
            const f32 scale = invSqrt(sq) * max_step;
            diff_vec->x = vx * scale;
            diff_vec->y = vy * scale;
            diff_vec->z = vz * scale;
        }
    } else if (step < min_step) {
        const f32 vx = static_cast<f32>(diff_vec->x);
        const f32 vy = static_cast<f32>(diff_vec->y);
        const f32 vz = static_cast<f32>(diff_vec->z);
        const f32 sq = std::fmaf(vz, vz, std::fmaf(vx, vx, vy * vy));
        if (sq > 0.0f) {
            const f32 scale = invSqrt(sq) * min_step;
            diff_vec->x = vx * scale;
            diff_vec->y = vy * scale;
            diff_vec->z = vz * scale;
        }
    } else {
        diff_vec->x = static_cast<f32>(diff_vec->x) * rate;
        diff_vec->y = static_cast<f32>(diff_vec->y) * rate;
        diff_vec->z = static_cast<f32>(diff_vec->z) * rate;
    }

    botw::GuestLocal<sead::Vector3f> out;
    out->x = (ax + static_cast<f32>(diff_vec->x)) - ax;
    out->y = (ay + static_cast<f32>(diff_vec->y)) - ay;
    out->z = (az + static_cast<f32>(diff_vec->z)) - az;
    botw::abi::call<void>(0x0344ae90u, rb, out.ptr());
}

} // namespace

bool SiteBossRoot::init_(sead::Heap* heap) {
    (void)heap;
    if (!dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xe8u))
        return false;

    if (void* siteBoss = dynamicCast<SiteBossTypeNode>(rawPtr(mActor), 0xe8u)) {
        virtualCall<void>(siteBoss, 0xe8u, 50, 1);
        configureChemicalPart(siteBoss, 0x10158034u);
        configureChemicalPart(siteBoss, 0x10158044u);

        auto* bossView = reinterpret_cast<SiteBossActorView*>(siteBoss);
        bossView->mWeakPointDamageRate =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(*mWeakPointDamageRate_s)));
        bossView->mBlownOffAtWeakPointHitNum = static_cast<s32>(*mBlownOffAtWeakPointHitNum_s);

        const char* flagStr = mIsPlayed_DemoFlagName_s.cstr();
        if (flagStr[0] != '\0') {
            auto* actorView = reinterpret_cast<SiteBossActorView*>(rawPtr(mActor));
            if (rawPtr(actorView->mField4FC) != nullptr &&
                botw::abi::call<s32>(0x02e1cc84u, &mIsPlayed_DemoFlagName_s, 0) != 0) {
                bossView->mFlagEE8 = 1u;
            }
        }
    }

    if (void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1046f37cu>())) {
        auto* actorView = reinterpret_cast<SiteBossActorView*>(rawPtr(mActor));
        botw::abi::call<void>(0x033ee718u, mgr, rawPtr(actorView->mField330));
    }

    mFlag71 = 0u;
    auto* actorView = reinterpret_cast<SiteBossActorView*>(rawPtr(mActor));
    if (void* ctrl = rawPtr(actorView->mAsCtrl)) {
        botw::GuestLocal<sead::SafeString> rootKey(sead::SafeString::fromGuestAddr(0x1015802cu));
        botw::abi::call<void>(0x0370e85cu, ctrl, rootKey.ptr());
    }
    return true;
}

void SiteBossRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* rb = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
        botw::GuestLocal<be<s32>> mode(3);
        botw::abi::call<void>(0x0344a898u, rb, mode.ptr());
    }

    if (mFlag71 == 0u) {
        botw::abi::call<void>(0x0339a0c4u, rawPtr(mActor));
        botw::abi::call<void>(0x0339a1acu, rawPtr(mActor));
        mFlag71 = 1u;
    }

    botw::abi::call<void>(0x03078afcu, 1);
    void* actor = rawPtr(mActor);
    botw::GuestLocal<sead::Vector3f> pos;
    std::memcpy(&pos->x, static_cast<const u8*>(actor) + 0x204u, sizeof(u32));
    std::memcpy(&pos->y, static_cast<const u8*>(actor) + 0x214u, sizeof(u32));
    std::memcpy(&pos->z, static_cast<const u8*>(actor) + 0x224u, sizeof(u32));
    botw::abi::call<void>(0x03078ad0u, pos.ptr());

    void* site_boss = dynamicCast<SiteBossTypeNode>(rawPtr(mActor), 0xe8u);
    const f32 half_hp = botw::global_at<be<f32>, 0x10158054u>();

    if (site_boss != nullptr) {
        void* p0fc = rawPtr(fieldAt<gptr<void>>(site_boss, 0xfcu));
        void* p4fc = rawPtr(fieldAt<gptr<void>>(site_boss, 0x4fcu));
        if (p0fc == nullptr &&
            (p4fc == nullptr ||
             ((static_cast<u32>(fieldAt<be<u32>>(p4fc, 0x0u)) >> 17) & 1u) == 0u)) {
            botw::abi::call<void>(0x024890b8u, site_boss);
        }

        fieldAt<be<u32>>(site_boss, 0xa18u) = 1u;
        const s32 below_half = botw::abi::call<s32>(0x02b7a89cu, site_boss, half_hp);
        u32 flags_f00 = static_cast<u32>(fieldAt<be<u32>>(site_boss, 0xf00u));
        p0fc = rawPtr(fieldAt<gptr<void>>(site_boss, 0xfcu));
        p4fc = rawPtr(fieldAt<gptr<void>>(site_boss, 0x4fcu));
        if (below_half != 0 && p0fc == nullptr &&
            (p4fc == nullptr ||
             ((static_cast<u32>(fieldAt<be<u32>>(p4fc, 0x0u)) >> 17) & 1u) == 0u)) {
            if ((flags_f00 & 0x100u) != 0u)
                flags_f00 = (flags_f00 & ~0x80u) | 0x200u;
        }
        fieldAt<be<u32>>(site_boss, 0xf00u) = flags_f00 & ~0x04000000u;

        if (void* ctrl = virtualCall<void*>(site_boss, 0xe8u, 126u)) {
            if (fieldAt<gptr<void>>(site_boss, 0xe94u) == nullptr)
                virtualCall<void>(ctrl, 0x1cu, 10u, 4u, static_cast<u8*>(site_boss) + 0xe8cu);
        }

        const s32 off_idx = static_cast<s32>(*mOffFlagIndexAtClipping_s);
        if (off_idx != -1)
            fieldAt<be<s32>>(site_boss, 0xeecu) = off_idx;

        if (botw::global_at<u8, 0x104633d2u>() != 0u) {
            fieldAt<be<u32>>(site_boss, 0xf00u) =
                static_cast<u32>(fieldAt<be<u32>>(site_boss, 0xf00u)) | 0x400u;
        } else {
            fieldAt<be<u32>>(site_boss, 0xf00u) =
                static_cast<u32>(fieldAt<be<u32>>(site_boss, 0xf00u)) & ~0x400u;
        }
    }

    mFlag70 = 0u;
    mFlag72 = 1u;
    std::memcpy(&mField74, botw::global_ptr_at<u8, 0x10158058u>(), sizeof(mField74));
    std::memcpy(&mField78, botw::global_ptr_at<u8, 0x10158058u>(), sizeof(mField78));
    std::memcpy(&mField7c, botw::global_ptr_at<u8, 0x1015805cu>(), sizeof(mField7c));
    std::memcpy(&mField80, botw::global_ptr_at<u8, 0x1015801cu>(), sizeof(mField80));
    std::memcpy(&mField84, botw::global_ptr_at<u8, 0x1015801cu>(), sizeof(mField84));
    std::memcpy(&mField88, botw::global_ptr_at<u8, 0x10158060u>(), sizeof(mField88));
    mField8c = 0u;

    if (static_cast<u8>(mIsPlayed_DemoFlagName_s.cstr()[0]) != botw::global_at<u8, 0x10263a00u>()) {
        if (rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x4fcu)) != nullptr &&
            botw::abi::call<s32>(0x02e1cc84u, &mIsPlayed_DemoFlagName_s, 0) == 0) {
            aiChangeChildRaw(this, rodataStr<0x10158074u>(""));
            return;
        }
    }

    actor = rawPtr(mActor);
    const u16 flags_d0 =
        static_cast<u16>(fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(actor, 0x390u)), 0xd0u));
    if (((flags_d0 >> 7) & 1u) != 0u) {
        botw::abi::call<void>(0x02c1a484u, actor);
        actor = rawPtr(mActor);
        if (((static_cast<u16>(
                  fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(actor, 0x390u)), 0xd0u)) >>
              7) &
             1u) != 0u) {
            if (botw::abi::call<s32>(0x02b7a89cu, actor, half_hp) == 0) {
                if (void* ctrl = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u))) {
                    botw::GuestLocal<sead::SafeString> key(rodataStr<0x10158064u>(""));
                    botw::abi::call<void>(0x0370e85cu, ctrl, key.ptr());
                }
                aiChangeChildRaw(this, rodataStr<0x10158088u>(""));
                botw::abi::call<void>(0x02b7580cu, rawPtr(mActor));
                return;
            }
            actor = rawPtr(mActor);
        }
    }

    if (rawPtr(fieldAt<gptr<void>>(actor, 0xfcu)) == nullptr) {
        void* p4fc = rawPtr(fieldAt<gptr<void>>(actor, 0x4fcu));
        if (p4fc == nullptr ||
            ((static_cast<u32>(fieldAt<be<u32>>(p4fc, 0x0u)) >> 17) & 1u) == 0u) {
            if (void* ctrl = rawPtr(fieldAt<gptr<void>>(actor, 0x394u))) {
                botw::abi::call<void>(0x0370ea10u, ctrl);
                actor = rawPtr(mActor);
            }
        }
    }

    const auto* count_ptr = virtualCall<const be<s32>*>(actor, 0xe8u, 86u);
    if (count_ptr == nullptr || static_cast<s32>(*count_ptr) > 0)
        aiChangeChildRaw(this, rodataStr<0x1015806cu>(""));
    else
        aiChangeChildRaw(this, rodataStr<0x101580a4u>(""));
}

void SiteBossRoot::leave_() {
    void* site_boss = dynamicCast<SiteBossTypeNode>(rawPtr(mActor), 0xE8u);
    if (!site_boss)
        return;

    void* actor = rawPtr(mActor);
    if (botw::abi::call<bool>(0x030ea31cu, rawPtr(fieldAt<gptr<void>>(actor, 0x390u)))) {
        if (!botw::abi::call<bool>(0x02b7a89cu, rawPtr(mActor), 0.5f)) {
            pushRootDemoState(rawPtr(mActor));
            botw::abi::call<void>(0x02b757d4u, rawPtr(mActor), 1);
        }
        if (void* link = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
            void* tag = botw::global_ptr_at<u8, 0x10549dd0u>();
            botw::abi::call<void>(0x0344ae90u, link, tag);
            botw::abi::call<void>(0x0344afc8u, link, tag);
        }
        if (botw::abi::call<bool>(0x02b7a89cu, rawPtr(mActor), 0.5f)) {
            u32 boss_flags = fieldAt<be<u32>>(site_boss, 0xF00u);
            if ((boss_flags & 0x80u) != 0u)
                fieldAt<be<u32>>(site_boss, 0xF00u) = boss_flags & ~0x80u;
            botw::abi::call<void>(0x02488fd0u, site_boss);
        }
    } else if (botw::abi::call<bool>(0x0315aec8u,
                                     rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x390u)))) {
        if (void* ctrl = virtualCall<void*>(site_boss, 0xE8u, 126))
            virtualCall<void>(ctrl, 0x1Cu, 11, static_cast<u8*>(site_boss) + 0xE8Cu);
        botw::abi::call<void>(0x02488fd0u, site_boss);
    }

    botw::abi::call<void>(0x024879ccu, site_boss);
    botw::abi::call<void>(0x02489020u, site_boss);
    botw::abi::call<void>(0x03078afcu, 0);
}

bool SiteBossRoot::handleMessage_(const ksys::Message& message) {
    const auto* msg_type = virtualCall<const be<u32>*>(&message, 0x00u, 3);
    return *msg_type == 0x03000007u;
}

void SiteBossRoot::loadParams_() {
    getStaticParam(&mOffFlagIndexAtClipping_s, "OffFlagIndexAtClipping");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mForceRecoverHitMax_s, "ForceRecoverHitMax");
    getStaticParam(&mForceRecoverDamageMax_s, "ForceRecoverDamageMax");
    getStaticParam(&mAddForceRecoverHitNum_s, "AddForceRecoverHitNum");
    getStaticParam(&mAddForceRecoverDamage_s, "AddForceRecoverDamage");
    getStaticParam(&mBlownOffAtWeakPointHitNum_s, "BlownOffAtWeakPointHitNum");
    getStaticParam(&mDemoPlayHPRate_s, "DemoPlayHPRate");
    getStaticParam(&mWeakPointDamageRate_s, "WeakPointDamageRate");
    getStaticParam(&mIsRemainBoss_s, "IsRemainBoss");
    getStaticParam(&mDemoName_s, "DemoName");
    getStaticParam(&mNormalEntryName_s, "NormalEntryName");
    getStaticParam(&mAtDownEntryName_s, "AtDownEntryName");
    getStaticParam(&mIsPlayed_DemoFlagName_s, "IsPlayed_DemoFlagName");
    getMapUnitParam(&mUniqueNameMessageLabel_m, "UniqueNameMessageLabel");
}

bool SiteBossRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dae0u, 0x1048dae4u, 0x10157fbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10157facu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10157f9cu>>(type);
}

bool SiteBossRoot::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x028c5430, &SiteBossRoot::init_);
BOTW_EXPORT(0x028c573c, &SiteBossRoot::enter_);
BOTW_EXPORT(0x028c63c0, &SiteBossRoot::leave_);
BOTW_EXPORT(0x028c65a8, &SiteBossRoot::loadParams_);
BOTW_EXPORT(0x028c67bc, &SiteBossRoot::handleMessage_);

BOTW_EXPORT(0x028c70dc, &SiteBossRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028d437c, &siteBossSpearRoot_enter);
BOTW_EXPORT(0x028d6d40, &siteBossSpearRoot_calc);
BOTW_EXPORT(0x028d8608, &SiteBossRoot::hasPreDeleteCb);

} // namespace uking::ai
