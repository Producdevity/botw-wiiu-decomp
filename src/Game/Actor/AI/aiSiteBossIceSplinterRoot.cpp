// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossIceSplinterRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using ActorExtTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485ce0u, 0x10485ce4u, 0x10155c8cu>;
using IceSplinterHitTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485e9cu, 0x10486518u, 0x10155c6cu>;

struct IceSplinterMatrix33 {
    be<f32> m[3][3]{};
};
BOTW_CHECK_SIZE(IceSplinterMatrix33, 0x24);

struct IceSplinterQuat {
    be<f32> x{};
    be<f32> y{};
    be<f32> z{};
    be<f32> w{};
};
BOTW_CHECK_SIZE(IceSplinterQuat, 0x10);

struct IceSplinterActorRef {
    be<u8> acquired{};
    u8 pad1[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(IceSplinterActorRef, 0x0c);

struct IceSplinterQueryIter {
    gptr<gptr<void>> cur{};
    u8 pad4[4]{};
    gptr<gptr<void>> end{};
    u8 padC[4]{};
    be<u32> vtbl{};
};
BOTW_CHECK_SIZE(IceSplinterQueryIter, 0x14);

constexpr f32 kRayVelScale = 0.2f;
constexpr f32 kAngularEps = 1.1920928955078125e-7f;
constexpr f32 kBindYOffset = 0.05f;
constexpr u32 kHitMessageId = 0x08000004u;

f32 getIceSplinterTimeScale() {
    void* world_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
    const u32 core_id = botw::abi::call<u32>(0x04005070u);
#if BOTW_GUEST_LAYOUT
    const u32 slot = static_cast<u32>(*botw::guest_to_host<be<u32>>(0x1054aba0u + (core_id << 2)));
#else
    const u32 slot =
        (core_id < 3u) ? static_cast<u32>(botw::global_at<be<u32>[3], 0x1054aba0u>()[core_id]) : 0u;
#endif
    const u32 idx = (slot < 3u) ? slot : 0u;
    const auto* scale_ptr = rawPtr(fieldAt<gptr<const be<f32>>>(world_mgr, 0xc0u + idx * 4u));
    return static_cast<f32>(*scale_ptr);
}

IceSplinterQuat quatFromMatrix(const IceSplinterMatrix33& m) {
    const f32 m00 = m.m[0][0];
    const f32 m01 = m.m[0][1];
    const f32 m02 = m.m[0][2];
    const f32 m10 = m.m[1][0];
    const f32 m11 = m.m[1][1];
    const f32 m12 = m.m[1][2];
    const f32 m20 = m.m[2][0];
    const f32 m21 = m.m[2][1];
    const f32 m22 = m.m[2][2];

    const f32 trace = (m00 + m11) + m22;
    const f32 w2 = (trace + 1.0f) * 0.25f;
    const f32 x2 = std::fma(-0.5f, m11 + m22, w2);
    const f32 y2 = std::fma(-0.5f, m22 + m00, w2);
    const f32 z2 = std::fma(-0.5f, m00 + m11, w2);

    IceSplinterQuat q{};
    auto scaleFactor = [](f32 d) -> f32 { return d > 0.0f ? invSqrt(d) : 0.0f; };

    if (w2 > x2 && w2 > y2 && w2 > z2) {
        const f32 s = scaleFactor(w2);
        const f32 k = s * 0.25f;
        q.x = (m21 - m12) * k;
        q.y = (m02 - m20) * k;
        q.z = (m10 - m01) * k;
        q.w = w2 * s;
    } else if (x2 > y2 && x2 > z2) {
        const f32 s = scaleFactor(x2);
        const f32 k = s * 0.25f;
        q.x = x2 * s;
        q.y = (m01 + m10) * k;
        q.z = (m02 + m20) * k;
        q.w = (m21 - m12) * k;
    } else if (y2 > z2) {
        const f32 s = scaleFactor(y2);
        const f32 k = s * 0.25f;
        q.x = (m01 + m10) * k;
        q.y = y2 * s;
        q.z = (m12 + m21) * k;
        q.w = (m02 - m20) * k;
    } else {
        const f32 s = scaleFactor(z2);
        const f32 k = s * 0.25f;
        q.x = (m02 + m20) * k;
        q.y = (m12 + m21) * k;
        q.z = z2 * s;
        q.w = (m10 - m01) * k;
    }
    return q;
}

} // namespace

bool SiteBossIceSplinterRoot::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x0263e43cu, this, heap))
        return false;

    if (void* actor_ext = dynamicCast<ActorExtTypeNode>(rawPtr(mActor), 0xE8u))
        fieldAt<gptr<void>>(actor_ext, 0x70C) = &fieldAt<u8>(this, 0x1A4);

    botw::abi::call<void>(0x037ad824u, rawPtr(mActor), 64);
    fieldAt<be<f32>>(this, 0x17C) = 0.0f;
    return true;
}

void SiteBossIceSplinterRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0263e6fcu, this, params);
    fieldAt<be<bool>>(this, 0x164) = false;
    fieldAt<be<f32>>(this, 0x17C) = 0.0f;
    fieldAt<be<bool>>(this, 0x160) = false;
    fieldAt<be<bool>>(this, 0x162) = false;
    fieldAt<be<bool>>(this, 0x161) = false;
    fieldAt<be<bool>>(this, 0x163) = false;
    fieldAt<be<f32>>(this, 0x174) = 0.0f;
    fieldAt<be<f32>>(this, 0x178) = *fieldAt<gptr<const be<f32>>>(this, 0x24);
    botw::abi::call<void>(0x037afdc0u, rawPtr(mActor), 128);

    auto* actor = rawPtr(mActor);
    if (void* obj = rawPtr(fieldAt<gptr<void>>(actor, 0x330))) {
        void* target = nullptr;
        if (static_cast<u32>(fieldAt<be<u32>>(obj, 0x1C)) != 0u)
            target = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(obj, 0x24)), 0x00));
        fieldAt<be<u8>>(target, 0x12) = static_cast<u8>(fieldAt<be<u8>>(target, 0x12)) | 32u;
        actor = rawPtr(mActor);
    }

    if (void* phys = rawPtr(fieldAt<gptr<void>>(actor, 0xF4))) {
        botw::GuestLocal<be<s32>> val(19);
        botw::abi::call<void>(0x03487360u, phys, val.ptr());
    }

    fieldAt<be<f32>>(this, 0x168) = 3.1415927410125732f;
    fieldAt<be<f32>>(this, 0x170) = 0.05999999865889549f;
    fieldAt<be<f32>>(this, 0x16C) = 3.1415927410125732f;

    const auto& vec = botw::global_at<sead::Vector3f, 0x10549e00u>();
    fieldAt<be<f32>>(this, 0x18C) = vec.x;
    fieldAt<be<f32>>(this, 0x190) = vec.y;
    fieldAt<be<f32>>(this, 0x194) = vec.z;

    botw::GuestLocal<sead::Vector3f> rot_speed;
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = fieldAt<be<u32>>(this, 0x0Cu);
    const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 0x11Cu);
    botw::abi::call<void>(fn, rot_speed.ptr(), this);
#endif
    fieldAt<be<f32>>(this, 0x180) = rot_speed->x;
    fieldAt<be<f32>>(this, 0x184) = rot_speed->y;
    fieldAt<be<f32>>(this, 0x188) = rot_speed->z;
}

bool SiteBossIceSplinterRoot::checkLaunchedCollision_() {
    botw::GuestLocal<sead::Vector3f> pos(actorPosition(rawPtr(mActor)));
    void* body = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0xf4u));
    if (body == nullptr)
        return false;

    botw::GuestLocal<be<s32>> zero(0);
    botw::abi::call<void>(0x03487360u, body, zero.ptr());

    botw::GuestLocal<sead::Vector3f> vel;
    botw::abi::call<void>(0x03488b40u, vel.ptr(), body);

    botw::GuestLocal<sead::Vector3f> end;
    end->x = pos->x + static_cast<f32>(vel->x) * kRayVelScale;
    end->y = pos->y + static_cast<f32>(vel->y) * kRayVelScale;
    end->z = pos->z + static_cast<f32>(vel->z) * kRayVelScale;

    botw::GuestLocal<LocalStorage<0x50u>> query;
    botw::abi::call<void>(0x034d1570u, query.ptr(), body, 128u, 0u,
                          &botw::global_at<u8, 0x10549fecu>(), 0u);
    botw::abi::call<void>(0x034d0170u, query.ptr(), pos.ptr(), end.ptr());

    void* filter = rawPtr(fieldAt<gptr<void>>(query.ptr(), 0x04u));
    if (filter == nullptr) {
        botw::abi::call<void>(0x034d16a0u, query.ptr(), 2u);
        return false;
    }

    fieldAt<be<u32>>(filter, 0x0cu) = 0u;
    fieldAt<be<u32>>(filter, 0x10u) = 0u;

    static constexpr u32 kLayers[3] = {8u, 9u, 2u};
    for (u32 layer : kLayers) {
        botw::GuestLocal<be<u32>> l1(layer);
        const u32 bit = botw::abi::call<u32>(0x0332ec0cu, l1.ptr());
        botw::GuestLocal<be<u32>> l2(layer);
        const u32 word_idx = botw::abi::call<u32>(0x0332ebe4u, l2.ptr());
        const u32 idx = word_idx < 2u ? word_idx : 0u;
        auto& mask = fieldAt<be<u32>>(filter, 0x0cu + idx * 4u);
        auto& clear = fieldAt<be<u32>>(filter, 0x14u + idx * 4u);
        mask = static_cast<u32>(mask) | bit;
        clear = static_cast<u32>(clear) & ~bit;
    }

    if (virtualCall<bool>(query.ptr(), 0x3cu, 2u, 1u)) {
        void* list = rawPtr(fieldAt<gptr<void>>(filter, 0x08u));
        void* filter_ctx = static_cast<u8*>(filter) + 0x34u;
        botw::GuestLocal<IceSplinterQueryIter> it;
        botw::abi::call<void>(0x034cefacu, it.ptr(), filter_ctx, list);
        botw::GuestLocal<IceSplinterQueryIter> end_it;
        botw::abi::call<void>(0x034cf0b4u, end_it.ptr(), filter_ctx, list, 1u);
        it->vtbl = 0x102ccd20u;
        end_it->vtbl = 0x102ccd20u;

        while (rawPtr(it->cur) != rawPtr(end_it->cur)) {
            void* entry = rawPtr(*rawPtr(it->cur));
            void* hit_body = rawPtr(fieldAt<gptr<void>>(entry, 0x04u));
            if (hit_body != nullptr) {
                void* hit_actor = rawPtr(fieldAt<gptr<void>>(hit_body, 0x60u));
                if (hit_actor != nullptr &&
                    dynamicCast<IceSplinterHitTypeNode>(hit_actor, 0x00u) != nullptr) {
                    botw::GuestLocal<IceSplinterActorRef> ref{};
                    ref->acquired = 0u;
                    ref->actor = 0u;
                    ref->flag = 0u;
                    botw::abi::call<void>(0x0312a6e4u, hit_actor, ref.ptr());
                    if (botw::abi::call<bool>(0x030e0790u, ref.ptr(), 1u)) {
                        botw::abi::call<void>(0x0263edb4u, this);
                        botw::GuestLocal<be<u32>> msg_id(kHitMessageId);
                        void* dst = botw::abi::call<void*>(0x030e0414u, ref.ptr());
                        botw::abi::call<void>(0x03799f3cu, rawPtr(mActor), dst, msg_id.ptr(), 0u,
                                              1u);
                        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                        botw::abi::call<void>(0x034d16a0u, query.ptr(), 2u);
                        return false;
                    }
                    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                }
            }

            do {
                it->cur = rawPtr(it->cur) + 1;
            } while (rawPtr(it->cur) != rawPtr(it->end) &&
                     (fieldAt<u8>(rawPtr(*rawPtr(it->cur)), 0x44u) & 1u) != 0u);
        }
    }

    if (static_cast<u8>(mIsDetached) == 0u && !virtualCall<bool>(this, 0x0cu, 54u)) {
        updateFlightRotation_();
    }

    botw::abi::call<void>(0x034d16a0u, query.ptr(), 2u);
    return true;
}

void SiteBossIceSplinterRoot::updateFlightRotation_() {
    const auto* dir_src = virtualCall<const sead::Vector3f*>(this, 0x0cu, 44u);
    botw::GuestLocal<sead::Vector3f> dir(*dir_src);
    const f32 sq_len = std::fma(static_cast<f32>(dir->z), static_cast<f32>(dir->z),
                                std::fma(static_cast<f32>(dir->x), static_cast<f32>(dir->x),
                                         static_cast<f32>(dir->y) * static_cast<f32>(dir->y)));
    if (sq_len > 0.0f) {
        const f32 inv_len = invSqrt(sq_len);
        dir->x = static_cast<f32>(dir->x) * inv_len;
        dir->y = static_cast<f32>(dir->y) * inv_len;
        dir->z = static_cast<f32>(dir->z) * inv_len;
    }

    botw::GuestLocal<IceSplinterMatrix33> basis;
    botw::abi::call<void>(0x037d0130u, basis.ptr(), dir.ptr(),
                          &botw::global_at<sead::Vector3f, 0x10549de8u>(), 1u);

    const f32 time_scale = getIceSplinterTimeScale();
    mSpinAngle =
        std::fma(static_cast<f32>(*mRotateSpeed_s), time_scale, static_cast<f32>(mSpinAngle));

    botw::GuestLocal<IceSplinterMatrix33> spin;
    botw::abi::call<void>(0x0203d528u, spin.ptr(), &botw::global_at<sead::Vector3f, 0x10549ddcu>(),
                          static_cast<f32>(mSpinAngle));

    IceSplinterMatrix33 combined{};
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            const f32 p0 = static_cast<f32>(basis->m[r][0]) * static_cast<f32>(spin->m[0][c]);
            const f32 p1 =
                std::fma(static_cast<f32>(basis->m[r][1]), static_cast<f32>(spin->m[1][c]), p0);
            combined.m[r][c] =
                std::fma(static_cast<f32>(basis->m[r][2]), static_cast<f32>(spin->m[2][c]), p1);
        }
    }

    botw::GuestLocal<IceSplinterQuat> quat(quatFromMatrix(combined));
    void* body = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0xf4u));
    botw::abi::call<void>(0x0348a7ccu, body, quat.ptr(), kAngularEps);
}

void SiteBossIceSplinterRoot::updateBindState_() {
    if (static_cast<u8>(mIsDetached) == 0u || virtualCall<bool>(this, 0x0cu, 54u))
        return;

    const auto* pos_src = virtualCall<const sead::Vector3f*>(this, 0x0cu, 44u);
    botw::GuestLocal<sead::Vector3f> pos(*pos_src);
    pos->y = static_cast<f32>(pos->y) - kBindYOffset;
    virtualCall<void>(this, 0x0cu, 45u, pos.ptr());
    virtualCall<void>(this, 0x0cu, 48u, &mRotSpeed);
}

void SiteBossIceSplinterRoot::startFall_() {
    mPendingFall = 0u;
    mIsDetached = 1u;
    if (void* body = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0xf4u)))
        botw::abi::call<void>(0x03489294u, body, 0u);

    const auto* pos_src = virtualCall<const sead::Vector3f*>(this, 0x0cu, 44u);
    botw::GuestLocal<sead::Vector3f> pos(*pos_src);
    pos->y = static_cast<f32>(pos->y) - kBindYOffset;
    virtualCall<void>(this, 0x0cu, 45u, pos.ptr());
    virtualCall<void>(this, 0x0cu, 46u, 1.0f);

    const auto* fall_rot = rawPtr(mRotateSpeedAtFall_s);
    mRotSpeed.x = fall_rot->x;
    mRotSpeed.y = fall_rot->y;
    mRotSpeed.z = fall_rot->z;

    auto* rng = globalRandom();
    // Wii U v208 rodata stores 0.4f rounded up to 0x3eccccce.
    const f32 x_scale = std::bit_cast<f32>(0x3eccccceu);
    mRotSpeed.x = static_cast<f32>(mRotSpeed.x) * std::fma(randomF32(rng), x_scale, 0.8f);
    mRotSpeed.y = static_cast<f32>(mRotSpeed.y) * std::fma(randomF32(rng), 1.7f, 0.3f);
    mRotSpeed.z = static_cast<f32>(mRotSpeed.z) * std::fma(randomF32(rng), 1.7f, 0.3f);

    if ((static_cast<s32>(*mCount_m) % 3) == 0) {
        mRotSpeed.y = -static_cast<f32>(mRotSpeed.y);
        mRotSpeed.z = -static_cast<f32>(mRotSpeed.z);
    }
    if ((static_cast<s32>(*mCount_m) & 1) == 0)
        mRotSpeed.y = -static_cast<f32>(mRotSpeed.y);

    virtualCall<void>(this, 0x0cu, 48u, &mRotSpeed);
    aiChangeChildRaw(this, rodataStr<0x10155d14u>("\347\231\272\345\260\204"));
}

void SiteBossIceSplinterRoot::triggerReflect_() {
    mPendingReflect = 0u;
    if (!virtualCall<bool>(this, 0x0cu, 54u))
        return;

    auto* actor = rawPtr(mActor);
    botw::GuestLocal<sead::SafeString> atk_player(rodataStr<0x10155d1cu>("AtkPlayer"));
    botw::abi::call<void>(0x02c19ac4u, actor, atk_player.ptr(), 0u);
    botw::abi::call<void>(0x02c19ee0u, actor, atk_player.ptr(), 0u);

    botw::GuestLocal<sead::SafeString> atk_body(rodataStr<0x10155d0cu>("AtkBody"));
    botw::abi::call<void>(0x02c19c50u, actor, atk_body.ptr());
    botw::abi::call<void>(0x02c1a178u, actor, atk_body.ptr(), 0u);

    void* atk_mgr = botw::abi::call<void*>(0x02c199c0u, actor);
    botw::abi::call<void>(0x02c14f90u, atk_mgr, 8u, 4u, static_cast<u32>(*mReflectAtkPower_s), 0u,
                          0u, 1u, -1, 0u, 1u, -1, 0.0f);

    const auto* hit_rot = rawPtr(mRotateSpeedAtHit_s);
    mRotSpeed.x = hit_rot->x;
    mRotSpeed.y = hit_rot->y;
    mRotSpeed.z = hit_rot->z;
    virtualCall<void>(this, 0x0cu, 48u, &mRotSpeed);
}

void SiteBossIceSplinterRoot::calc_() {
    botw::abi::call<void>(0x0263f3a0u, this);

    if (static_cast<u8>(mResetBodyFlag) != 0u) {
        if (void* body = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0xf4u))) {
            botw::GuestLocal<be<s32>> zero(0);
            botw::abi::call<void>(0x03487360u, body, zero.ptr());
        }
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x10155d14u>("\347\231\272\345\260\204"))) {
        if (!checkLaunchedCollision_())
            return;
    }

    updateBindState_();

    if (static_cast<u8>(mPendingFall) != 0u)
        startFall_();

    if (static_cast<u8>(mPendingReflect) != 0u)
        triggerReflect_();
}

void SiteBossIceSplinterRoot::loadParams_() {
    botw::abi::call<void>(0x02640d0cu, this);
    getStaticParam(&mReflectAtkPower_s, "ReflectAtkPower");
    getStaticParam(&mChaseAngleMin_s, "ChaseAngleMin");
    getStaticParam(&mRotateSpeed_s, "RotateSpeed");
    getStaticParam(&mBindNodeName0_s, "BindNodeName0");
    getStaticParam(&mBindNodeName1_s, "BindNodeName1");
    getStaticParam(&mChaseParentNode_s, "ChaseParentNode");
    getStaticParam(&mBindOffset0_s, "BindOffset0");
    getStaticParam(&mBindOffset1_s, "BindOffset1");
    getStaticParam(&mBindOffset2_s, "BindOffset2");
    getStaticParam(&mBindOffset3_s, "BindOffset3");
    getStaticParam(&mBindOffset4_s, "BindOffset4");
    getStaticParam(&mBindOffset5_s, "BindOffset5");
    getStaticParam(&mBindOffset6_s, "BindOffset6");
    getStaticParam(&mBindOffset7_s, "BindOffset7");
    getStaticParam(&mBindOffset8_s, "BindOffset8");
    getStaticParam(&mRotateSpeedAtHit_s, "RotateSpeedAtHit");
    getStaticParam(&mRotateSpeedAtFall_s, "RotateSpeedAtFall");
    getMapUnitParam(&mCount_m, "Count");
}

void SiteBossIceSplinterRoot::leave_() { botw::abi::call<void>(0x02640d08u, this); }

bool SiteBossIceSplinterRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db04u, 0x1048db00u, 0x10155c9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488fc8u, 0x1048c144u, 0x10155c5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10155c4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10155c3cu>>(type);
}

BOTW_EXPORT(0x028b30d4, &SiteBossIceSplinterRoot::init_);
BOTW_EXPORT(0x028b31ac, &SiteBossIceSplinterRoot::enter_);
BOTW_EXPORT(0x028b32ec, &SiteBossIceSplinterRoot::calc_);
BOTW_EXPORT(0x028b4218, &SiteBossIceSplinterRoot::loadParams_);
BOTW_EXPORT(0x028b3080, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0263e390u>);
BOTW_EXPORT(0x028b4214, &SiteBossIceSplinterRoot::leave_);
BOTW_EXPORT(0x028b6260, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028b6350, &SiteBossIceSplinterRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
