// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalEnemyRoot.h"

#include <array>
#include <bit>

#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectStalEnemy.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using EnemyActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1015d73cu>;

struct StalSpawnPack {
    be<u32> header0{};
    u8 body[0xc4]{};
    gptr<const char> tailC8{};
};
BOTW_CHECK_SIZE(StalSpawnPack, 0xcc);
BOTW_CHECK_OFFSET(StalSpawnPack, body, 0x4);
BOTW_CHECK_OFFSET(StalSpawnPack, tailC8, 0xc8);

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

void initBufferedString64(void* base, u32 offset) {
    u8* str = static_cast<u8*>(base) + offset;
    fieldAt<gptr<void>>(str, 0x0u) = str + 0xcu;
    fieldAt<be<u32>>(str, 0x4u) = 0x10263950u;
    fieldAt<be<u32>>(str, 0x8u) = 0x40u;
    botw::abi::call<void>(0x030b0fbcu, str);
    *rawPtr(fieldAt<gptr<u8>>(str, 0x0u)) = *botw::guest_to_host<const u8>(0x10263a00u);
    fieldAt<be<u32>>(str, 0x4u) = 0x1015d5f4u;
}
#endif

u32 isCurrentChildRaw(const ksys::act::ai::Ai* self, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(name_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr());
}

bool isCurrentChild(const ksys::act::ai::Ai* self, u32 name_addr) {
    return isCurrentChildRaw(self, name_addr) != 0u;
}

void acquireGuestSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = 0u;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, kBeOne, false, __ATOMIC_ACQUIRE,
                                        __ATOMIC_RELAXED)) {
        expected = 0u;
    }
#else
    (void)lock_addr;
#endif
}

void releaseGuestSpinLock(void* lock_addr) {
#if BOTW_GUEST_LAYOUT
    auto* atomic_word = reinterpret_cast<u32*>(lock_addr);
    constexpr u32 kBeOne = std::endian::native == std::endian::little ? 0x01000000u : 0x00000001u;
    u32 expected = kBeOne;
    while (!__atomic_compare_exchange_n(atomic_word, &expected, 0u, false, __ATOMIC_RELEASE,
                                        __ATOMIC_RELAXED)) {
        expected = kBeOne;
    }
#else
    (void)lock_addr;
#endif
}

void copyActorPosBits(const void* actor, void* out_vec3) {
    detail::writeField<u32>(out_vec3, 0x0, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(out_vec3, 0x4, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(out_vec3, 0x8, detail::readField<u32>(actor, 0x224));
}

void copyActorSubPosBits(const void* handle, void* out_vec3) {
    void* sub = botw::abi::call<void*>(0x030e3a9cu, handle);
    detail::writeField<u32>(out_vec3, 0x0, detail::readField<u32>(sub, 0x0c));
    detail::writeField<u32>(out_vec3, 0x4, detail::readField<u32>(sub, 0x1c));
    detail::writeField<u32>(out_vec3, 0x8, detail::readField<u32>(sub, 0x2c));
}

void* resolveStalActorLink(const void* link, void* out_ref) {
    detail::writeField<u8>(out_ref, 0x0, 0u);
    detail::writeField<u32>(out_ref, 0x4, 0u);
    detail::writeField<u8>(out_ref, 0x8, 0u);
    void* resolved = nullptr;
    const s32 handle_id = static_cast<s32>(detail::readField<u32>(link, 0x4));
    if (handle_id == -1) {
        botw::abi::call<void>(0x031f9dc0u, out_ref, 0u);
        return nullptr;
    }
    const u32 slot_id = detail::readField<u32>(link, 0x0);
    void* lock_handle = botw::abi::call<void*>(0x0378d87cu, slot_id);
    void* raw_actor = botw::abi::call<void*>(0x0378d8dcu, slot_id, static_cast<u32>(handle_id),
                                             detail::readField<u8>(link, 0x8));
    if (raw_actor) {
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x1015d62cu);
        }
        if (detail::vcallAt<u32>(raw_actor, 0xe8, 0x0c, detail::globalPtr<u8>(0x10485cdcu)) == 0u)
            raw_actor = nullptr;
        resolved = botw::abi::call<void*>(0x031f9dc0u, out_ref, raw_actor);
    }
    if (lock_handle)
        botw::abi::call<void>(0x030bb69cu, lock_handle);
    return resolved;
}

bool safeStringEqualObj(const sead::SafeString* lhs_str, const sead::SafeString* rhs_str) {
    lhs_str->callAssureTermination();
    lhs_str->callAssureTermination();
    const char* lhs = lhs_str->cstr();
    rhs_str->callAssureTermination();
    const char* rhs = rhs_str->cstr();
    if (lhs == rhs)
        return true;
    const u8 term = detail::readGlobal<u8>(0x10263a00u);
    for (s32 idx = 0; idx <= sead::SafeString::kMaxLength; ++idx) {
        if (lhs[idx] != rhs[idx])
            return false;
        if (static_cast<u8>(lhs[idx]) == term)
            return true;
    }
    return false;
}

void setStalDynamicParam(ksys::act::ai::ActionBase* root, void* value, u32 key_addr,
                         u32 recursive_fn, u32 setter_fn) {
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf;
    pmf->delta = 0;
    pmf->index = -1;
    pmf->fn_or_vptr_off = setter_fn;
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));

    ksys::act::ai::ActionBase* cur = root;
    while (cur) {
        if ((detail::readField<u8>(cur, 0x0b) & ksys::act::ai::ActionBase::Flag_80) != 0u) {
            const s32 count = cur->vcallGetNumChildren();
            for (s32 idx = 0; idx < count; ++idx) {
                ksys::act::ai::ActionBase* child = cur->vcallGetChild(idx);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(*pmf);
                botw::abi::call<bool>(recursive_fn, child, value, key.ptr(), pmf_copy.ptr());
            }
            return;
        }
        botw::abi::call<bool>(setter_fn, detail::addOffset(cur, 0x04), value, key.ptr());
        if ((detail::readField<u8>(cur, 0x0b) &
             ksys::act::ai::ActionBase::Flag_DynamicParamChild) == 0u) {
            return;
        }
        cur = cur->vcallGetCurrentChild();
    }
}

void callStalDynamicParam(ksys::act::ai::ActionBase* root, void* value, u32 key_addr,
                          u32 pmf_global_addr, u32 recursive_fn) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pmf;
    detail::writeField<u32>(pmf.ptr(), 0x0, detail::readGlobal<u32>(pmf_global_addr));
    detail::writeField<u32>(pmf.ptr(), 0x4, detail::readGlobal<u32>(pmf_global_addr + 4u));
    botw::abi::call<bool>(recursive_fn, root, value, key.ptr(), pmf.ptr());
}

void clearStalPartCounter(void* actor) {
    void* counter = detail::vcallAt<void*>(actor, 0xe8, 0x2bc);
    detail::writeField<u32>(counter, 0x0, 0u);
}

void setStalFlag5(StalEnemyRoot* self) {
    void* bits = botw::abi::call<void*>(0x028f6124u, detail::addOffset(self, 0x210));
    botw::abi::call<void>(0x028f6018u, bits, 5u, 1u);
}

void resetDeadCheckTimer(StalEnemyRoot* self, f32 step) {
    botw::abi::call<void>(0x028f5a94u, detail::addOffset(self, 0x158),
                          detail::readField<f32>(detail::readPtr(self, 0x4c), 0x0));
    botw::abi::call<void>(0x028f5aa0u, detail::addOffset(self, 0x158), step);
}

void clearStalSub90(StalEnemyRoot* self) {
    detail::writeField<u8>(self, 0xac, 0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x90));
    detail::vcallWithThis<void>(self, 0xb0, 0x1c, detail::addOffset(self, 0x90));
}

void clearStalSubC4(StalEnemyRoot* self) {
    detail::writeField<u8>(self, 0xe0, 0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xc4));
    detail::vcallWithThis<void>(self, 0xe4, 0x1c, detail::addOffset(self, 0xc4));
}

void pickTargetTransition(StalEnemyRoot* self) {
    if (botw::abi::call<u32>(0x0378da88u, detail::addOffset(self, 0x168)) != 0u)
        botw::abi::call<void>(0x028f1c08u, self);
    else
        botw::abi::call<void>(0x028f1f58u, self);
}

} // namespace

StalEnemyRoot* StalEnemyRoot::construct(StalEnemyRoot* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<StalEnemyRoot*>(kOperatorNew, 0x224u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1015da6cu);

    for (u32 off = 0x20u; off <= 0x2cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0x30u) = 0x1015db94u;
    fieldAt<u8>(self, 0x34u) = 0u;

    fieldAt<be<u32>>(self, 0x38u) = 0u;
    for (u32 off = 0x3cu; off <= 0x6cu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x70u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0x74u) = 0x08000007u;
    fieldAt<u8>(self, 0x78u) = 0u;
    fieldAt<be<u32>>(self, 0x7cu) = 0x1015d67cu;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x80u);
    fieldAt<be<u32>>(self, 0x8cu) = 0u;

    fieldAt<be<u32>>(self, 0xb0u) = 0x1015d694u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x90u);
    initLinkRecord(self, 0x9cu);
    fieldAt<u8>(self, 0xacu) = 0u;
    fieldAt<be<u32>>(self, 0xb0u) = 0x101ad7c0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xb4u);
    fieldAt<be<u32>>(self, 0xc0u) = 0u;

    fieldAt<be<u32>>(self, 0xe4u) = 0x1015d694u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xc4u);
    initLinkRecord(self, 0xd0u);
    fieldAt<u8>(self, 0xe0u) = 0u;
    fieldAt<be<u32>>(self, 0xe8u) = 0x01800004u;
    fieldAt<u8>(self, 0xecu) = 0u;
    fieldAt<be<u32>>(self, 0xe4u) = 0x101ad3d8u;

    fieldAt<be<u32>>(self, 0xf0u) = actor_raw + 0x3d4u;
    fieldAt<be<u32>>(self, 0xf4u) = 0x08000017u;
    fieldAt<u8>(self, 0xf8u) = 0u;
    fieldAt<be<u32>>(self, 0xfcu) = 0x1015d6b4u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x100u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x10cu);
    const auto& ident = botw::global_at<std::array<be<u32>, 12>, 0x10549864u>();
    for (u32 i = 0; i < 12u; ++i)
        fieldAt<be<u32>>(self, 0x118u + i * 4u) = ident[i];
    fieldAt<be<u32>>(self, 0x148u) = 0u;

    initVec3(self, 0x14cu, 0.0f, 0.0f, -1.0f);
    initVec3(self, 0x158u, 0.0f, 0.0f, -1.0f);
    fieldAt<be<u32>>(self, 0x164u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x168u);

    initBufferedString64(self, 0x174u);
    initBufferedString64(self, 0x1c0u);

    fieldAt<u8>(self, 0x20cu) = 0u;
    fieldAt<be<u32>>(self, 0x210u) = 0x1015d74cu;
    fieldAt<u8>(self, 0x214u) = 0u;
    fieldAt<be<f32>>(self, 0x218u) = 80.0f;
    fieldAt<be<f32>>(self, 0x21cu) = 160.0f;
    fieldAt<be<f32>>(self, 0x220u) = 60.0f;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool StalEnemyRoot::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x028f0b14u, this, heap) == 0u)
        return false;

    void* enemy = dynamicCast<EnemyActorTypeNode>(rawPtr(mActor), 0xe8u);
    if (!enemy)
        return false;

    fieldAt<be<u32>>(enemy, 0xa18u) = 1u;

    auto* gparam_head = reinterpret_cast<const ActorGParamListView*>(getGParamList());
    auto* stal_head = static_cast<const ksys::res::GParamListObjectStalEnemy*>(
        getGParamListObj(gparam_head, 64u));
    mHeadActorName.assignCopy(stal_head->mHeadActorName.mValue);

    auto* gparam_arm = reinterpret_cast<const ActorGParamListView*>(getGParamList());
    auto* stal_arm =
        static_cast<const ksys::res::GParamListObjectStalEnemy*>(getGParamListObj(gparam_arm, 64u));
    mLeftArmActorName.assignCopy(stal_arm->mLeftArmActorName.mValue);

    if (botw::abi::call<u32>(0x02b5bec0u, enemy, heap) == 0u)
        return false;
    if (botw::abi::call<u32>(0x02b5bec8u, enemy, heap) == 0u)
        return false;

    if (botw::abi::call<u32>(0x0294ba8cu) == 0u && *rawPtr(mIsCreateStalPart_m)) {
        botw::GuestLocal<StalSpawnPack> pack;
        pack->header0 = 0u;
        pack->tailC8 = rodataStr<0x1015d6ccu>("");
        botw::abi::call<void>(0x031f9818u, pack->body);

        auto* actor = reinterpret_cast<const ActorView*>(rawPtr(mActor));
        const f32 offset_x = static_cast<f32>(botw::global_at<be<f32>, 0x1015d77cu>());
        const f32 offset_y = static_cast<f32>(botw::global_at<be<f32>, 0x1015d79cu>());
        botw::GuestLocal<sead::Vector3f> spawn_pos;
        spawn_pos->x = static_cast<f32>(actor->mPosX) + offset_x;
        spawn_pos->y = static_cast<f32>(actor->mPosY) + offset_y;
        fieldAt<be<u32>>(spawn_pos.ptr(), 8u) = fieldAt<be<u32>>(actor, 0x224u);

        botw::GuestLocal<sead::SafeString> key_pos(sead::SafeString::fromGuestAddr(0x1015d7a8u));
        botw::abi::call<void>(0x031f9870u, pack->body, spawn_pos.ptr(), key_pos.ptr(), 0xcu, 4u);

        if (static_cast<u8>(mHeadActorName.cstr()[0]) != botw::global_at<u8, 0x10263a00u>()) {
            mHeadActorName.callAssureTermination();
            void* spawn_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
            void* spawn_ctx = rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>());
            void* spawned = botw::abi::call<void*>(0x037b5cb8u, spawn_mgr, mHeadActorName.cstr(),
                                                   rawPtr(fieldAt<gptr<void>>(spawn_ctx, 0x10u)),
                                                   pack.ptr(), 1u, 0u);
            if (!spawned)
                return false;

            auto* link_slot = virtualCall<gptr<void>*>(spawned, 0xe8u, 86u);
            void* link_val = virtualCall<void*>(spawned, 0xe8u, 29u);
            *link_slot = link_val;
            botw::abi::call<void>(0x02b5bef0u, enemy, spawned);
        }

        if (botw::abi::call<u32>(0x028f0c64u, this, &mLeftArmActorName, 1u) == 0u)
            return false;
    }

    botw::abi::call<void>(0x02b5baf0u, reinterpret_cast<u8*>(this) + 0x214u);
    fieldAt<be<u32>>(this, 0x218u) = fieldAt<be<u32>>(rawPtr(mSearchDistXZ_s), 0u);
    const f32 search_xz = static_cast<f32>(*rawPtr(mSearchDistXZ_s));
    fieldAt<be<f32>>(this, 0x21cu) = search_xz + search_xz;
    fieldAt<be<u32>>(this, 0x220u) = fieldAt<be<u32>>(rawPtr(mSearchDistY_s), 0u);
    fieldAt<gptr<void>>(rawPtr(mStalEnemyUnit_a), 0u) = reinterpret_cast<u8*>(this) + 0x210u;

    if (auto* awareness = rawPtr(actorView(rawPtr(mActor))->mAwareness)) {
        fieldAt<be<f32>>(awareness, 0x22cu) =
            static_cast<f32>(*rawPtr(mSearchDistXZ_s)) *
            static_cast<f32>(botw::global_at<be<f32>, 0x1015d7a4u>());
        botw::abi::call<void>(0x0317c440u, awareness);
    }

    return true;
}

void StalEnemyRoot::loadParams_() {
    getStaticParam(&mDeadCount_s, "DeadCount");
    getStaticParam(&mSearchFrame_s, "SearchFrame");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mOutOfWaterOffset_s, "OutOfWaterOffset");
    getStaticParam(&mDeadCheckFrame_s, "DeadCheckFrame");
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mSmallSpreadDist_s, "SmallSpreadDist");
    getStaticParam(&mSearchDistXZ_s, "SearchDistXZ");
    getStaticParam(&mSearchDistY_s, "SearchDistY");
    getStaticParam(&mFallHeight_s, "FallHeight");
    getMapUnitParam(&mIsCreateStalPart_m, "IsCreateStalPart");
    getAITreeVariable(&mIsStopFallCheck_a, "IsStopFallCheck");
    getAITreeVariable(&mStalEnemyUnit_a, "StalEnemyUnit");
}

void StalEnemyRoot::calc_() {
    if (isCurrentChild(this, 0x1015d894u)) {
        ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
        if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
            detail::writeField<u8>(this, 0x20c, 0u);
            void* actor = rawPtr(mActor);
            if (detail::readField<u8>(actor, 0x54) != 3u &&
                (detail::readField<u32>(actor, 0x64) & 1u) == 0u) {
                botw::abi::call<void>(0x0378a374u, actor, 0u);
            }
        }
        return;
    }

    if (detail::readField<u8>(this, 0x20c) != 0u) {
        botw::abi::call<void>(0x028f2544u, this);
        return;
    }

    void* sub38 = detail::readPtr(this, 0x38);
    if (sub38) {
        if (detail::readField<u8>(rawPtr(mIsStopFallCheck_a), 0x0) != 0u) {
            botw::abi::call<void>(0x02b29260u, sub38);
        } else {
            const bool active = isCurrentChild(this, 0x1015d89cu);
            const u8 prev_flags = detail::readField<u8>(sub38, 0x0c);
            const u8 next_flags =
                active ? static_cast<u8>(prev_flags | 0x04u) : static_cast<u8>(prev_flags & 0xfbu);
            detail::writeField<u8>(sub38, 0x0c, next_flags);
            botw::abi::call<void>(0x02b292c0u, detail::readPtr(this, 0x38));
        }
    }

    void* actor = rawPtr(mActor);
    if (isCurrentChild(this, 0x1015d914u))
        return;

    const u8 state_bits = detail::readField<u8>(this, 0x214);
    if (((state_bits >> 5) & 1u) == 0u) {
        if (((state_bits >> 4) & 1u) != 0u) {
            detail::writeField<u8>(this, 0x214, static_cast<u8>(state_bits | 0x20u));
            clearStalPartCounter(actor);
            if (!isCurrentChild(this, 0x1015d924u) &&
                detail::vcallAt<u32>(this, 0x0c, 0x114) != 0u) {
                botw::abi::call<void>(0x028f2558u, this);
                return;
            }
        } else {
            void* counter = detail::vcallAt<void*>(actor, 0xe8, 0x2bc);
            if (counter && static_cast<s32>(detail::readField<u32>(counter, 0x0)) < 1) {
                void* counter_write = detail::vcallAt<void*>(actor, 0xe8, 0x2bc);
                detail::writeField<u32>(counter_write, 0x0, 1u);
            }
        }
    }

    void* hit_obj = botw::abi::call<void*>(0x02b62bc8u, actor);
    if (hit_obj && ((detail::readField<u16>(hit_obj, 0x18e) >> 1) & 1u) != 0u) {
        const bool check_hit =
            !(isCurrentChild(this, 0x1015d8a4u) && detail::vcallAt<u32>(this, 0x0c, 0x114) == 0u);
        if (check_hit) {
            const u32 kind = detail::vcallAt<u32>(hit_obj, 0x1c, 0x4c, 0u);
            const f32 spread_dist = detail::readField<f32>(
                kind == 0u ? static_cast<const void*>(rawPtr(mSpreadDist_s))
                           : static_cast<const void*>(rawPtr(mSmallSpreadDist_s)),
                0x0);
            if (spread_dist > detail::readGlobal<f32>(0x1015d77cu)) {
                const f32 spread_sq = spread_dist * spread_dist;
                botw::GuestLocal<detail::LocalStorage<0x34>> hit_info;
                detail::vcallAt<void>(hit_obj, 0x1c, 0x11c, hit_info.ptr());
                void* hit_link = detail::vcallAt<void*>(hit_obj, 0x1c, 0x124);
                if (botw::abi::call<u32>(0x0378da88u, hit_link) != 0u) {
                    void* hit_link_copy = detail::vcallAt<void*>(hit_obj, 0x1c, 0x124);
                    void* lock_addr = detail::addOffset(this, 0x148);
                    acquireGuestSpinLock(lock_addr);
                    botw::abi::call<void>(0x0378dce8u, detail::addOffset(this, 0x100),
                                          rawPtr(mActor), 0u);
                    botw::abi::call<void>(0x0378dc60u, detail::addOffset(this, 0x10c),
                                          hit_link_copy);
                    botw::abi::call<void>(0x03c6fe5cu, hit_info.ptr(),
                                          detail::addOffset(this, 0x118));
                    botw::abi::call<void>(0x04005140u);
                    releaseGuestSpinLock(lock_addr);

                    void* actor_for_list = rawPtr(mActor);
                    void* awareness = detail::readPtr(actor_for_list, 0x38c);
                    if (awareness) {
                        botw::GuestLocal<sead::Vector3f> actor_pos;
                        copyActorPosBits(actor_for_list, actor_pos.ptr());
                        botw::GuestLocal<detail::LocalStorage<0x14>> iter;
                        detail::writeField<u32>(iter.ptr(), 0x00, 0xffffffffu);
                        detail::writeField<u32>(iter.ptr(), 0x04, 0u);
                        detail::writeField<u32>(iter.ptr(), 0x08, 0u);
                        detail::writeField<u32>(iter.ptr(), 0x0c, 0u);
                        detail::writeGuestPtr(iter.ptr(), 0x10, 0x101b1198u);

                        void* list_base = detail::addOffset(awareness, 0x04);
                        while (void* entry =
                                   botw::abi::call<void*>(0x03180344u, list_base, iter.ptr())) {
                            botw::GuestLocal<sead::Vector3f> entry_pos;
                            detail::writeField<u32>(entry_pos.ptr(), 0x0,
                                                    detail::readField<u32>(entry, 0x58));
                            detail::writeField<u32>(entry_pos.ptr(), 0x4,
                                                    detail::readField<u32>(entry, 0x68));
                            detail::writeField<u32>(entry_pos.ptr(), 0x8,
                                                    detail::readField<u32>(entry, 0x78));
                            const f32 dist_sq =
                                botw::abi::call<f32>(0x03c6fcc8u, entry_pos.ptr(), actor_pos.ptr());
                            if (dist_sq < spread_sq) {
                                botw::GuestLocal<detail::LocalStorage<0xc>> entry_ref;
                                resolveStalActorLink(detail::addOffset(entry, 0x04),
                                                     entry_ref.ptr());
                                const u32 id = botw::abi::call<u32>(0x030e0414u, entry_ref.ptr());
                                botw::abi::call<void>(0x02b38984u, detail::addOffset(this, 0xf0),
                                                      id, 1u);
                                botw::abi::call<void>(0x031f9d70u, entry_ref.ptr(), 2u);
                            }
                        }
                        botw::abi::call<void>(0x03180688u, iter.ptr(), 0u);
                    }
                }
            }
        }
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    const f32 limit_zero = detail::readGlobal<f32>(0x1015d890u);
    const f32 step_value = detail::readGlobal<f32>(0x1015d780u);
    const u32 step_bits = detail::readGlobal<u32>(0x1015d780u);
    if (detail::readField<f32>(this, 0x14c) > limit_zero) {
        botw::abi::call<void>(0x037924b4u, detail::addOffset(this, 0x14c));
    } else {
        if (isCurrentChildRaw(this, 0x1015d924u) != 1u)
            botw::abi::call<void>(0x028f12b8u, this);
        const u32 search_bits = detail::readField<u32>(rawPtr(mSearchFrame_s), 0x0);
        detail::writeField<u32>(this, 0x14c, search_bits);
        detail::writeField<u32>(this, 0x150, search_bits);
        detail::writeField<u32>(this, 0x154, step_bits);
    }

    if (botw::abi::call<u32>(0x0378da88u, detail::addOffset(this, 0x168)) != 0u) {
        if (botw::abi::call<u32>(0x02b5d408u, actor, detail::addOffset(this, 0x168)) == 0u) {
            botw::abi::call<void>(0x0378da14u, detail::addOffset(this, 0x168));
        } else if (isCurrentChild(this, 0x1015d938u)) {
            botw::GuestLocal<detail::LocalStorage<0xc>> target_ref;
            resolveStalActorLink(detail::addOffset(this, 0x168), target_ref.ptr());
            botw::GuestLocal<sead::Vector3f> target_pos;
            if (botw::abi::call<u32>(0x030e44e4u, target_ref.ptr(), 30u) != 0u) {
                botw::GuestLocal<u8> flag_one(1u);
                setStalDynamicParam(child, flag_one.ptr(), 0x1015d8d4u, 0x028f5e70u, 0x028f5b10u);
                botw::GuestLocal<u8> flag_mode(
                    static_cast<u8>(botw::abi::call<u32>(0x030e2aecu, target_ref.ptr()) & 0xffu));
                setStalDynamicParam(child, flag_mode.ptr(), 0x1015d8e0u, 0x028f5e70u, 0x028f5b10u);

                botw::GuestLocal<detail::LocalStorage<0xc>> linked_ref;
                detail::writeField<u8>(linked_ref.ptr(), 0x0, 0u);
                detail::writeField<u32>(linked_ref.ptr(), 0x4, 0u);
                detail::writeField<u8>(linked_ref.ptr(), 0x8, 0u);
                if (botw::abi::call<u32>(0x030e2e4cu, target_ref.ptr(), linked_ref.ptr()) != 0u)
                    copyActorSubPosBits(linked_ref.ptr(), target_pos.ptr());
                else
                    copyActorSubPosBits(target_ref.ptr(), target_pos.ptr());
                botw::abi::call<void>(0x031f9d70u, linked_ref.ptr(), 2u);
            } else {
                botw::GuestLocal<u8> flag_zero(0u);
                setStalDynamicParam(child, flag_zero.ptr(), 0x1015d8d4u, 0x028f5e70u, 0x028f5b10u);
                botw::GuestLocal<u8> flag_zero2(0u);
                setStalDynamicParam(child, flag_zero2.ptr(), 0x1015d8e0u, 0x028f5e70u, 0x028f5b10u);
                copyActorSubPosBits(target_ref.ptr(), target_pos.ptr());
            }
            setStalDynamicParam(child, target_pos.ptr(), 0x1015d8f4u, 0x028f5d24u, 0x028f5aa8u);
            botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
        }
    }

    if (isCurrentChild(this, 0x1015d924u)) {
        const f32 next_time = detail::readField<f32>(this, 0x158) + step_value;
        detail::writeField<f32>(this, 0x158, next_time);
        if (!(next_time > limit_zero)) {
            if (botw::abi::call<u32>(0x02b5c9b8u, actor) != 0u) {
                detail::writeField<u32>(this, 0x164, 0u);
            } else {
                const s32 count = static_cast<s32>(detail::readField<u32>(this, 0x164)) + 1;
                detail::writeField<s32>(this, 0x164, count);
                if (count >= static_cast<s32>(detail::readField<u32>(rawPtr(mDeadCount_s), 0x0))) {
                    clearStalPartCounter(actor);
                    detail::writeField<u8>(
                        this, 0x214, static_cast<u8>(detail::readField<u8>(this, 0x214) | 0x20u));
                }
            }
            const u32 dead_frame_bits = detail::readField<u32>(rawPtr(mDeadCheckFrame_s), 0x0);
            detail::writeField<u32>(this, 0x158, dead_frame_bits);
            detail::writeField<u32>(this, 0x15c, dead_frame_bits);
            detail::writeField<u32>(this, 0x160, step_bits);
        }
    } else if (isCurrentChild(this, 0x1015d8acu)) {
        const f32 next_time = detail::readField<f32>(this, 0x158) + step_value;
        detail::writeField<f32>(this, 0x158, next_time);
        if (!(next_time > limit_zero)) {
            botw::GuestLocal<sead::Vector3f> target_pos;
            copyActorPosBits(actor, target_pos.ptr());
            botw::GuestLocal<detail::LocalStorage<0xc>> part_link;
            botw::abi::call<void>(0x0378dca0u, part_link.ptr());
            botw::GuestLocal<detail::LocalStorage<0xc>> part_ref;
            detail::writeField<u8>(part_ref.ptr(), 0x0, 0u);
            detail::writeField<u32>(part_ref.ptr(), 0x4, 0u);
            detail::writeField<u8>(part_ref.ptr(), 0x8, 0u);
            botw::abi::call<void>(0x02b5ce58u, actor, part_link.ptr(), 0u);
            void* resolved = resolveStalActorLink(part_link.ptr(), part_ref.ptr());
            if (resolved) {
                auto* part_name = botw::abi::call<sead::SafeString*>(0x030e0578u, part_ref.ptr());
                if (safeStringEqualObj(part_name, &mHeadActorName)) {
                    botw::abi::call<void>(0x028f1f14u, this, 1u, 1u);
                } else {
                    const u32 flag25 = botw::abi::call<u32>(0x030e44e4u, part_ref.ptr(), 25u);
                    botw::abi::call<void>(0x028f1f14u, this, flag25, 1u);
                }
                copyActorSubPosBits(part_ref.ptr(), target_pos.ptr());
                botw::GuestLocal<u8> bit6(
                    static_cast<u8>((detail::readField<u8>(this, 0x214) >> 6) & 1u));
                setStalDynamicParam(child, bit6.ptr(), 0x1015d948u, 0x028f5e70u, 0x028f5b10u);
                botw::GuestLocal<u8> bit7(
                    static_cast<u8>((detail::readField<u8>(this, 0x214) >> 7) & 1u));
                setStalDynamicParam(child, bit7.ptr(), 0x1015d900u, 0x028f5e70u, 0x028f5b10u);
                setStalDynamicParam(child, target_pos.ptr(), 0x1015d8f4u, 0x028f5d24u, 0x028f5aa8u);
                detail::writeField<u32>(this, 0x164, 0u);
            } else {
                botw::abi::call<void>(0x028f1f14u, this, 0u, 0u);
                void* bits6 = botw::abi::call<void*>(0x028f6124u, detail::addOffset(this, 0x210));
                botw::GuestLocal<u8> bit6(
                    static_cast<u8>(botw::abi::call<u32>(0x028f6048u, bits6, 6u) & 0xffu));
                callStalDynamicParam(child, bit6.ptr(), 0x1015d948u, 0x1015d58cu, 0x028f5e70u);
                void* bits7 = botw::abi::call<void*>(0x028f6124u, detail::addOffset(this, 0x210));
                botw::GuestLocal<u8> bit7(
                    static_cast<u8>(botw::abi::call<u32>(0x028f6048u, bits7, 7u) & 0xffu));
                callStalDynamicParam(child, bit7.ptr(), 0x1015d900u, 0x1015d58cu, 0x028f5e70u);
                callStalDynamicParam(child, target_pos.ptr(), 0x1015d8f4u, 0x1015d584u,
                                     0x028f5d24u);
                const s32 count = static_cast<s32>(detail::readField<u32>(this, 0x164)) + 1;
                detail::writeField<s32>(this, 0x164, count);
                if (count >= static_cast<s32>(detail::readField<u32>(rawPtr(mDeadCount_s), 0x0))) {
                    clearStalPartCounter(actor);
                    setStalFlag5(this);
                }
            }
            resetDeadCheckTimer(this, step_value);
            botw::abi::call<void>(0x031f9d70u, part_ref.ptr(), 2u);
            botw::abi::call<void>(0x0378da14u, part_link.ptr());
        }
    }

    if (isCurrentChild(this, 0x1015d924u) && isCurrentChild(this, 0x1015d924u) &&
        botw::abi::call<u32>(0x028f5c70u, child) != 0u &&
        botw::abi::call<u32>(0x03399fdcu, actor) != 0u) {
        if (isCurrentChild(this, 0x1015d89cu)) {
            clearStalPartCounter(actor);
            setStalFlag5(this);
        } else {
            void* sub414 = detail::vcallAt<void*>(actor, 0xe8, 0x414);
            if (sub414 &&
                botw::abi::call<u32>(0x028f58a4u, detail::addOffset(sub414, 0x18), 0u) != 0u) {
                clearStalPartCounter(actor);
                setStalFlag5(this);
            } else {
                void* bits5 = botw::abi::call<void*>(0x028f6124u, detail::addOffset(this, 0x210));
                if ((botw::abi::call<u32>(0x028f6048u, bits5, 5u) != 0u ||
                     detail::vcallAt<u32>(child, 0x0c, 0x34) != 0u) &&
                    botw::abi::call<u32>(0x02b5c9b0u, actor) != 0u) {
                    clearStalPartCounter(actor);
                    setStalFlag5(this);
                    aiChangeChildRaw(this, detail::globalPtr<const char>(0x1015d914u), nullptr);
                    return;
                }
            }
        }
    }

    if (isCurrentChildRaw(this, 0x1015d924u) != 1u) {
        const bool is_8b4 = isCurrentChild(this, 0x1015d8b4u);
        if (detail::vcallAt<u32>(this, 0x0c, 0x114) != 0u) {
            botw::abi::call<void>(0x028f2558u, this);
            return;
        }
        if (isCurrentChild(this, 0x1015d89cu)) {
            botw::GuestLocal<sead::SafeString> key_8bc(
                sead::SafeString::fromGuestAddr(0x1015d8bcu));
            botw::abi::call<void>(0x0339bd38u, actor, key_8bc.ptr());
        } else {
            bool run_common_active = true;
            if (is_8b4) {
                if (botw::abi::call<u32>(0x028f2734u, this) != 0u) {
                    if (detail::vcallAt<u32>(child, 0x0c, 0x34) != 0u) {
                        void* sub38_cur = detail::readPtr(this, 0x38);
                        if (sub38_cur &&
                            ((detail::readField<u8>(sub38_cur, 0x0c) >> 1) & 1u) != 0u) {
                            botw::abi::call<void>(0x028f279cu, this);
                            return;
                        }
                        if (botw::abi::call<u32>(0x028f1b94u, this) == 0u) {
                            botw::abi::call<void>(0x028f236cu, this);
                            return;
                        }
                        if (botw::abi::call<u32>(0x0378da88u, detail::addOffset(this, 0x168)) != 0u)
                            botw::abi::call<void>(0x028f1c08u, this);
                        else
                            botw::abi::call<void>(0x028f1f58u, this);
                        return;
                    }
                    run_common_active = false;
                }
            } else if (botw::abi::call<u32>(0x028f125cu, this) != 0u) {
                botw::abi::call<void>(0x028f27acu, this);
                return;
            }

            if (run_common_active && isCurrentChildRaw(this, 0x1015d95cu) != 1u) {
                if (detail::readField<u8>(this, 0xe0) != 0u) {
                    if (botw::abi::call<u32>(0x02951ac0u, actor) != 0u) {
                        clearStalSubC4(this);
                        aiChangeChildRaw(this, detail::globalPtr<const char>(0x1015d89cu), nullptr);
                        return;
                    }
                    if (botw::abi::call<u32>(0x0378af6cu, actor) == 0u)
                        clearStalSubC4(this);
                }
                void* sub38_cur = detail::readPtr(this, 0x38);
                if (sub38_cur && ((detail::readField<u8>(sub38_cur, 0x0c) >> 1) & 1u) != 0u) {
                    if (isCurrentChildRaw(this, 0x1015d8c4u) != 1u)
                        botw::abi::call<void>(0x028f279cu, this);
                    return;
                }
                if (detail::vcallAt<u32>(child, 0x0c, 0x34) != 0u) {
                    if (botw::abi::call<u32>(0x0378da88u, detail::addOffset(this, 0x168)) != 0u) {
                        if (botw::abi::call<u32>(0x028f1b94u, this) != 0u &&
                            !isCurrentChild(this, 0x1015d938u)) {
                            botw::abi::call<void>(0x028f1c08u, this);
                            return;
                        }
                    } else if (botw::abi::call<u32>(0x028f1b94u, this) != 0u &&
                               !isCurrentChild(this, 0x1015d8acu) &&
                               !isCurrentChild(this, 0x1015d8ccu)) {
                        botw::abi::call<void>(0x028f1f58u, this);
                        return;
                    }
                }
            }
        }
    }

    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (detail::vcallAt<u32>(this, 0x0c, 0x114) != 0u) {
            botw::abi::call<void>(0x028f2558u, this);
            return;
        }
        void* sub38_cur = detail::readPtr(this, 0x38);
        if (sub38_cur && ((detail::readField<u8>(sub38_cur, 0x0c) >> 1) & 1u) != 0u) {
            botw::abi::call<void>(0x028f12b8u, this);
            botw::abi::call<void>(0x028f279cu, this);
            return;
        }

        if (isCurrentChild(this, 0x1015d924u) || isCurrentChild(this, 0x1015d95cu) ||
            isCurrentChild(this, 0x1015d89cu)) {
            botw::abi::call<void>(0x028f12b8u, this);
            if (botw::abi::call<u32>(0x028f1b94u, this) == 0u) {
                if (isCurrentChildRaw(this, 0x1015d8a4u) != 1u)
                    botw::abi::call<void>(0x028f236cu, this);
            } else {
                pickTargetTransition(this);
            }
        } else if (isCurrentChild(this, 0x1015d938u) || isCurrentChild(this, 0x1015d8ccu)) {
            pickTargetTransition(this);
        } else if (isCurrentChild(this, 0x1015d8acu)) {
            botw::abi::call<void>(0x028f1f58u, this);
        } else if (isCurrentChild(this, 0x1015d8a4u) ||
                   botw::abi::call<u32>(0x028f1b94u, this) == 0u) {
            botw::abi::call<void>(0x028f236cu, this);
        } else {
            pickTargetTransition(this);
        }
    }

    if (detail::readField<u8>(this, 0xac) != 0u) {
        if (botw::abi::call<u32>(0x0378da88u, detail::addOffset(this, 0xb4)) != 0u &&
            !isCurrentChild(this, 0x1015d924u) && !isCurrentChild(this, 0x1015d95cu)) {
            if (detail::vcallAt<u32>(this, 0x0c, 0x124) != 0u) {
                if (botw::abi::call<u32>(0x028f280cu, this) != 0u) {
                    botw::abi::call<void>(0x028f2cacu, this);
                    clearStalSub90(this);
                    return;
                }
            } else if (isCurrentChild(this, 0x1015d8acu)) {
                botw::abi::call<void>(0x028f1f14u, this, 1u, 1u);
            }
        }
        clearStalSub90(this);
    }
}

bool StalEnemyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc38u, 0x1048dc3cu, 0x1015d5b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015d5a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015d594u>>(type);
}

BOTW_EXPORT(0x028f02ac, &StalEnemyRoot::construct);
BOTW_EXPORT(0x028f0df8, &StalEnemyRoot::init_);
BOTW_EXPORT(0x028f2d0c, &StalEnemyRoot::calc_);
BOTW_EXPORT(0x028f4e24, &StalEnemyRoot::loadParams_);

BOTW_EXPORT(0x028f5fbc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028f6068, &StalEnemyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
