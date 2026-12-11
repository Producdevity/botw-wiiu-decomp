// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSpearRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10159ac8u>;
using SiteBossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x10159b18u>;
using AttentionActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485cc8u, 0x10485cccu, 0x10159ae8u>;

struct SoundMgrView {
    gptr<void> handle;
    be<u32> vptr;
};
BOTW_CHECK_OFFSET(SoundMgrView, handle, 0x0);
BOTW_CHECK_OFFSET(SoundMgrView, vptr, 0x4);

struct SpearActorView {
    BOTW_PAD(0x0, 0x364);
    be<u32> flags364;
    BOTW_PAD(0x368, 0x28);
    gptr<void> sub390;
    BOTW_PAD(0x394, 0xc);
    gptr<void> sub3a0;
    BOTW_PAD(0x3a4, 0x84c);
    u8 subBf0[0x10];
    BOTW_PAD(0xc00, 0x2dc);
    be<s32> modeEdc;
    BOTW_PAD(0xee0, 0xa9);
    be<u8> flagF89;
    BOTW_PAD(0xf8a, 0x98e);
    u8 sub1918[4];
};
BOTW_CHECK_OFFSET(SpearActorView, flags364, 0x364);
BOTW_CHECK_OFFSET(SpearActorView, sub390, 0x390);
BOTW_CHECK_OFFSET(SpearActorView, sub3a0, 0x3a0);
BOTW_CHECK_OFFSET(SpearActorView, subBf0, 0xbf0);
BOTW_CHECK_OFFSET(SpearActorView, modeEdc, 0xedc);
BOTW_CHECK_OFFSET(SpearActorView, flagF89, 0xf89);
BOTW_CHECK_OFFSET(SpearActorView, sub1918, 0x1918);

struct SpawnCtxView {
    BOTW_PAD(0x0, 0x10);
    gptr<void> param10;
};
BOTW_CHECK_OFFSET(SpawnCtxView, param10, 0x10);

struct SpearSpawnPack {
    be<u32> header{};
    u8 inner[0xc4]{};
    gptr<const char> tailStr{};
};
BOTW_CHECK_OFFSET(SpearSpawnPack, inner, 0x4);
BOTW_CHECK_OFFSET(SpearSpawnPack, tailStr, 0xc8);

template <u32 N> struct FixedStringStorage {
    gptr<char> stringTop{};
    be<u32> vtable{};
    be<s32> bufferSize{};
    char buf[N]{};
};

struct ActorLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0c);

struct ActorLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_OFFSET(ActorLinkData, mgr, 0x0);
BOTW_CHECK_OFFSET(ActorLinkData, handleId, 0x4);
BOTW_CHECK_OFFSET(ActorLinkData, handleFlag, 0x8);

template <u32 NameAddr> void clearNamedHandle(ksys::act::Actor* actor, const char* literal) {
    auto* mgr = botw::abi::call<SoundMgrView*>(0x02c19628u);
    virtualCall<void>(mgr, 0x4u, 2);
    void* h = botw::abi::call<void*>(0x037a7f44u, actor, rawPtr(mgr->handle),
                                     rodataStr<NameAddr>(literal));
    if (h != nullptr && botw::abi::call<u32>(0x03485c18u, h) != 0u) {
        botw::abi::call<void>(0x03485f68u, h);
    }
}

} // namespace

bool SiteBossSpearRoot::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x028c5430u, this, heap) == 0u)
        return false;

    mFlagA0 = 0u;
    auto* boss =
        reinterpret_cast<SpearActorView*>(dynamicCast<SiteBossTypeNode>(rawPtr(mActor), 0xe8u));
    if (boss == nullptr)
        return true;

    if (botw::abi::call<u32>(0x03394870u, rawPtr(mActor), 0xd459613au) != 0u) {
        boss->modeEdc = 11;
        boss->flagF89 = 0u;
    } else {
        const s32 mode = (static_cast<u8>(*rawPtr(mFlag44_s)) == 0u) ? 7 : 3;
        boss->modeEdc = mode;
        boss->flagF89 = (static_cast<u32>(mode) - 4u < 4u) ? 1u : 0u;
    }

    const s32 base_power = static_cast<s32>(*rawPtr(mThrowSpearAttackPower_s));
    u32 mult = botw::abi::call<u32>(0x02485dd8u);
    const u32 mode = static_cast<u32>(boss->modeEdc);
    const s32 step = static_cast<s32>(*rawPtr(mAttackStep24_s));
    if (mode - 4u < 4u)
        mult = 3u;
    else if (mode - 8u < 4u)
        mult = 4u;

    const s32 total = base_power + step * static_cast<s32>(mult);
    const s32 scaled = static_cast<s32>(static_cast<f32>(total) * 0.8f);
    botw::abi::call<void>(0x02b57a7cu, boss->sub1918, 3u, total, scaled);

    botw::GuestLocal<FixedStringStorage<64>> buf64;
    buf64->stringTop = buf64->buf;
    buf64->vtable = 0x10263950u;
    buf64->bufferSize = 64;
    botw::abi::call<void>(0x030b0fbcu, buf64.ptr());
    buf64->buf[0] = '\0';
    buf64->vtable = 0x10159a80u;

    botw::GuestLocal<FixedStringStorage<32>> buf32;
    buf32->stringTop = buf32->buf;
    buf32->vtable = 0x10263950u;
    buf32->bufferSize = 32;
    botw::abi::call<void>(0x030b0fbcu, buf32.ptr());
    buf32->vtable = 0x101599e8u;

    botw::GuestLocal<sead::SafeString> src(rodataStr<0x10159b54u>("AutoAim0"));
    virtualCall<void>(src.ptr(), 0x4u, 2);
    const char* src_cstr = src->cstr();
    if (rawPtr(buf32->stringTop) != src_cstr) {
        virtualCall<void>(src.ptr(), 0x4u, 2);
        const char* p = src->cstr();
        s32 len = 0;
        while (p[len] != '\0') {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
        }
        const s32 cap = static_cast<s32>(buf32->bufferSize);
        if (len >= cap)
            len = cap - 1;
        botw::abi::call<void>(0x04004fd0u, rawPtr(buf32->stringTop), src_cstr, len, 0u);
        rawPtr(buf32->stringTop)[len] = '\0';
    }
    buf32->vtable = 0x10159a18u;

    botw::GuestLocal<SpearSpawnPack> pack;
    pack->header = 0u;
    pack->tailStr = rodataStr<0x10159af8u>("");
    botw::abi::call<void>(0x031f9818u, pack->inner);
    botw::abi::call<void>(0x037b55fcu, pack.ptr(), rawPtr(mActor));

    void* spawn_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c2b8u>());
    auto* spawn_ctx =
        reinterpret_cast<SpawnCtxView*>(rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()));
    auto* spawned = reinterpret_cast<SpearActorView*>(botw::abi::call<void*>(
        0x037b5cb8u, spawn_mgr, rodataStr<0x10159b60u>("Enemy_SiteBoss_Spear_Attention"),
        rawPtr(spawn_ctx->param10), pack.ptr(), 0u, 0u));
    if (spawned == nullptr)
        return botw::abi::call<u32>(0x0294ba8cu) != 0u;

    spawned->flags364 = static_cast<u32>(spawned->flags364) | 0x4000u;
    if (void* cast_spawned = dynamicCast<AttentionActorTypeNode>(spawned, 0xe8u)) {
        botw::GuestLocal<sead::SafeString> bone(rodataStr<0x10159b4cu>("Spine_1"));
        botw::GuestLocal<sead::Vector3f> offset;
        offset->x = 0.0f;
        offset->y = -0.5f;
        offset->z = 0.0f;
        botw::abi::call<void>(0x02000130u, cast_spawned, rawPtr(mActor), bone.ptr(), offset.ptr(),
                              &botw::global_at<sead::Vector3f, 0x10549dd0u>());
    }
    botw::abi::call<void>(0x03126af4u, boss->subBf0, buf32.ptr(), heap);
    botw::abi::call<void>(0x03126e5cu, boss->subBf0, buf32.ptr(), spawned);
    return true;
}

void SiteBossSpearRoot::leave_() {
    botw::abi::call<void>(0x028c63c0u, this);
    botw::abi::call<void>(0x037988acu, rawPtr(mActor), mSub200);
    botw::abi::call<void>(0x037988acu, rawPtr(mActor), mSub18c);
    botw::abi::call<void>(0x037988acu, rawPtr(mActor), mSub118);
    botw::abi::call<void>(0x037988acu, rawPtr(mActor), mSubA4);

    clearNamedHandle<0x10159c28u>(rawPtr(mActor), "Handle0");
    clearNamedHandle<0x10159c38u>(rawPtr(mActor), "Handle1");
    clearNamedHandle<0x10159c48u>(rawPtr(mActor), "Handle2");

    auto* actor = reinterpret_cast<SpearActorView*>(rawPtr(mActor));
    if (botw::abi::call<u32>(0x030ea31cu, rawPtr(actor->sub390)) == 0u)
        return;

    auto* reloaded = reinterpret_cast<SpearActorView*>(rawPtr(mActor));
    void* sub3a0 = rawPtr(reloaded->sub3a0);
    if (sub3a0 == nullptr)
        return;

    botw::GuestLocal<ActorLinkLocal> ref{};
    ref.ptr()->actor = 0u;
    ref.ptr()->flag = 0u;
    ref.ptr()->acquired = 0u;

    auto* link = botw::abi::call<ActorLinkData*>(0x02b62ba8u);
    if (static_cast<s32>(link->handleId) != -1) {
        void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
        void* target =
            botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr), static_cast<s32>(link->handleId),
                                   static_cast<u32>(link->handleFlag));
        if (target != nullptr) {
            target = dynamicCast<ActorTypeNode>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    } else {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    }

    if (static_cast<u32>(ref.ptr()->actor) != 0u) {
        void* dst = botw::abi::call<void*>(0x030e2cb4u, ref.ptr(), 0u);
        if (dst != nullptr)
            botw::abi::call<void>(0x034c45f8u, sub3a0, dst, 0u);
    }
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

void SiteBossSpearRoot::loadParams_() {
    botw::abi::call<void>(0x028c65a8u, this); // uking::ai::SiteBossRoot::loadParams_
    getStaticParam(&mThrowSpearAttackPower_s, "ThrowSpearAttackPower");
    getStaticParam(&mThrowSpearMinDmage_s, "ThrowSpearMinDmage");
    getStaticParam(&mIceSplinterAttackPower_s, "IceSplinterAttackPower");
    getStaticParam(&mIceSplinterMinDamage_s, "IceSplinterMinDamage");
}

bool SiteBossSpearRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db74u, 0x1048db70u, 0x101599d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dae0u, 0x1048dae4u, 0x101599c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101599b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101599a8u>>(type);
}

BOTW_EXPORT(0x028d3e48, &SiteBossSpearRoot::init_);
BOTW_EXPORT(0x028d73e0, &SiteBossSpearRoot::leave_);
BOTW_EXPORT(0x028d766c, &SiteBossSpearRoot::loadParams_);

BOTW_EXPORT(0x028d85c0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028d8610, &SiteBossSpearRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
