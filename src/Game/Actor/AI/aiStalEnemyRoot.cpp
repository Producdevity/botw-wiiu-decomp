// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalEnemyRoot.h"

#include <array>

#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectStalEnemy.h"

namespace uking::ai {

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

bool StalEnemyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc38u, 0x1048dc3cu, 0x1015d5b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015d5a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015d594u>>(type);
}

BOTW_EXPORT(0x028f02ac, &StalEnemyRoot::construct);
BOTW_EXPORT(0x028f0df8, &StalEnemyRoot::init_);
BOTW_EXPORT(0x028f4e24, &StalEnemyRoot::loadParams_);

BOTW_EXPORT(0x028f5fbc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028f6068, &StalEnemyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
