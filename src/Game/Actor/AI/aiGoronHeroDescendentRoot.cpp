// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGoronHeroDescendentRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace {

using BaseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10104a80u>;

struct GoronActorView {
    BOTW_PAD(0x00, 0x54);
    u8 mState54{};
    BOTW_PAD(0x55, 0x21f);
    u8 mSub274[0x0c]{};
    BOTW_PAD(0x280, 0xe4);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0x2c);
    gptr<void> mAsList394{};
    BOTW_PAD(0x398, 0x38);
    gptr<void> mSub3D0{};
};
BOTW_CHECK_OFFSET(GoronActorView, mState54, 0x54);
BOTW_CHECK_OFFSET(GoronActorView, mSub274, 0x274);
BOTW_CHECK_OFFSET(GoronActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(GoronActorView, mAsList394, 0x394);
BOTW_CHECK_OFFSET(GoronActorView, mSub3D0, 0x3d0);

struct GoronActorLink {
    gptr<void> mMgr{};
    be<s32> mIndex{};
    u8 mFlag{};
    u8 mPad[3]{};
};
BOTW_CHECK_SIZE(GoronActorLink, 0x0c);

struct GoronActorRef {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(GoronActorRef, 0x0c);

struct GoronMtx48 {
    be<u32> mWords[12]{};
};
BOTW_CHECK_SIZE(GoronMtx48, 0x30);

struct GoronParamPack {
    GoronParamPack() {
        botw::abi::call<void>(0x0420cbd8u, mEntries, 0x20u, 0x34u, 0x0266f268u);
        mHead = 0u;
    }

    ~GoronParamPack() {
        botw::abi::call<void>(0x0420cd64u, mEntries, 0x20u, 0x34u, 0x0266f304u, 0u, 0u);
    }

    u8 mEntries[0x680]{};
    be<u32> mHead{};
};
BOTW_CHECK_SIZE(GoronParamPack, 0x684);

inline void* ptrAt(void* obj, u32 offset) { return static_cast<u8*>(obj) + offset; }

void copyVec3Raw(void* dst, const void* src) {
    fieldAt<be<u32>>(dst, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x0u));
    fieldAt<be<u32>>(dst, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x4u));
    fieldAt<be<u32>>(dst, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(src, 0x8u));
}

void readActorPosRaw(void* dst, const void* actor) {
    fieldAt<be<u32>>(dst, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x204u));
    fieldAt<be<u32>>(dst, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x214u));
    fieldAt<be<u32>>(dst, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x224u));
}

f32 s32ToFloatViaMagic(u32 raw_s32) {
    const f64 magic = botw::global_at<be<f64>, 0x10104ee8u>();
    const u64 bits = (0x43300000ull << 32) | (raw_s32 ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - magic);
}

bool isCurrentChildNamed(const ksys::act::ai::Ai* self, u32 guest_name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(guest_name_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

bool isCurrentChildEqOne(const ksys::act::ai::Ai* self, u32 guest_name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(guest_name_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) == 1u;
}

bool isChildFinished(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    return virtualCall<u32>(child, 0x0cu, 4u) != 0u;
}

void changeChildWithVec3(ksys::act::ai::Ai* self, u32 child_name_addr, u32 key_addr,
                         const sead::Vector3f* vec, bool has_int, u32 int_key_addr = 0u,
                         u32 int_val = 0u) {
    botw::GuestLocal<GoronParamPack> pack;
    if (has_int) {
        botw::GuestLocal<sead::SafeString> int_key(sead::SafeString::fromGuestAddr(int_key_addr));
        botw::abi::call<void>(0x030ec860u, pack.ptr(), int_val, int_key.ptr(), 0xffffffffu);
    }
    botw::GuestLocal<sead::SafeString> vec_key(sead::SafeString::fromGuestAddr(key_addr));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), vec, vec_key.ptr(), 0xffffffffu);
    botw::abi::call<void>(kAiChangeChildByName, self, ptrFromGuest<const char>(child_name_addr),
                          pack.ptr());
}

#if BOTW_GUEST_LAYOUT
void initVec3(void* base, u32 offset, f32 x, f32 y, f32 z) {
    fieldAt<be<f32>>(base, offset) = x;
    fieldAt<be<f32>>(base, offset + 4u) = y;
    fieldAt<be<f32>>(base, offset + 8u) = z;
}

void initLinkRecord(void* base, u32 offset) {
    fieldAt<be<u32>>(base, offset) = 0xffffffffu;
    fieldAt<be<u32>>(base, offset + 4u) = 0xffffffffu;
    fieldAt<be<u32>>(base, offset + 8u) = 0u;
    fieldAt<be<u32>>(base, offset + 12u) = 0u;
}

void initLinkSlot(void* base, u32 offset, u32 derived_vtable) {
    u8* slot = static_cast<u8*>(base) + offset;
    fieldAt<be<u32>>(slot, 0x20u) = 0x10104ac0u;
    botw::abi::call<void>(0x0378dca0u, slot);
    initLinkRecord(slot, 0x0cu);
    fieldAt<u8>(slot, 0x1cu) = 0u;
    fieldAt<be<u32>>(slot, 0x20u) = derived_vtable;
}
#endif

} // namespace

GoronHeroDescendentRoot* GoronHeroDescendentRoot::construct(GoronHeroDescendentRoot* self,
                                                            const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<GoronHeroDescendentRoot*>(kOperatorNew, 0x1acu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10105240u);

    for (u32 off = 0x20u; off <= 0x38u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<gptr<const void>>(self, 0x3cu) = gptr<const void>::from_raw(0x10263a00u);
    fieldAt<gptr<const void>>(self, 0x40u) = gptr<const void>::from_raw(0x10263910u);
    fieldAt<be<u32>>(self, 0x44u) = 0u;

    for (u32 off = 0x48u; off <= 0x4cu; ++off)
        fieldAt<u8>(self, off) = 0u;

    fieldAt<sead::Vector3f>(self, 0xb0u) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<be<f32>>(self, 0xbcu) = 0.0f;
    fieldAt<be<u32>>(self, 0xc0u) = 0x08000000u;

    initVec3(self, 0xc4u, 0.0f, 0.0f, 0.0f);
    initVec3(self, 0xd0u, 0.0f, 0.0f, 0.0f);
    initVec3(self, 0xdcu, -1.0f, -1.0f, 0.0f);

    initLinkRecord(self, 0xe8u);
    for (u32 off = 0xf8u; off <= 0x104u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x108u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x10cu) = 0x08000040u;
    fieldAt<u8>(self, 0x110u) = 0u;
    fieldAt<be<u32>>(self, 0x114u) = 0x10104aa8u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x118u);
    fieldAt<be<u32>>(self, 0x124u) = 0u;

    initLinkSlot(self, 0x128u, 0x10104b20u);
    initLinkSlot(self, 0x14cu, 0x10104b40u);
    initLinkSlot(self, 0x170u, 0x10104ae0u);
    fieldAt<be<u32>>(self, 0x194u) = 0x08000000u;

    fieldAt<u8>(self, 0x198u) = 0u;
    fieldAt<be<u32>>(self, 0x19cu) = 0x10104b60u;
    fieldAt<gptr<void>>(self, 0x1a0u) = self;
    fieldAt<be<u32>>(self, 0x1a4u) = 0x0000ffffu;
    fieldAt<be<u32>>(self, 0x1a8u) = 0x0266e08cu;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void GoronHeroDescendentRoot::calc_() {
    if (botw::abi::call<u32>(0x037b84ecu, this) != 0u)
        return;

    botw::abi::call<void>(0x0266a970u, this);

    botw::GuestLocal<sead::Vector3f> follow_offset;
    copyVec3Raw(follow_offset.ptr(), rawPtr(mPlayerFollowOffset_s));
    void* player_mtx = botw::abi::call<void*>(0x02b62a60u);
    botw::abi::call<void>(0x03c6fe08u, player_mtx, follow_offset.ptr(), follow_offset.ptr());
    auto* player_pos = botw::abi::call<sead::Vector3f*>(0x02b62a40u);

    botw::GuestLocal<sead::Vector3f> target_pos;
    if (botw::abi::call<u32>(0x0266b1c8u, this, player_pos) != 0u) {
        copyVec3Raw(target_pos.ptr(), player_pos);
        if (void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u)) {
            const f32 dist_param = botw::global_at<be<f32>, 0x10104fa8u>();
            botw::GuestLocal<sead::Vector3f> nav_out;
            botw::abi::call<void>(0x034677b0u, nav, nav_out.ptr(), target_pos.ptr(), player_pos,
                                  dist_param);
            botw::abi::call<void>(0x0347339cu, nav_out.ptr(), 2u);
        }
    } else {
        botw::GuestLocal<sead::Vector3f> actor_pos;
        readActorPosRaw(actor_pos.ptr(), rawPtr(mActor));
        const f32 d = botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), player_pos);
        const f32 threshold = botw::global_at<be<f32>, 0x10104f9cu>();
        if (d < threshold) {
            copyVec3Raw(target_pos.ptr(), player_pos);
        } else {
            target_pos->x = static_cast<f32>(player_pos->x + follow_offset->x);
            target_pos->y = static_cast<f32>(player_pos->y + follow_offset->y);
            target_pos->z = static_cast<f32>(player_pos->z + follow_offset->z);
        }
    }

    botw::GuestLocal<sead::Vector3f> actor_pos_for_dist;
    readActorPosRaw(actor_pos_for_dist.ptr(), rawPtr(mActor));
    const f32 dist = botw::abi::call<f32>(0x03c6fd44u, actor_pos_for_dist.ptr(), target_pos.ptr());

    botw::abi::call<void>(0x0266b270u, this);
    botw::abi::call<void>(0x037924b4u, ptrAt(this, 0xdcu));
    const u32 zero_bits = botw::global_at<be<u32>, 0x101048e0u>();
    const f32 zero = std::bit_cast<f32>(zero_bits);
    if (botw::abi::call<u32>(0x0379253cu, ptrAt(this, 0xdcu), zero) != 0u)
        botw::abi::call<void>(0x030731ecu, 0x10u);

    const u32 target_param_bits = botw::global_at<be<u32>, 0x10104facu>();
    if (void* target = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
        const bool is_active = isCurrentChildNamed(this, 0x10104fc8u) ||
                               botw::abi::call<u32>(0x0266b3d4u, this) != 0u ||
                               botw::abi::call<u32>(0x0266b470u, this) != 0u;
        const u32 cur_flags = static_cast<u32>(fieldAt<be<u32>>(target, 0xe8u));
        fieldAt<be<u32>>(target, 0xe8u) =
            is_active ? ((cur_flags | 0x400u) & ~0x800u) : (cur_flags & ~0xc00u);
        auto* param =
            botw::abi::call<be<u32>*>(0x03456f8cu, rawPtr(fieldAt<gptr<void>>(target, 0x24u)));
        *param = target_param_bits;
    }

    if (botw::abi::call<u32>(0x0266aa78u, this) != 0u)
        return;

    const u32 reset_bits = botw::global_at<be<u32>, 0x10104d64u>();
    if (botw::abi::call<u32>(0x0266b630u, this) == 0u) {
        if (mFlag144 != 0u) {
            mFlag144 = 0u;
            botw::abi::call<void>(0x0378da14u, mSub128);
            virtualCall<void>(mSub128, 0x20u, 2u);
            if (!isCurrentChildEqOne(this, 0x10104fc8u)) {
                mFlag48 = 1u;
                botw::abi::call<void>(0x0339c020u, rawPtr(mActor), 0u);
                botw::abi::call<void>(0x02e1cb18u, 0u, &mFollowModeFlagName_s, 0u);

                botw::GuestLocal<sead::SafeString> bone_key(
                    sead::SafeString::fromGuestAddr(0x10104fb8u));
                const u32 bone_idx = botw::abi::call<u32>(
                    0x03985f28u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x330u)),
                    bone_key.ptr());
                botw::GuestLocal<be<u32>> bone_local(bone_idx);
                void* as_list = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u));
                botw::abi::call<void>(0x037114d0u, as_list, 0u);
                botw::abi::call<void>(0x03718858u, rawPtr(fieldAt<gptr<void>>(as_list, 0x98u)),
                                      bone_local.ptr(), 3u, 1u);
                botw::abi::call<void>(0x03717e4cu, rawPtr(fieldAt<gptr<void>>(as_list, 0x98u)), 0u);

                botw::abi::call<void>(0x037b8798u, this, ptrFromGuest<void>(0x10104fd0u), 1u, 2u,
                                      0u);
                botw::abi::call<void>(0x0266b744u, this, target_pos.ptr());
                changeChildWithVec3(this, 0x10104fc8u, 0x10105044u, target_pos.ptr(), false);
                return;
            }
        }

        if (mFlag168 != 0u) {
            mFlag168 = 0u;
            mFlag48 = 0u;
            mFlag49 = 1u;
            botw::abi::call<void>(0x0378da14u, mSub14C);
            virtualCall<void>(mSub14C, 0x20u, 2u);
            const f32 delay_f = s32ToFloatViaMagic(static_cast<u32>(*rawPtr(mGuardEndDelayTime_s)));
            fieldAt<be<f32>>(this, 0xc4u) = delay_f;
            fieldAt<be<f32>>(this, 0xc8u) = delay_f;
            fieldAt<be<u32>>(this, 0xccu) = reset_bits;
        }

        if (mFlag49 != 0u) {
            botw::abi::call<void>(0x037924b4u, ptrAt(this, 0xc4u));
            const f32 timer = fieldAt<be<f32>>(this, 0xc4u);
            const f32 limit = botw::global_at<be<f32>, 0x10104fb0u>();
            if (!(timer > limit)) {
                mFlag49 = 0u;
                botw::abi::call<void>(0x0339bf38u, rawPtr(mActor));
                botw::abi::call<void>(0x0370e02cu,
                                      rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)));
                botw::abi::call<void>(
                    0x0370d910u, rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x394u)), 2u, 0u, 1u);
                botw::abi::call<void>(0x0266ab80u, this);
                return;
            }
        }
    }

    if (static_cast<u32>(mFieldC0) == 0x08000063u &&
        botw::abi::call<u32>(0x0266b630u, this) == 0u &&
        botw::abi::call<u32>(0x0266b3d4u, this) == 0u && mFlag48 == 0u && mFlag49 == 0u) {
        botw::GuestLocal<be<u32>> msg_id(0x0800005eu);
        botw::abi::call<void>(0x03799f3cu, rawPtr(mActor), ptrAt(this, 0xe8u), msg_id.ptr(), 0u,
                              1u);
        botw::abi::call<void>(0x0266b8fcu, this);
        return;
    }

    u32 follow_mode = 0u;
    if (botw::abi::call<u32>(0x0266bb40u, this) != 0u && mFlag48 == 0u && mFlag49 == 0u) {
        botw::abi::call<void>(0x037924b4u, ptrAt(this, 0xd0u));
        follow_mode = botw::abi::call<u32>(0x02e1cc84u, &mFollowModeFlagName_s, 0u);
        botw::GuestLocal<sead::SafeString> whistle_key(
            sead::SafeString::fromGuestAddr(0x10105084u));
        if (botw::abi::call<u32>(0x02e1db10u, whistle_key.ptr()) != 0u) {
            const f32 separate_dist = static_cast<f32>(*rawPtr(mPlayerSeparateDist_s));
            if (dist > separate_dist) {
                const u32 val_fb4 = botw::global_at<be<u32>, 0x10104fb4u>();
                fieldAt<be<u32>>(this, 0xdcu) = val_fb4;
                fieldAt<be<u32>>(this, 0xe0u) = val_fb4;
                fieldAt<be<u32>>(this, 0xe4u) = reset_bits;
            } else {
                const u32 react_time = (follow_mode != 0u)
                                           ? static_cast<u32>(*rawPtr(mWhistleReactTimeStop_s))
                                           : static_cast<u32>(*rawPtr(mWhistleReactTimeGo_s));
                const f32 react_f = s32ToFloatViaMagic(react_time);
                fieldAt<be<f32>>(this, 0xd0u) = react_f;
                fieldAt<be<f32>>(this, 0xd4u) = react_f;
                fieldAt<be<u32>>(this, 0xd8u) = reset_bits;
            }
        }
        if (botw::abi::call<u32>(0x0379253cu, ptrAt(this, 0xd0u), zero) != 0u) {
            const u32 child_addr = (follow_mode != 0u) ? 0x101050a0u : 0x101050b0u;
            botw::abi::call<void>(kAiChangeChildByName, this, ptrFromGuest<const char>(child_addr),
                                  0u);
            return;
        }
    }

    if (botw::abi::call<u32>(0x0266bc54u, this) != 0u &&
        botw::abi::call<u32>(0x0266bb40u, this) != 0u && mFlag48 == 0u && mFlag49 == 0u) {
        void* sub404 = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x404u));
        bool has_override = false;
        if (sub404 != nullptr) {
            auto* cur_name = static_cast<sead::SafeString*>(ptrAt(sub404, 0x50u));
            botw::GuestLocal<sead::SafeString> default_name(
                sead::SafeString::fromGuestAddr(0x10104fc0u));
            has_override = !cur_name->isEqual(*default_name);
        }
        if (has_override && !isCurrentChildEqOne(this, 0x10105008u)) {
            botw::abi::call<void>(kAiChangeChildByName, this, ptrFromGuest<const char>(0x10105008u),
                                  0u);
            return;
        }
    }

    void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u);
    if (isCurrentChildNamed(this, 0x10105050u)) {
        mFlag4B = 0u;
        if (follow_mode == 0u) {
            mFlag4C = 0u;
            botw::abi::call<void>(0x0266ad88u, this);
        } else if (dist < static_cast<f32>(*rawPtr(mPlayerNearDist_s))) {
            mFlag4C = 0u;
            botw::abi::call<void>(kAiChangeChildByName, this, ptrFromGuest<const char>(0x10104fd8u),
                                  0u);
        } else {
            auto* child = vcallGetCurrentChild();
            const bool child_failed = virtualCall<u32>(child, 0x0cu, 3u) != 0u;
            if (child_failed || dist > static_cast<f32>(*rawPtr(mPlayerSeparateDist_s))) {
                if (mFlag4C != 0u)
                    botw::abi::call<void>(0x030731ecu, 0x11u);
                mFlag4C = 0u;
                botw::abi::call<void>(kAiChangeChildByName, this,
                                      ptrFromGuest<const char>(0x10104fe0u), 0u);
            }
        }
    } else if (isCurrentChildNamed(this, 0x10105028u)) {
        if (follow_mode != 0u && dist < static_cast<f32>(*rawPtr(mPlayerSeparateDist_s))) {
            botw::GuestLocal<sead::SafeString> flag_50c0(
                sead::SafeString::fromGuestAddr(0x101050c0u));
            const bool cond_50c0 = botw::abi::call<u32>(0x02e1cc84u, flag_50c0.ptr(), 0u) != 0u;
            if ((cond_50c0 || dist > static_cast<f32>(*rawPtr(mPlayerLeaveDist_s))) &&
                nav != nullptr) {
                bool should_switch = false;
                if ((static_cast<u32>(fieldAt<be<u32>>(nav, 0x1d4u)) & 0x41000u) == 0u) {
                    void* lock = ptrAt(nav, 0x198u);
                    botw::abi::call<void>(0x030bb668u, lock);
                    const u8 state1 = fieldAt<u8>(nav, 0x248u);
                    botw::abi::call<void>(0x030bb69cu, lock);
                    if (state1 == 1u) {
                        should_switch = true;
                    } else {
                        botw::abi::call<void>(0x030bb668u, lock);
                        const u8 state2 = fieldAt<u8>(nav, 0x248u);
                        botw::abi::call<void>(0x030bb69cu, lock);
                        should_switch = (state2 == 2u);
                    }
                }
                if (should_switch) {
                    botw::abi::call<void>(0x0266bd8cu, this);
                } else {
                    botw::abi::call<void>(0x03467dd8u, nav);
                    botw::abi::call<void>(0x034676b4u, nav, target_pos.ptr());
                }
            }
        }
    } else if (isCurrentChildNamed(this, 0x10104fd8u)) {
        if (isChildFinished(this)) {
            changeChildWithVec3(this, 0x10104fe8u, 0x10105044u, target_pos.ptr(), true, 0x10105018u,
                                0u);
        } else if (dist > static_cast<f32>(*rawPtr(mPlayerLeaveDist_s))) {
            botw::abi::call<void>(0x0266bd8cu, this);
        }
    } else if (isCurrentChildNamed(this, 0x10104fe0u)) {
        if (isChildFinished(this))
            botw::abi::call<void>(0x0266ac84u, this);
    } else if (isCurrentChildNamed(this, 0x10104fe8u)) {
        if (dist > static_cast<f32>(*rawPtr(mPlayerLeaveDist_s)))
            botw::abi::call<void>(0x0266bd8cu, this);
    } else if (isCurrentChildNamed(this, 0x101050b0u) || isCurrentChildNamed(this, 0x101050a0u)) {
        if (isChildFinished(this)) {
            const u32 cur_mode = botw::abi::call<u32>(0x02e1cc84u, &mFollowModeFlagName_s, 0u);
            botw::abi::call<void>(0x02e1cb18u, (cur_mode ^ 1u) & 0xffu, &mFollowModeFlagName_s, 0u);
            if (cur_mode != 0u) {
                botw::abi::call<void>(0x0266ab80u, this);
            } else if (dist < static_cast<f32>(*rawPtr(mPlayerSeparateDist_s))) {
                mFlag4C = 1u;
                botw::abi::call<void>(0x0266bd8cu, this);
            } else {
                botw::abi::call<void>(0x0266ac84u, this);
            }
        }
    } else if (isCurrentChildNamed(this, 0x10104fc8u)) {
        // Handled after state dispatch.
    } else if (isCurrentChildNamed(this, 0x101050d8u)) {
        if (isChildFinished(this)) {
            botw::GuestLocal<sead::Vector3f> saved_pos;
            fieldAt<be<u32>>(saved_pos.ptr(), 0x0u) =
                static_cast<u32>(fieldAt<be<u32>>(this, 0x5cu));
            fieldAt<be<u32>>(saved_pos.ptr(), 0x4u) =
                static_cast<u32>(fieldAt<be<u32>>(this, 0x6cu));
            fieldAt<be<u32>>(saved_pos.ptr(), 0x8u) =
                static_cast<u32>(fieldAt<be<u32>>(this, 0x7cu));
            changeChildWithVec3(this, 0x101050fcu, 0x10105068u, saved_pos.ptr(), true, 0x101050ecu,
                                1u);
        }
    } else if (isCurrentChildNamed(this, 0x101050fcu)) {
        if (isChildFinished(this)) {
            if (mFlag4A != 0u) {
                mFlag4A = 0u;
                mFlag4B = 0u;
                botw::abi::call<void>(kAiChangeChildByName, this,
                                      ptrFromGuest<const char>(0x10104ff0u), 0u);
            } else {
                mFlag4A = 1u;
                botw::GuestLocal<be<u32>> msg_id(0x0800005fu);
                botw::abi::call<void>(0x03799f3cu, rawPtr(mActor), ptrAt(this, 0xe8u), msg_id.ptr(),
                                      0u, 1u);
                botw::abi::call<void>(kAiChangeChildByName, this,
                                      ptrFromGuest<const char>(0x10105078u), 0u);
            }
        }
    } else if (isCurrentChildNamed(this, 0x10105078u)) {
        const u32 field_c0 = static_cast<u32>(mFieldC0);
        if (field_c0 == 0x08000065u) {
            mFlag4A = 0u;
            mFlag4B = 1u;
            if (void* target = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
                botw::abi::call<void>(0x0344b964u, target, ptrAt(this, 0x50u));
                botw::abi::call<void>(0x0344e880u, target, 0u);
                botw::abi::call<void>(0x0344bafcu, target);
            }
            fieldAt<be<u32>>(rawPtr(mActor), 0x364u) =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(mActor), 0x364u)) & ~0x20u;
            botw::abi::call<void>(0x0359bd50u, rawPtr(mActor),
                                  ptrFromGuest<const char>(0x1010510cu), 0u, 1u);
            botw::abi::call<void>(kAiChangeChildByName, this, ptrFromGuest<const char>(0x10104ff8u),
                                  0u);
            return;
        }
        if (field_c0 == 0x08000064u) {
            botw::GuestLocal<sead::Vector3f> saved_pos;
            fieldAt<be<u32>>(saved_pos.ptr(), 0x0u) =
                static_cast<u32>(fieldAt<be<u32>>(this, 0x5cu));
            fieldAt<be<u32>>(saved_pos.ptr(), 0x4u) =
                static_cast<u32>(fieldAt<be<u32>>(this, 0x6cu));
            fieldAt<be<u32>>(saved_pos.ptr(), 0x8u) =
                static_cast<u32>(fieldAt<be<u32>>(this, 0x7cu));
            changeChildWithVec3(this, 0x101050fcu, 0x10105068u, saved_pos.ptr(), true, 0x101050ecu,
                                0u);
        }
    } else if (isCurrentChildNamed(this, 0x10104ff0u) || isCurrentChildNamed(this, 0x10104ff8u)) {
        if (isChildFinished(this)) {
            botw::abi::call<void>(0x0339bf38u, rawPtr(mActor));
            if (mFlag4B == 0u) {
                void* actor = rawPtr(mActor);
                const u32 ax = static_cast<u32>(fieldAt<be<u32>>(actor, 0x204u));
                const u32 ay = static_cast<u32>(fieldAt<be<u32>>(actor, 0x214u));
                const u32 az = static_cast<u32>(fieldAt<be<u32>>(actor, 0x224u));
                fieldAt<be<u32>>(this, 0x8cu) = ax;
                fieldAt<be<u32>>(this, 0x9cu) = ay;
                fieldAt<be<u32>>(this, 0xacu) = az;
                virtualCall<void>(actor, 0xe8u, 84u, ptrAt(this, 0x80u), 0u, 1u);
                botw::GuestLocal<be<u32>> msg_id(0x08000061u);
                botw::abi::call<void>(0x03799f3cu, rawPtr(mActor), ptrAt(this, 0xe8u), msg_id.ptr(),
                                      0u, 1u);
            }
            botw::abi::call<void>(0x0266bd8cu, this);
        }
    }

    if ((isCurrentChildNamed(this, 0x10105000u) || isCurrentChildNamed(this, 0x10105008u)) &&
        botw::abi::call<u32>(0x0266aa78u, this) == 0u &&
        botw::abi::call<u32>(0x0266bc54u, this) == 0u) {
        botw::abi::call<void>(0x0266ad88u, this);
    }

    if (botw::abi::call<u32>(0x0266b470u, this) == 0u) {
        const bool in_move_state =
            isCurrentChildNamed(this, 0x10105028u) || isCurrentChildNamed(this, 0x10105120u) ||
            isCurrentChildNamed(this, 0x10104fe8u) || isCurrentChildNamed(this, 0x10105000u) ||
            isCurrentChildNamed(this, 0x10105008u);
        if (in_move_state) {
            if (void* target = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
                if (botw::abi::call<u32>(0x0266be9cu, this) == 0u) {
                    auto* param = botw::abi::call<be<u32>*>(
                        0x03456f8cu, rawPtr(fieldAt<gptr<void>>(target, 0x24u)));
                    *param = target_param_bits;
                } else {
                    botw::abi::call<void>(0x03077db4u, 0u);
                    auto* param = botw::abi::call<be<u32>*>(
                        0x03456f8cu, rawPtr(fieldAt<gptr<void>>(target, 0x24u)));
                    *param = zero_bits;
                    botw::GuestLocal<sead::Vector3f> pos_out;
                    if (botw::abi::call<u32>(0x0266b744u, this, pos_out.ptr()) != 0u) {
                        botw::GuestLocal<sead::Vector3f> actor_pos;
                        readActorPosRaw(actor_pos.ptr(), rawPtr(mActor));
                        if (botw::abi::call<u32>(0x03191d34u, actor_pos.ptr(),
                                                 static_cast<f32>(fieldAt<be<f32>>(this, 0xbcu))) ==
                                0u &&
                            botw::abi::call<u32>(0x03191d34u, pos_out.ptr(),
                                                 static_cast<f32>(fieldAt<be<f32>>(this, 0xbcu))) ==
                                0u) {
                            botw::abi::call<void>(0x0344b8e4u, target, pos_out.ptr());
                        }
                    }
                }
            }
        }
    }

    if (!isCurrentChildEqOne(this, 0x10104fc8u)) {
        ksys::act::ai::ActionBase* action = vcallGetCurrentChild();
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10105044u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
        setter->delta = 0;
        setter->index = -1;
        setter->fn_or_vptr_off = 0x0266f200u;
        do {
            if (action->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
                const s32 count = action->vcallGetNumChildren();
                for (s32 i = 0; i < count; ++i) {
                    ksys::act::ai::ActionBase* child = action->vcallGetChild(i);
                    botw::GuestLocal<ksys::act::ai::GhsPmf> setter_copy(*setter);
                    botw::abi::call<bool>(0x0266f3b8u, child, target_pos.ptr(), key.ptr(),
                                          setter_copy.ptr());
                }
                break;
            }
            botw::abi::call<bool>(0x0266f200u, &action->mParams, target_pos.ptr(), key.ptr());
            if (action->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild))
                break;
            action = action->vcallGetCurrentChild();
        } while (action != nullptr);
    }
}

void GoronHeroDescendentRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (botw::abi::call<u32>(0x030ea2f4u, this) != 0u)
        mFlag198 = 0u;

    auto* av = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    if (av->mState54 != 1u) {
        botw::GuestLocal<sead::Vector3f> v1;
        botw::GuestLocal<sead::Vector3f> v2;
        if (botw::abi::call<u32>(0x0266a698u, this, v2.ptr(), v1.ptr()) != 0u) {
            auto* av2 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
            botw::GuestLocal<GoronMtx48> mtx;
            botw::abi::call<void>(0x0243f28cu, mtx.ptr(), av2->mSub274, v1.ptr(), v2.ptr());
            auto* av3 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
            virtualCall<void>(av3, 0xe8u, 84, mtx.ptr(), 1u, 1u);
            botw::abi::call<void>(0x037b4ddcu, av3);
        }
    }

    auto* av4 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    if (void* sub3d0 = rawPtr(av4->mSub3D0)) {
        botw::GuestLocal<sead::SafeString> talk_key(rodataStr<0x10104e18u>("Talk"));
        if (void* slot = botw::abi::call<void*>(0x03171cd8u, sub3d0, talk_key.ptr()))
            botw::abi::call<void>(0x03170798u, slot, mSub19C);

        auto* av5 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
        botw::GuestLocal<sead::SafeString> lock_key(rodataStr<0x10104e20u>("LockOn"));
        if (void* slot = botw::abi::call<void*>(0x03171cd8u, rawPtr(av5->mSub3D0), lock_key.ptr()))
            botw::abi::call<void>(0x03170798u, slot, mSub19C);
    }

    botw::abi::call<void*>(0x02b62a40u);

    botw::GuestLocal<GoronActorRef> ref;
    ref->mFlag0 = 0u;
    ref->mFlag8 = 0u;
    ref->mVal4 = 0u;

    if (void* nav = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44)) {
        auto* pl_link = botw::abi::call<GoronActorLink*>(0x02b62ba8u);
        void* acquired = nullptr;
        if (static_cast<s32>(pl_link->mIndex) == -1) {
            botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), static_cast<void*>(nullptr));
        } else {
            void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(pl_link->mMgr));
            void* raw_target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(pl_link->mMgr),
                                                      static_cast<s32>(pl_link->mIndex),
                                                      static_cast<u32>(pl_link->mFlag));
            if (raw_target != nullptr) {
                void* casted = dynamicCast<BaseActorTypeNode>(raw_target, 0xe8u);
                acquired = botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), casted);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
            if (acquired != nullptr) {
                if (void* target = botw::abi::call<void*>(0x030e16f8u, ref.ptr()))
                    botw::abi::call<void>(0x03471444u, nav, target);
            }
        }
    }

    auto* av6 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    mFlag4B = 0u;
    if ((static_cast<u32>(av6->mFlags364) & 0x20u) == 0u)
        mFlag4A = 0u;

    mFlag144 = 0u;
    mFieldC0 = 0x08000000u;
    botw::abi::call<void>(0x0378da14u, mSub128);
    virtualCall<void>(mSub128, 0x20u, 2);

    mFlag168 = 0u;
    botw::abi::call<void>(0x0378da14u, mSub14C);
    virtualCall<void>(mSub14C, 0x20u, 2);

    mFloatD4 = -1.0f;
    mFloatD8 = 0.0f;
    mFloatD0 = -1.0f;
    botw::abi::call<void>(0x0339bf38u, rawPtr(mActor));

    botw::GuestLocal<sead::SafeString> normal_key(rodataStr<0x10104e28u>("Normal"));
    auto* av7 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    botw::abi::call<void>(0x0370ee34u, rawPtr(av7->mAsList394), 55u, normal_key.ptr(), 0u);
    auto* av8 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    botw::abi::call<void>(0x0370ee34u, rawPtr(av8->mAsList394), 56u, normal_key.ptr(), 0u);

    botw::abi::call<void>(0x0266a970u, this);
    mFlag49 = 0u;
    mFlag48 = 0u;

    auto* av9 = reinterpret_cast<GoronActorView*>(rawPtr(mActor));
    botw::abi::call<void>(0x0370e02cu, rawPtr(av9->mAsList394));

    if (botw::abi::call<u32>(0x037b84ecu, this) == 0u) {
        if (botw::abi::call<u32>(0x0266aa78u, this) != 0u) {
            aiChangeChildRaw(this, rodataStr<0x10104e30u>("屈む"), nullptr);
        } else if (mFlag4A != 0u) {
            aiChangeChildRaw(this, rodataStr<0x10104e38u>("砲台内"), nullptr);
        } else {
            botw::abi::call<void>(0x0266ad88u, this);
        }
    }

    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

bool GoronHeroDescendentRoot::handleMessage_(const ksys::Message& message) {
    namespace action_detail = uking::action::detail;

    botw::GuestLocal<GoronMtx48> msg_mtx;
    const u32 msg_res = botw::abi::call<u32>(0x02b385a4u, action_detail::fieldPtr(this, 0x170),
                                             msg_mtx.ptr(), &message);

    const bool should_update = !aiIsCurrentChildRaw(this, rodataStr<0x1010520cu>("")) &&
                               !aiIsCurrentChildRaw(this, rodataStr<0x10105220u>("")) &&
                               action_detail::readField<u8>(this, 0x18c) != 0u;
    if (should_update) {
        mFieldC0 = msg_res;
        botw::abi::call<void>(0x03c6fe5cu, msg_mtx.ptr(), action_detail::fieldPtr(this, 0x50));
        const void* payload = virtualCall<const void*>(&message, 0u, 1u);
        for (u32 i = 0u; i < 4u; ++i) {
            action_detail::writeField<u32>(
                this, static_cast<s32>(0xe8u + i * 4u),
                action_detail::readField<u32>(payload, static_cast<s32>(i * 4u)));
        }

        if (aiIsCurrentChildRaw(this, rodataStr<0x10105200u>("")) &&
            static_cast<u32>(mFieldC0) == 0x08000064u) {
            void* actor = action_detail::ptrOf(mActor);
            const f32 target_x = action_detail::readField<f32>(this, 0x5c);
            const f32 target_z = action_detail::readField<f32>(this, 0x7c);
            const f32 actor_x = action_detail::readField<f32>(actor, 0x204);
            const f32 actor_y = action_detail::readField<f32>(actor, 0x214);
            const f32 actor_z = action_detail::readField<f32>(actor, 0x224);

            const f32 dx = target_x - actor_x;
            const f32 dz = target_z - actor_z;
            const f32 sq_dist = std::fma(dx, dx, dz * dz);
            const f32 zero = action_detail::readGlobal<f32>(0x101048e0u);
            f32 norm_x = dx;
            f32 norm_z = dz;
            if (sq_dist > zero) {
                const f32 inv_len = invSqrt(sq_dist);
                norm_x = dx * inv_len;
                norm_z = dz * inv_len;
            }
            const f32 angle = botw::abi::call<f32>(0x04210e90u, norm_x, norm_z);

            actor = action_detail::ptrOf(mActor);
            botw::GuestLocal<GoronMtx48> actor_mtx;
            for (u32 i = 0u; i < 12u; ++i) {
                action_detail::writeField<u32>(
                    actor_mtx.ptr(), static_cast<s32>(i * 4u),
                    action_detail::readField<u32>(actor, static_cast<s32>(0x1f8u + i * 4u)));
            }

            botw::GuestLocal<GoronMtx48> trans_mtx;
            botw::abi::call<void>(0x03c7006cu, trans_mtx.ptr(), actor_x, actor_y, actor_z);

            botw::GuestLocal<sead::Vector3f> rot_vec;
            rot_vec->x = zero;
            rot_vec->y = angle;
            rot_vec->z = zero;
            botw::GuestLocal<GoronMtx48> rot_mtx;
            botw::abi::call<void>(0x020225b4u, rot_mtx.ptr(), rot_vec.ptr());
            botw::abi::call<void>(0x03c6fe90u, trans_mtx.ptr(), rot_mtx.ptr(), actor_mtx.ptr());

            actor = action_detail::ptrOf(mActor);
            virtualCall<void>(actor, 0xe8u, 84, actor_mtx.ptr(), 1u, 1u);
            botw::abi::call<void>(0x037b4ddcu, actor);
            botw::abi::call<void>(0x03c6fe5cu, actor_mtx.ptr(),
                                  action_detail::fieldPtr(this, 0x80));

            actor = action_detail::ptrOf(mActor);
            botw::GuestLocal<be<u32>> msg_type(0x08000060u);
            virtualCallThis<void>(actor, 0x3dcu, 2u, action_detail::fieldPtr(actor, 0x3d4),
                                  action_detail::fieldPtr(this, 0xe8), msg_type.ptr(),
                                  static_cast<void*>(nullptr), 1u);
        }
    }

    action_detail::writeField<u8>(this, 0x18c, 0u);
    botw::abi::call<void>(0x0378da14u, action_detail::fieldPtr(this, 0x170));
    virtualCall<void>(action_detail::fieldPtr(this, 0x170), 0x20u, 2u);

    const u32 type1 = static_cast<u32>(*virtualCall<const be<u32>*>(&message, 0u, 3u));
    if (type1 == 0x08000045u) {
        mFlag144 = 1u;
        const void* data = virtualCall<const void*>(&message, 0u, 1u);
        for (u32 i = 0u; i < 4u; ++i) {
            action_detail::writeField<u32>(
                this, static_cast<s32>(0x134u + i * 4u),
                action_detail::readField<u32>(data, static_cast<s32>(i * 4u)));
        }
        return true;
    }

    const u32 type2 = static_cast<u32>(*virtualCall<const be<u32>*>(&message, 0u, 3u));
    if (type2 == 0x08000046u) {
        mFlag168 = 1u;
        const void* data = virtualCall<const void*>(&message, 0u, 1u);
        for (u32 i = 0u; i < 4u; ++i) {
            action_detail::writeField<u32>(
                this, static_cast<s32>(0x158u + i * 4u),
                action_detail::readField<u32>(data, static_cast<s32>(i * 4u)));
        }
        return true;
    }

    return false;
}

bool GoronHeroDescendentRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c300u, 0x1048c2fcu, 0x10104a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10104928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10104918u>>(type);
}

void GoronHeroDescendentRoot::leave_() {
    struct TargetView {
        BOTW_PAD(0x00, 0x24);
        gptr<void> mField24{};
    };
    BOTW_CHECK_OFFSET(TargetView, mField24, 0x24);
    auto* target = botw::abi::call<TargetView*>(0x037966a8u, rawPtr(mActor));
    if (!target)
        return;
    auto* param = botw::abi::call<be<f32>*>(0x03456f8cu, rawPtr(target->mField24));
    *param = 50.0f;
}

void GoronHeroDescendentRoot::loadParams_() {
    getStaticParam(&mGuardEndDelayTime_s, "GuardEndDelayTime");
    getStaticParam(&mWhistleReactTimeGo_s, "WhistleReactTimeGo");
    getStaticParam(&mWhistleReactTimeStop_s, "WhistleReactTimeStop");
    getStaticParam(&mAppearWaitTime_s, "AppearWaitTime");
    getStaticParam(&mPlayerNearDist_s, "PlayerNearDist");
    getStaticParam(&mPlayerLeaveDist_s, "PlayerLeaveDist");
    getStaticParam(&mPlayerSeparateDist_s, "PlayerSeparateDist");
    getStaticParam(&mFollowModeFlagName_s, "FollowModeFlagName");
    getStaticParam(&mPlayerFollowOffset_s, "PlayerFollowOffset");
}

BOTW_EXPORT(0x0266a044, &GoronHeroDescendentRoot::construct);
BOTW_EXPORT(0x0266c298, &GoronHeroDescendentRoot::calc_);
BOTW_EXPORT(0x0266f7a4, &GoronHeroDescendentRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0266ae14, &GoronHeroDescendentRoot::enter_);
BOTW_EXPORT(0x0266dbf4, &GoronHeroDescendentRoot::handleMessage_);
BOTW_EXPORT(0x0266da60, &GoronHeroDescendentRoot::leave_);
BOTW_EXPORT(0x0266daa0, &GoronHeroDescendentRoot::loadParams_);

} // namespace uking::ai
