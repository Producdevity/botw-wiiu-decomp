// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCHorseRide.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

struct HorseLinkHolder {
    u8 flag0;
    u8 pad1[3];
    be<u32> ptr4;
    u8 flag8;
    u8 pad9[3];
};
BOTW_CHECK_SIZE(HorseLinkHolder, 0x0c);

struct HorseLinkOwner {
    BOTW_PAD(0x0, 0x8);
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad11[3];
};
BOTW_CHECK_OFFSET(HorseLinkOwner, mgr, 0x8);
BOTW_CHECK_OFFSET(HorseLinkOwner, handleId, 0xc);
BOTW_CHECK_OFFSET(HorseLinkOwner, handleFlag, 0x10);

struct ActorFlagSub4fc {
    be<u32> flags;
};

struct ActorSub390 {
    BOTW_PAD(0x0, 0xd0);
    be<u16> flagsD0;
};
BOTW_CHECK_OFFSET(ActorSub390, flagsD0, 0xd0);

struct RideActorView {
    BOTW_PAD(0x0, 0xfc);
    be<u32> fieldFc;
    BOTW_PAD(0x100, 0x290);
    gptr<ActorSub390> sub390;
    BOTW_PAD(0x394, 0x168);
    gptr<ActorFlagSub4fc> sub4fc;
};
BOTW_CHECK_OFFSET(RideActorView, fieldFc, 0xfc);
BOTW_CHECK_OFFSET(RideActorView, sub390, 0x390);
BOTW_CHECK_OFFSET(RideActorView, sub4fc, 0x4fc);

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1012ef6cu>;

struct InlineParamPackStorage {
    u8 mEntries[0x680]{};
    be<s32> mCount{};
};
BOTW_CHECK_SIZE(InlineParamPackStorage, 0x684);

void clearHorseRideLink(NPCHorseRide* self) {
    auto* self_ref = rawPtr(fieldAt<gptr<gptr<be<u32>>>>(self, 0x104u));
    if (self_ref == nullptr)
        return;
    auto* target_id = rawPtr(*self_ref);
    if (target_id == nullptr)
        return;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0xf8u)) != static_cast<u32>(target_id[0]) ||
        static_cast<u32>(fieldAt<be<u32>>(self, 0xfcu)) != static_cast<u32>(target_id[1])) {
        return;
    }

    botw::GuestLocal<be<u32>> msg_id(0x08000076u);
    botw::abi::call<void>(0x03799f3cu, rawPtr(self->mActor), reinterpret_cast<u8*>(self) + 0xf8u,
                          msg_id.ptr(), nullptr, 1u);
    if (void* npc = rawPtr(fieldAt<gptr<void>>(self, 0xb4u))) {
        fieldAt<be<u32>>(npc, 0xb34u) =
            static_cast<u32>(fieldAt<be<u32>>(npc, 0xb34u)) & ~0x00040000u;
    }
}

void* acquireHorseActorLink(void* actor, HorseLinkHolder* out_link) {
    out_link->flag0 = 0;
    out_link->ptr4 = 0;
    out_link->flag8 = 0;

    auto* owner = virtualCall<HorseLinkOwner*>(actor, 0xe8u, 129);
    if (static_cast<s32>(owner->handleId) == -1) {
        botw::abi::call<void>(0x031f9dc0u, out_link, nullptr);
        return nullptr;
    }

    void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(owner->mgr));
    void* target =
        botw::abi::call<void*>(0x0378d8dcu, rawPtr(owner->mgr), static_cast<s32>(owner->handleId),
                               static_cast<u32>(owner->handleFlag));
    void* linked = nullptr;
    if (target != nullptr) {
        target = dynamicCast<ActorTypeNode>(target, 0xe8u);
        linked = botw::abi::call<void*>(0x031f9dc0u, out_link, target);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);
    return linked;
}

void changeChildWithFloat(NPCHorseRide* self, const char* child_name, f32 value,
                          u32 key_addr = 0x1012f04cu) {
    botw::GuestLocal<InlineParamPackStorage> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 0x20u, 0x34u, 0x027a42ccu);
    pack->mCount = 0;

    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr())->addFloat(value, *key, -1);
    aiChangeChildRaw(self, child_name,
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 0x20u, 0x34u, 0x027a4368u, 0u, 0u);
}

void copyNpcActorPosBits(const void* actor, sead::Vector3f* out_pos) {
    fieldAt<be<u32>>(out_pos, 0x0u) = fieldAt<be<u32>>(actor, 0x204u);
    fieldAt<be<u32>>(out_pos, 0x4u) = fieldAt<be<u32>>(actor, 0x214u);
    fieldAt<be<u32>>(out_pos, 0x8u) = fieldAt<be<u32>>(actor, 0x224u);
}

f32 planarDist(f32 dx, f32 dz, f32 zero, f32 half, f32 three) {
    const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
    if (dist_sq > zero) {
        if (std::isinf(dist_sq))
            return std::bit_cast<f32>(0x7fc00000u);
        const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(dist_sq)));
        const f32 inv = -std::fmaf(est * est, dist_sq, -three) * (est * half);
        return inv * dist_sq;
    }
    return zero * dist_sq;
}

s32 pickHorseGearLevel(const void* actor, const be<s32>* gear_param) {
    const void* ai_sub = rawPtr(fieldAt<gptr<void>>(actor, 0x39cu));
    const void* holder = rawPtr(fieldAt<gptr<void>>(ai_sub, 0x78u));
    const u32 count = static_cast<u32>(fieldAt<be<u32>>(holder, 0x240u));
    const auto* entries = rawPtr(fieldAt<gptr<gptr<be<s32>>>>(holder, 0x244u));
    if (count > 41u)
        entries += 41u;
    const s32 gear = static_cast<s32>(fieldAt<be<s32>>(rawPtr(*entries), 0x8cu));
    if (gear >= 1)
        return gear;
    const u32 rnd = globalRandom()->getU32();
    return static_cast<s32>(*gear_param) + static_cast<s32>(rnd >> 31);
}

} // namespace

NPCHorseRide* NPCHorseRide::construct(NPCHorseRide* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<NPCHorseRide*>(kOperatorNew, 0x1f0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x032dd72cu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1012f13cu);

    fieldAt<be<u32>>(self, 0x94u) = 0u;
    fieldAt<be<u32>>(self, 0x98u) = 0u;
    fieldAt<be<u32>>(self, 0x9cu) = 0u;
    for (u32 off = 0xa0u; off <= 0xa6u; ++off)
        fieldAt<u8>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0xa8u) = 0u;
    fieldAt<be<u32>>(self, 0xacu) = 0u;

    const u32 val_efdc = static_cast<u32>(botw::global_at<be<u32>, 0x1012efdcu>());
    fieldAt<be<u32>>(self, 0xb0u) = val_efdc;
    fieldAt<be<u32>>(self, 0xb4u) = 0u;

    const auto vec_9dd0 = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<sead::Vector3f>(self, 0xb8u) = vec_9dd0;
    fieldAt<sead::Vector3f>(self, 0xc4u) = vec_9dd0;
    for (u32 off = 0xd0u; off <= 0xe4u; off += 4u)
        fieldAt<be<u32>>(self, off) = val_efdc;

    fieldAt<u8>(self, 0xe8u) = 0u;
    fieldAt<u8>(self, 0xe9u) = 0u;
    fieldAt<be<u32>>(self, 0xf8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xfcu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x100u) = 0u;
    fieldAt<be<u32>>(self, 0x104u) = 0u;

    botw::abi::call<void>(0x030bb49cu, reinterpret_cast<u8*>(self) + 0x108u);
    botw::abi::call<void>(0x030bb49cu, reinterpret_cast<u8*>(self) + 0x150u);
    botw::abi::call<void>(0x030bb49cu, reinterpret_cast<u8*>(self) + 0x198u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x1d4u);
    fieldAt<be<u32>>(self, 0x1e0u) = val_efdc;
    fieldAt<be<u32>>(self, 0x1e4u) = 0u;
    fieldAt<be<u32>>(self, 0x1e8u) = 0x1012ef9cu;
    fieldAt<be<u32>>(self, 0x1ecu) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void NPCHorseRide::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x032dd830u, this, params);

    const u32 val_f030 = static_cast<u32>(botw::global_at<be<u32>, 0x1012f030u>());
    const u32 val_efdc = static_cast<u32>(botw::global_at<be<u32>, 0x1012efdcu>());
    const f32 val_efdc_f = static_cast<f32>(botw::global_at<be<f32>, 0x1012efdcu>());
    const u32 val_f034 = static_cast<u32>(botw::global_at<be<u32>, 0x1012f034u>());
    fieldAt<be<u32>>(this, 0xd0u) = val_f030;
    fieldAt<be<u32>>(this, 0xd4u) = val_f030;
    fieldAt<be<u32>>(this, 0xd8u) = val_efdc;
    fieldAt<be<u32>>(this, 0xdcu) = val_f034;
    fieldAt<be<u32>>(this, 0xe0u) = val_f034;
    fieldAt<be<u32>>(this, 0xe4u) = val_f030;

    fieldAt<u8>(this, 0xa2u) = 1u;
    fieldAt<u8>(this, 0xa0u) = 0u;
    fieldAt<u8>(this, 0xa1u) = 0u;
    fieldAt<u8>(this, 0xa4u) = 0u;
    fieldAt<u8>(this, 0xa5u) = 0u;
    fieldAt<u8>(this, 0xe9u) = 0u;
    fieldAt<u8>(this, 0xa6u) = 0u;

    botw::abi::call<void>(0x027a10b4u, this);

    void* actor = rawPtr(mActor);
    if (void* sub404 = rawPtr(fieldAt<gptr<void>>(actor, 0x404u))) {
        botw::abi::call<void>(0x0370ee34u, rawPtr(fieldAt<gptr<void>>(actor, 0x394u)), 0x37u,
                              reinterpret_cast<u8*>(sub404) + 0x160u, 0u);
    }

    if (void* mgr = botw::abi::call<void*>(0x0294c9c8u, rawPtr(mActor))) {
        botw::GuestLocal<HorseLinkHolder> link{};
        acquireHorseActorLink(rawPtr(mActor), link.ptr());
        botw::abi::call<void>(0x027a13bcu, this, rawPtr(fieldAt<gptr<void>>(mgr, 0x1cu)));
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
    }

    if (fieldAt<u8>(this, 0xe8u) != 0u) {
        if (botw::abi::call<u32>(0x02b40030u, 1u) != 0u) {
            void* cur_actor = rawPtr(mActor);
            botw::GuestLocal<sead::Vector3f> pos;
            fieldAt<be<u32>>(pos.ptr(), 0x0u) = fieldAt<be<u32>>(cur_actor, 0x204u);
            fieldAt<be<u32>>(pos.ptr(), 0x4u) = fieldAt<be<u32>>(cur_actor, 0x214u);
            fieldAt<be<u32>>(pos.ptr(), 0x8u) = fieldAt<be<u32>>(cur_actor, 0x224u);

            const f32 dx = pos->x - static_cast<f32>(fieldAt<be<f32>>(this, 0xecu));
            const f32 dz = pos->z - static_cast<f32>(fieldAt<be<f32>>(this, 0xf4u));
            const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
            f32 dist{};
            if (dist_sq > val_efdc_f) {
                const f32 half = static_cast<f32>(botw::global_at<be<f32>, 0x1012f038u>());
                const f32 three = static_cast<f32>(botw::global_at<be<f32>, 0x1012f03cu>());
                const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(dist_sq)));
                const f32 inv = -std::fmaf(est * est, dist_sq, -three) * (est * half);
                dist = inv * dist_sq;
            } else {
                dist = val_efdc_f * dist_sq;
            }
            if (dist > static_cast<f32>(botw::global_at<be<f32>, 0x1012f040u>())) {
                botw::abi::call<void>(0x027a1704u, this);
                return;
            }

            botw::GuestLocal<HorseLinkHolder> link{};
            void* linked = acquireHorseActorLink(rawPtr(mActor), link.ptr());
            if (linked != nullptr) {
                botw::GuestLocal<be<u32>> msg_id(0x03800007u);
                void* dst = botw::abi::call<void*>(0x030e0414u, link.ptr());
                botw::abi::call<void>(0x03799f3cu, rawPtr(mActor), dst, msg_id.ptr(), nullptr, 1u);
            }
            changeChildWithFloat(this, rodataStr<0x1012f058u>(""), val_efdc_f);
            botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
            return;
        }
        fieldAt<u8>(this, 0xe8u) = 0u;
        clearHorseRideLink(this);
        return;
    }

    auto* cur_actor = reinterpret_cast<const RideActorView*>(rawPtr(mActor));
    if ((static_cast<u16>(rawPtr(cur_actor->sub390)->flagsD0) & 0x80u) != 0u) {
        void* global_mgr = rawPtr(botw::global_at<gptr<void>, 0x1046d6d8u>());
        void* sub14 =
            global_mgr != nullptr ? rawPtr(fieldAt<gptr<void>>(global_mgr, 0x14u)) : nullptr;
        const u32 raw_val = static_cast<u32>(fieldAt<be<u32>>(sub14, 0x3bcu));
        const u64 bits = (static_cast<u64>(0x43300000u) << 32) | (raw_val ^ 0x80000000u);
        const f32 val = static_cast<f32>(std::bit_cast<f64>(bits) -
                                         static_cast<f64>(botw::global_at<be<f64>, 0x1012f000u>()));
        fieldAt<be<f32>>(this, 0xd0u) = val;
        fieldAt<be<f32>>(this, 0xd4u) = val;
        fieldAt<be<u32>>(this, 0xd8u) = val_f030;
        changeChildWithFloat(this, rodataStr<0x1012f044u>(""), val_efdc_f);
        return;
    }

    vcallSelf<void, 0x124u>(this);
}

void NPCHorseRide::calc_() {
    botw::abi::call<void>(0x032dda50u, this);
    if (virtualCall<void*>(rawPtr(mActor), 0xe8u, 129u) == nullptr) {
        setFailed();
        return;
    }

    botw::GuestLocal<HorseLinkHolder> horse_link{};
    acquireHorseActorLink(rawPtr(mActor), horse_link.ptr());
    void* horse = botw::abi::call<void*>(0x030e13c4u, horse_link.ptr());
    if (horse == nullptr) {
        setFailed();
        botw::abi::call<void>(0x031f9d70u, horse_link.ptr(), 2u);
        return;
    }

    if (fieldAt<u8>(this, 0xa4u) == 0u) {
        const void* owner = virtualCall<const void*>(rawPtr(mActor), 0xe8u, 129u);
        const u32 link_key = static_cast<u32>(fieldAt<be<u32>>(owner, 0x0u));
        const void* link_slot = static_cast<const u8*>(owner) + 0x8u;
        if (botw::abi::call<u32>(0x0378dbbcu, link_slot, link_key) == 0u) {
            void* target = botw::abi::call<void*>(0x0378de50u, link_slot, 0u, link_key);
            target = dynamicCast<ActorTypeNode>(target, 0xe8u);
            if (target != nullptr)
                botw::abi::call<void>(0x02b42ae4u, rawPtr(mActor), target);
        }
    } else {
        botw::abi::call<void>(0x037b8798u, this, rodataStr<0x1012f08cu>(""), 1u, 1u, 0u);
    }

    if (fieldAt<u8>(this, 0xa0u) == 0u && virtualCall<void*>(horse, 0xfcu, 38u) != nullptr) {
        void* sub = virtualCall<void*>(horse, 0xfcu, 38u);
        botw::abi::call<void>(0x0378dce8u, static_cast<u8*>(sub) + 0x548u, rawPtr(mActor), 0u);
        fieldAt<u8>(this, 0xa0u) = 1u;
    }
    if (fieldAt<u8>(this, 0xa1u) == 0u && virtualCall<void*>(horse, 0xfcu, 40u) != nullptr) {
        void* sub = virtualCall<void*>(horse, 0xfcu, 40u);
        botw::abi::call<void>(0x0378dce8u, static_cast<u8*>(sub) + 0x548u, rawPtr(mActor), 0u);
        fieldAt<u8>(this, 0xa1u) = 1u;
    }

    botw::abi::call<void>(0x027a1f90u, this);
    botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0xdcu);
    if (fieldAt<u8>(this, 0xe9u) != 0u) {
        botw::abi::call<void>(0x027a1704u, this);
        fieldAt<u8>(this, 0xe9u) = 0u;
        botw::abi::call<void>(0x031f9d70u, horse_link.ptr(), 2u);
        return;
    }

    const f32 k_zero = static_cast<f32>(botw::global_at<be<f32>, 0x1012efdcu>());
    const f32 k_half = static_cast<f32>(botw::global_at<be<f32>, 0x1012f038u>());
    const f32 k_three = static_cast<f32>(botw::global_at<be<f32>, 0x1012f03cu>());
    const f32 k_timer_limit = static_cast<f32>(botw::global_at<be<f32>, 0x1012f06cu>());

    if (aiIsCurrentChildRaw(this, rodataStr<0x1012f07cu>(""))) {
        const f32 timer_dc = static_cast<f32>(fieldAt<be<f32>>(this, 0xdcu));
        if (botw::abi::call<u32>(0x02b40030u, 0u) != 0u && !(timer_dc > k_timer_limit)) {
            const s32 state = botw::abi::call<s32>(0x030e7b28u, horse_link.ptr());
            if (state != 3) {
                fieldAt<be<s32>>(this, 0xa8u) = 3;
                botw::abi::call<void>(0x027a2110u, this);
                fieldAt<u8>(this, 0xa3u) = 1u;
            }
        } else {
            sead::Vector3f pos;
            copyNpcActorPosBits(rawPtr(mActor), &pos);
            const auto* target_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
            const f32 dist =
                planarDist(static_cast<f32>(target_pos->x) - pos.x,
                           static_cast<f32>(target_pos->z) - pos.z, k_zero, k_half, k_three);
            const f32 near_dist = static_cast<f32>(*rawPtr(mPlayerNearDistance_s));
            if (dist < near_dist && botw::abi::call<s32>(0x030e7b28u, horse_link.ptr()) >= 2) {
                fieldAt<be<s32>>(this, 0xa8u) = 1;
                botw::abi::call<void>(0x027a2110u, this);
                fieldAt<u8>(this, 0xa3u) = 1u;
            } else {
                fieldAt<u8>(this, 0xa3u) = 0u;
            }
        }

        void* mgr = botw::abi::call<void*>(0x0294c9c8u, rawPtr(mActor));
        if (mgr != nullptr) {
            if (fieldAt<u8>(this, 0xa2u) != 0u) {
                fieldAt<u8>(this, 0xa2u) = 0u;
                void* sub20 = botw::abi::call<void*>(0x033a6198u, static_cast<u8*>(mgr) + 0x20u);
                botw::abi::call<void>(0x027a1540u, this, sub20, 0u, 0u);
                botw::abi::call<void>(0x027a13bcu, this, rawPtr(fieldAt<gptr<void>>(mgr, 0x1cu)));
                if (fieldAt<u8>(this, 0xa3u) == 0u) {
                    fieldAt<be<s32>>(this, 0xa8u) =
                        pickHorseGearLevel(rawPtr(mActor), rawPtr(mGearLevel_s));
                    vcallSelf<void, 0x124u>(this);
                    botw::abi::call<void>(0x027a2110u, this);
                }
            } else {
                const auto* mgr_pos = botw::abi::call<const sead::Vector3f*>(
                    0x033a6198u, static_cast<u8*>(mgr) + 0x20u);
                sead::Vector3f pos;
                copyNpcActorPosBits(rawPtr(mActor), &pos);
                const f32 dist =
                    planarDist(static_cast<f32>(mgr_pos->x) - pos.x,
                               static_cast<f32>(mgr_pos->z) - pos.z, k_zero, k_half, k_three);
                if (dist < static_cast<f32>(botw::global_at<be<f32>, 0x1012f070u>())) {
                    botw::GuestLocal<be<u32>> out_flags(0u);
                    fieldAt<be<s32>>(this, 0xacu) =
                        static_cast<s32>(fieldAt<be<s32>>(this, 0xacu)) + 1;
                    virtualCall<void>(mgr, 0x44u, 3u,
                                      static_cast<f32>(botw::global_at<be<f32>, 0x1012f074u>()), 0u,
                                      out_flags.ptr());
                    const u32 flags = static_cast<u32>(*out_flags.ptr());
                    if (((flags >> 4) & 1u) != 0u || ((flags >> 5) & 1u) != 0u)
                        botw::abi::call<void>(0x027a2288u, this);
                    void* sub20 =
                        botw::abi::call<void*>(0x033a6198u, static_cast<u8*>(mgr) + 0x20u);
                    botw::abi::call<void>(0x027a1540u, this, sub20, 0u, 0u);
                    botw::abi::call<void>(0x027a13bcu, this,
                                          rawPtr(fieldAt<gptr<void>>(mgr, 0x1cu)));
                    if (static_cast<s32>(fieldAt<be<s32>>(this, 0xacu)) >=
                        static_cast<s32>(*rawPtr(mGearResetPathNum_s))) {
                        fieldAt<be<s32>>(this, 0xacu) = 0;
                        if (fieldAt<u8>(this, 0xa3u) == 0u) {
                            sead::Vector3f cur_pos;
                            copyNpcActorPosBits(rawPtr(mActor), &cur_pos);
                            const auto* target_pos =
                                botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
                            const f32 target_dist =
                                planarDist(static_cast<f32>(target_pos->x) - cur_pos.x,
                                           static_cast<f32>(target_pos->z) - cur_pos.z, k_zero,
                                           k_half, k_three);
                            if (target_dist > static_cast<f32>(*rawPtr(mPlayerNearDistance_s))) {
                                fieldAt<be<s32>>(this, 0xa8u) =
                                    pickHorseGearLevel(rawPtr(mActor), rawPtr(mGearLevel_s));
                                vcallSelf<void, 0x124u>(this);
                                botw::abi::call<void>(0x027a2110u, this);
                            }
                        }
                    }
                }
            }
        }
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012f0a8u>(""))) {
        if (fieldAt<u8>(this, 0xa5u) != 0u) {
            botw::abi::call<void>(0x027a23bcu, this);
            botw::abi::call<void>(0x0339bf38u, rawPtr(mActor));
            changeChildWithFloat(this, rodataStr<0x1012f0c4u>(""), k_zero, 0x1012f09cu);
        }
        botw::GuestLocal<be<s32>> child_val(botw::abi::call<s32>(0x030e7b28u, horse_link.ptr()));
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1012f09cu));
        ksys::act::ai::GhsPmf setter_cb{};
        setter_cb.delta = 0;
        setter_cb.index = -1;
        setter_cb.fn_or_vptr_off = 0x027a4278u;

        auto* cur_node = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
        while (cur_node != nullptr) {
            const u8 flags = fieldAt<u8>(cur_node, 0xbu);
            if ((flags & 0x80u) != 0u) {
                const s32 count = vcallSelf<s32, 0xc4u>(cur_node);
                for (s32 i = 0; i < count; ++i) {
                    void* child = vcallSelf<void*, 0xf4u>(cur_node, i);
                    botw::GuestLocal<ksys::act::ai::GhsPmf> cb_copy(setter_cb);
                    botw::abi::call<void>(0x027a4410u, child, child_val.ptr(), key.ptr(),
                                          cb_copy.ptr());
                }
                break;
            }
            botw::abi::call<void>(0x027a4278u, reinterpret_cast<u8*>(cur_node) + 4u,
                                  child_val.ptr(), key.ptr());
            if ((fieldAt<u8>(cur_node, 0xbu) & 0x10u) == 0u)
                break;
            cur_node = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(cur_node);
        }
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012f0c4u>(""))) {
        if (botw::abi::call<u32>(0x02b40030u, 1u) != 0u) {
            sead::Vector3f pos;
            copyNpcActorPosBits(rawPtr(mActor), &pos);
            const f32 dist = planarDist(pos.x - static_cast<f32>(fieldAt<be<f32>>(this, 0xecu)),
                                        pos.z - static_cast<f32>(fieldAt<be<f32>>(this, 0xf4u)),
                                        k_zero, k_half, k_three);
            if (dist > static_cast<f32>(botw::global_at<be<f32>, 0x1012f040u>()))
                botw::abi::call<void>(0x027a1704u, this);
        } else if (void* mgr = botw::abi::call<void*>(0x0294c9c8u, rawPtr(mActor))) {
            fieldAt<u8>(this, 0xe8u) = 0u;
            clearHorseRideLink(this);
            botw::GuestLocal<sead::Vector3f> pos;
            copyNpcActorPosBits(rawPtr(mActor), pos.ptr());
            botw::abi::call<void>(0x033aa248u, mgr, pos.ptr(),
                                  static_cast<s32>(fieldAt<s8>(mgr, 0x52u)));
            virtualCall<void>(mgr, 0x44u, 3u,
                              static_cast<f32>(botw::global_at<be<f32>, 0x1012f078u>()), 0u,
                              nullptr);
            void* sub20 = botw::abi::call<void*>(0x033a6198u, static_cast<u8*>(mgr) + 0x20u);
            botw::abi::call<void>(0x027a1540u, this, sub20, 0u, 0u);
            botw::abi::call<void>(0x027a13bcu, this, rawPtr(fieldAt<gptr<void>>(mgr, 0x1cu)));
            botw::abi::call<void>(0x027a2110u, this);
            vcallSelf<void, 0x124u>(this);
        }
    } else if (aiIsCurrentChildRaw(this, rodataStr<0x1012f084u>(""))) {
        botw::abi::call<void>(0x037924b4u, reinterpret_cast<u8*>(this) + 0xd0u);
        if (!(static_cast<f32>(fieldAt<be<f32>>(this, 0xd0u)) > k_timer_limit))
            vcallSelf<void, 0x124u>(this);
    }

    if (fieldAt<u8>(this, 0xa4u) == 0u) {
        botw::GuestLocal<LocalStorage<0xc>> out_info{};
        if (botw::abi::call<u32>(0x027a2534u, this, 3u, out_info.ptr()) != 0u) {
            fieldAt<u8>(this, 0xa4u) = 1u;
            botw::abi::call<void>(0x027a284cu, this, out_info.ptr());
        }
    }

    botw::abi::call<void>(0x027a2a00u, this);
    fieldAt<u8>(this, 0xa5u) = 0u;
    fieldAt<u8>(this, 0xa6u) = 0u;
    fieldAt<u8>(this, 0xe9u) = 0u;
    botw::abi::call<void>(0x031f9d70u, horse_link.ptr(), 2u);
}

void NPCHorseRide::leave_() {
    auto* actor = reinterpret_cast<RideActorView*>(rawPtr(mActor));
    bool should_leave = static_cast<u32>(actor->fieldFc) != 0u;
    if (!should_leave) {
        if (auto* sub = rawPtr(actor->sub4fc))
            should_leave = ((static_cast<u32>(sub->flags) >> 17) & 1u) != 0u;
    }
    if (!should_leave) {
        should_leave = ((static_cast<u16>(rawPtr(actor->sub390)->flagsD0) >> 5) & 1u) != 0u;
    }
    if (!should_leave)
        return;

    if (virtualCall<void*>(actor, 0xe8u, 129) != nullptr) {
        botw::GuestLocal<HorseLinkHolder> ref{};
        ref.ptr()->flag0 = 0;
        ref.ptr()->ptr4 = 0;
        ref.ptr()->flag8 = 0;

        auto* owner = virtualCall<HorseLinkOwner*>(rawPtr(mActor), 0xe8u, 129);
        if (static_cast<s32>(owner->handleId) != -1) {
            void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(owner->mgr));
            void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(owner->mgr),
                                                  static_cast<s32>(owner->handleId),
                                                  static_cast<u32>(owner->handleFlag));
            if (target != nullptr) {
                target = dynamicCast<ActorTypeNode>(target, 0xe8u);
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        } else {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        }

        botw::GuestLocal<be<u32>> msg_id{};
        *msg_id.ptr() = 0x03800007u;
        void* dst = botw::abi::call<void*>(0x030e0414u, ref.ptr());
        botw::abi::call<void>(0x03799f3cu, rawPtr(mActor), dst, msg_id.ptr(), rawPtr(mActor), 1u);
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }
    botw::abi::call<void>(0x032ddb44u, this);
}

bool NPCHorseRide::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x032dd818u, this, heap))
        return false;
    using NpcType = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x1012ef8cu>;
    fieldAt<gptr<void>>(this, 0xB4u) =
        dynamicCast<NpcType>(static_cast<ksys::act::Actor*>(mActor), 0xE8u);
    *fieldAt<gptr<gptr<void>>>(this, 0x1E4u) = reinterpret_cast<u8*>(this) + 0x1E8u;
    fieldAt<gptr<void>>(this, 0x1ECu) = reinterpret_cast<u8*>(this) + 0x20u;
    return true;
}

void NPCHorseRide::loadParams_() {
    getStaticParam(&mGearLevel_s, "GearLevel");
    getStaticParam(&mGearResetPathNum_s, "GearResetPathNum");
    getStaticParam(&mPlayerNearDistance_s, "PlayerNearDistance");
    getAITreeVariable(&mEventBindUnit_a, "EventBindUnit");
}

bool NPCHorseRide::handleMessage_(const ksys::Message* message) {
    if (message == nullptr)
        return false;

    if (msgType(*message) == 0x08000075u) {
        bool ok = false;
        if (botw::abi::call<u32>(0x02b40030u, 1u) != 0u) {
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1012f118u));
            if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u)
                ok = true;
        }
        if (!ok)
            return false;

        void* data = msgData(*message);
        if (data == nullptr)
            return false;

        fieldAt<u8>(this, 0xe8u) = 1u;
        const auto* sender = static_cast<const be<u32>*>(msgSender(*message));
        fieldAt<be<u32>>(this, 0xf8u) = sender[0];
        fieldAt<be<u32>>(this, 0xfcu) = sender[1];
        fieldAt<be<u32>>(this, 0x100u) = sender[2];
        fieldAt<be<u32>>(this, 0x104u) = sender[3];

        if (void* npc = rawPtr(fieldAt<gptr<void>>(this, 0xb4u))) {
            fieldAt<be<u32>>(npc, 0xb34u) =
                static_cast<u32>(fieldAt<be<u32>>(npc, 0xb34u)) | 0x00040000u;
        }

        const u32 pos_x = static_cast<u32>(fieldAt<be<u32>>(data, 0x0cu));
        const u32 pos_y = static_cast<u32>(fieldAt<be<u32>>(data, 0x1cu));
        const u32 pos_z = static_cast<u32>(fieldAt<be<u32>>(data, 0x2cu));
        fieldAt<be<u32>>(this, 0xecu) = pos_x;
        fieldAt<be<u32>>(this, 0x148u) = pos_y;
        fieldAt<be<u32>>(this, 0x14cu) = pos_z;
        fieldAt<be<u32>>(this, 0xf0u) = pos_y;
        fieldAt<be<u32>>(this, 0xf4u) = pos_z;
        fieldAt<be<u32>>(this, 0x144u) = pos_x;

        const u32 front_x = static_cast<u32>(fieldAt<be<u32>>(data, 0x08u));
        const u32 front_y = static_cast<u32>(fieldAt<be<u32>>(data, 0x18u));
        const u32 front_z = static_cast<u32>(fieldAt<be<u32>>(data, 0x28u));
        fieldAt<u8>(this, 0xe9u) = 1u;
        fieldAt<be<u32>>(this, 0x194u) = front_z;
        fieldAt<be<u32>>(this, 0x190u) = front_y;
        fieldAt<be<u32>>(this, 0x18cu) = front_x;
        return true;
    }

    if (msgType(*message) == 0x03800023u) {
        fieldAt<u8>(this, 0xa5u) = 1u;
        return true;
    }
    if (msgType(*message) == 0x03800024u) {
        fieldAt<u8>(this, 0xa6u) = 1u;
        return true;
    }
    if (msgType(*message) == 0x03800027u) {
        fieldAt<u8>(this, 0xa4u) = 1u;
        return true;
    }
    if (msgType(*message) != 0x03800028u)
        return false;

    botw::GuestLocal<HorseLinkHolder> link{};
    fieldAt<u8>(this, 0xa4u) = 0u;
    acquireHorseActorLink(rawPtr(mActor), link.ptr());

    if (fieldAt<u8>(this, 0xe8u) != 0u) {
        if (botw::abi::call<u32>(0x02b40030u, 1u) != 0u) {
            fieldAt<u8>(this, 0xe9u) = 1u;
            botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
            return true;
        }
        fieldAt<u8>(this, 0xe8u) = 0u;
        clearHorseRideLink(this);
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
        return true;
    }

    void* mgr = botw::abi::call<void*>(0x0294c9c8u, rawPtr(mActor));
    if (mgr == nullptr) {
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
        return false;
    }

    void* actor = rawPtr(mActor);
    botw::GuestLocal<sead::Vector3f> pos;
    fieldAt<be<u32>>(pos.ptr(), 0x0u) = fieldAt<be<u32>>(actor, 0x204u);
    fieldAt<be<u32>>(pos.ptr(), 0x4u) = fieldAt<be<u32>>(actor, 0x214u);
    fieldAt<be<u32>>(pos.ptr(), 0x8u) = fieldAt<be<u32>>(actor, 0x224u);

    const s8 flag52 = fieldAt<s8>(mgr, 0x52u);
    botw::abi::call<void>(0x033aa248u, mgr, pos.ptr(), static_cast<s32>(flag52));
    void* sub20 = botw::abi::call<void*>(0x033a6198u, reinterpret_cast<u8*>(mgr) + 0x20u);
    botw::abi::call<void>(0x027a1540u, this, sub20, 0u, 1u);
    botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
    return true;
}

void NPCHorseRide::onPreDelete() {
    vcallSelf<void, 0x114u>(this);
    clearHorseRideLink(this);
}

bool NPCHorseRide::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce5cu, 0x1048ce58u, 0x1012efccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bd18u, 0x1048bd1cu, 0x1012ef5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012ef4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012ef3cu>>(type);
}

bool NPCHorseRide::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x027a0ce0, &NPCHorseRide::construct);
BOTW_EXPORT(0x027a0fe8, &NPCHorseRide::init_);
BOTW_EXPORT(0x027a1928, &NPCHorseRide::enter_);
BOTW_EXPORT(0x027a2b14, &NPCHorseRide::calc_);
BOTW_EXPORT(0x027a38ac, &NPCHorseRide::leave_);
BOTW_EXPORT(0x027a3a7c, &NPCHorseRide::loadParams_);
BOTW_EXPORT(0x027a3b30, &NPCHorseRide::handleMessage_);
BOTW_EXPORT(0x027a40a4, &NPCHorseRide::onPreDelete);
BOTW_EXPORT(0x027a455c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027a461c, &NPCHorseRide::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027a4718, &NPCHorseRide::hasPreDeleteCb);

} // namespace uking::ai
