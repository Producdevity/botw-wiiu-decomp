#include "Game/Actor/AI/aiChuchuRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using EnemyActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x100db0a0u>;
using SpawnedActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104864c8u, 0x104864ccu, 0x100db090u>;

struct DropSlotView {
    BOTW_PAD(0x0, 0x40);
    sead::SafeString name40;
};
BOTW_CHECK_OFFSET(DropSlotView, name40, 0x40);

struct DropTableSubView {
    BOTW_PAD(0x0, 0x240);
    be<u32> count240;
    gptr<gptr<DropSlotView>> entries244;
};
BOTW_CHECK_OFFSET(DropTableSubView, count240, 0x240);
BOTW_CHECK_OFFSET(DropTableSubView, entries244, 0x244);

struct ActorSub39cView {
    BOTW_PAD(0x0, 0x78);
    gptr<DropTableSubView> sub78;
};
BOTW_CHECK_OFFSET(ActorSub39cView, sub78, 0x78);

struct ChuchuActorView {
    BOTW_PAD(0x0, 0x1f8);
    u8 mtx1f8[0x30];
    BOTW_PAD(0x228, 0x174);
    gptr<ActorSub39cView> sub39c;
    BOTW_PAD(0x3a0, 0x45c);
    u8 link7fc[0x10];
    BOTW_PAD(0x80c, 0x3e4);
    u8 subBf0[0x10];
};
BOTW_CHECK_OFFSET(ChuchuActorView, mtx1f8, 0x1f8);
BOTW_CHECK_OFFSET(ChuchuActorView, sub39c, 0x39c);
BOTW_CHECK_OFFSET(ChuchuActorView, link7fc, 0x7fc);
BOTW_CHECK_OFFSET(ChuchuActorView, subBf0, 0xbf0);

struct SpawnCtxView {
    BOTW_PAD(0x0, 0x10);
    gptr<void> param10;
};
BOTW_CHECK_OFFSET(SpawnCtxView, param10, 0x10);

struct MgrAecView {
    BOTW_PAD(0x0, 0xaec);
    u8 subAec[4];
};
BOTW_CHECK_OFFSET(MgrAecView, subAec, 0xaec);

struct ChuchuSpawnPack {
    be<u32> header{};
    u8 inner[0xc4]{};
    gptr<const char> tailStr{};
};
BOTW_CHECK_OFFSET(ChuchuSpawnPack, inner, 0x4);
BOTW_CHECK_OFFSET(ChuchuSpawnPack, tailStr, 0xc8);

} // namespace

bool ChuchuRoot::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x025e7548u, this, heap) == 0u)
        return false;

    auto* enemy =
        reinterpret_cast<ChuchuActorView*>(dynamicCast<EnemyActorTypeNode>(rawPtr(mActor), 0xe8u));
    auto* actor = reinterpret_cast<ChuchuActorView*>(rawPtr(mActor));
    auto* sub78 = rawPtr(rawPtr(actor->sub39c)->sub78);
    auto* entries = rawPtr(sub78->entries244);
    const u32 idx = static_cast<u32>(sub78->count240) > 70u ? 70u : 0u;
    auto* slot = rawPtr(entries[idx]);
    sead::SafeString* name_str =
        slot != nullptr ? &slot->name40 : &botw::global_at<sead::SafeString, 0x10549fecu>();

    if (enemy != nullptr && name_str->cstr()[0] != '\0') {
        if (botw::abi::call<u32>(0x03126af4u, enemy->subBf0, mSub148, heap) == 0u)
            return false;

        botw::GuestLocal<ChuchuSpawnPack> pack;
        pack->header = 0u;
        pack->tailStr = rodataStr<0x100db070u>("");
        botw::abi::call<void>(0x031f9818u, pack->inner);

        botw::GuestLocal<sead::SafeString> key_m(rodataStr<0x100db0d0u>("@M"));
        botw::abi::call<void>(0x031f9870u, pack->inner, enemy->mtx1f8, key_m.ptr(), 0x30u, 7u);
        botw::abi::call<void>(0x037b55a4u, pack.ptr(), 10.0f);

        botw::GuestLocal<be<f32>> scale_time(
            static_cast<f32>(static_cast<s32>(*rawPtr(mScaleTime_s))));
        botw::GuestLocal<sead::SafeString> key_scale(rodataStr<0x100db0d4u>("ScaleTime"));
        botw::abi::call<void>(0x031f9870u, pack->inner, scale_time.ptr(), key_scale.ptr(), 4u, 2u);

        botw::GuestLocal<be<u8>> is_reuse(1u);
        botw::GuestLocal<sead::SafeString> key_reuse(rodataStr<0x100db0e0u>("IsReuseActor"));
        botw::abi::call<void>(0x031f9870u, pack->inner, is_reuse.ptr(), key_reuse.ptr(), 1u, 3u);

        virtualCall<void>(name_str, 0x4u, 2);
        void* spawn_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
        auto* spawn_ctx =
            reinterpret_cast<SpawnCtxView*>(rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()));
        void* spawned = botw::abi::call<void*>(0x037b5cb8u, spawn_mgr, name_str->cstr(),
                                               rawPtr(spawn_ctx->param10), pack.ptr(), 1u, 0u);
        if (spawned != nullptr) {
            if (auto* cast_spawned = reinterpret_cast<ChuchuActorView*>(
                    dynamicCast<SpawnedActorTypeNode>(spawned, 0xe8u))) {
                botw::abi::call<void>(0x020050fcu, cast_spawned, rawPtr(mActor));
                botw::abi::call<void>(0x02005044u, cast_spawned, rawPtr(mActor));
                botw::abi::call<void>(0x0378dce8u, cast_spawned->link7fc, rawPtr(mActor), 0u);
                botw::abi::call<void>(0x03126e5cu, enemy->subBf0, mSub148, cast_spawned);
            }
        } else if (botw::abi::call<u32>(0x0294ba8cu) == 0u) {
            return false;
        }
    }

    void* cur_actor = rawPtr(mActor);
    void* handle = botw::abi::call<void*>(0x02b17090u, cur_actor);
    botw::GuestLocal<gptr<void>> handle_local;
    *handle_local.ptr() = handle;
    botw::abi::call<void>(0x02b17830u, handle_local.ptr(), cur_actor);

    auto* mgr2 = reinterpret_cast<MgrAecView*>(rawPtr(botw::global_at<gptr<void>, 0x1046378cu>()));
    mFlag168 = static_cast<u8>(botw::abi::call<u32>(0x02a14244u, mgr2->subAec, rawPtr(mActor),
                                                    static_cast<f32>(*rawPtr(mParam138)),
                                                    static_cast<f32>(*rawPtr(mParam13c))) &
                               0xffu);
    return true;
}

bool ChuchuRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b838u, 0x1048b83cu, 0x100db060u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100db018u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100db008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100daff8u>>(type);
}

BOTW_EXPORT(0x02544ce8, &ChuchuRoot::init_);
BOTW_EXPORT(0x025457b4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02545964, &ChuchuRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
