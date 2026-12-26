// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossDie.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct SiteBossDieEffectNode {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mGen{};
    gptr<void> mEmitter{};
    gptr<const be<u32>> mIndexPtr{};
};
BOTW_CHECK_OFFSET(SiteBossDieEffectNode, mGen, 0x0c);
BOTW_CHECK_OFFSET(SiteBossDieEffectNode, mEmitter, 0x10);
BOTW_CHECK_OFFSET(SiteBossDieEffectNode, mIndexPtr, 0x14);

struct SiteBossDieActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x08);
    gptr<void> mSub3a0{};
    BOTW_PAD(0x3a4, 0x550 - 0x3a4);
    gptr<void> mSub550{};
    BOTW_PAD(0x554, 0xa18 - 0x554);
    be<u32> mFieldA18{};
    BOTW_PAD(0xa1c, 0xedc - 0xa1c);
    be<s32> mFieldEdc{};
    BOTW_PAD(0xee0, 0x1918 - 0xee0);
    be<u32> mSub1918{};
    be<u8> mFlag191c{};
    BOTW_PAD(0x191d, 0x03);
};
BOTW_CHECK_OFFSET(SiteBossDieActorView, mSub394, 0x394);
BOTW_CHECK_OFFSET(SiteBossDieActorView, mSub3a0, 0x3a0);
BOTW_CHECK_OFFSET(SiteBossDieActorView, mSub550, 0x550);
BOTW_CHECK_OFFSET(SiteBossDieActorView, mFieldA18, 0xa18);
BOTW_CHECK_OFFSET(SiteBossDieActorView, mFieldEdc, 0xedc);
BOTW_CHECK_OFFSET(SiteBossDieActorView, mSub1918, 0x1918);
BOTW_CHECK_OFFSET(SiteBossDieActorView, mFlag191c, 0x191c);

struct SiteBossDiePair {
    be<u32> mWord0{};
    be<u32> mWord4{};
};
BOTW_CHECK_SIZE(SiteBossDiePair, 0x08);

struct SiteBossDieProcLink {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    be<u32> mWord4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(SiteBossDieProcLink, 0x0c);

[[maybe_unused]] bool checkSiteBossDynamicCast(const void* obj, u32 guard_addr, u32 type_addr,
                                               u32 parent_addr) {
    if (detail::readGlobal<u32>(guard_addr) == 0u) {
        detail::writeGlobal<u32>(guard_addr, 1u);
        detail::writeGlobal<u32>(type_addr, parent_addr);
    }
    if (obj == nullptr)
        return false;
    return detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(type_addr)) != 0u;
}

void releaseSiteBossEffect(gptr<void>& effect_handle, const be<u32>& effect_gen) {
    auto* eff = reinterpret_cast<SiteBossDieEffectNode*>(detail::ptrOf(effect_handle));
    if (eff == nullptr || static_cast<u32>(eff->mGen) != static_cast<u32>(effect_gen))
        return;
    void* emitter = detail::ptrOf(eff->mEmitter);
    const void* fmt = detail::globalPtr(0x100a10dcu);
    botw::abi::call<void>(0x03b9f470u, emitter, fmt,
                          static_cast<u32>(*detail::ptrOf(eff->mIndexPtr)));
    auto* eff2 = reinterpret_cast<SiteBossDieEffectNode*>(detail::ptrOf(effect_handle));
    botw::abi::call<void>(0x03ba12a8u, emitter, eff2, fmt,
                          static_cast<u32>(*detail::ptrOf(eff2->mIndexPtr)));
    botw::abi::call<void>(0x03b95ad8u, detail::ptrOf(effect_handle), -1);
}

} // namespace

void SiteBossDie::loadParams_() {
    getStaticParam(&mWarpWaitTime_s, "WarpWaitTime");
    getStaticParam(&mIsUseYAxisSignal_s, "IsUseYAxisSignal");
}

bool SiteBossDie::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void SiteBossDie::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 init_f = detail::readGlobal<f32>(0x100a10f8u);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100a10fcu), 0u, 0u, 0u, init_f);

    if (void* sub = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); sub != nullptr) {
        const void* key = detail::globalPtr(0x10549dd0u);
        botw::abi::call<void>(0x0344ae90u, sub, key);
        botw::abi::call<void>(0x0344afc8u, sub, key);
        botw::abi::call<void>(0x0344a37cu, sub, detail::readGlobal<f32>(0x100a10f4u));
    }

    auto* actor = reinterpret_cast<SiteBossDieActorView*>(detail::ptrOf(mActor));
    if (void* sub3a0 = detail::ptrOf(actor->mSub3a0); sub3a0 != nullptr) {
        static constexpr u32 kTags[] = {3u, 8u, 10u, 0u, 7u, 9u, 1u, 5u};
        for (u32 tag_val : kTags) {
            botw::GuestLocal<be<u32>> tag(tag_val);
            botw::abi::call<void>(0x034c0d48u, sub3a0, tag.ptr());
        }
    }

    const f32 warp_wait = static_cast<f32>(*detail::ptrOf(mWarpWaitTime_s));
    mTimer3 = init_f;
    mTimer1 = warp_wait;
    mTimer2 = warp_wait;
    botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));

    auto* enemy_actor = reinterpret_cast<SiteBossDieActorView*>(detail::ptrOf(mActor));
    if (checkSiteBossDynamicCast(enemy_actor, 0x10487aa4u, 0x10487aa0u, 0x100a10ccu)) {
        botw::abi::call<void>(0x02488c68u, enemy_actor);
        const s32 state = static_cast<s32>(enemy_actor->mFieldEdc);
        enemy_actor->mFieldA18 = 1u;
        if (static_cast<u32>(state - 4) >= 4u)
            botw::abi::call<void>(0x02b6acfcu, detail::ptrOf(mActor));
        botw::abi::call<void>(0x024875dcu, enemy_actor);
        botw::abi::call<void>(0x024873c4u, enemy_actor, 0u);
        botw::abi::call<void>(0x024873e8u, enemy_actor, 0u);
    }
    botw::abi::call<void>(0x0295083cu, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02950880u, detail::ptrOf(mActor));

    auto* boss_actor = reinterpret_cast<SiteBossDieActorView*>(detail::ptrOf(mActor));
    if (checkSiteBossDynamicCast(boss_actor, 0x10485ce0u, 0x10485ce4u, 0x100a109cu)) {
        if (void* sub550 = detail::ptrOf(boss_actor->mSub550);
            sub550 != nullptr && botw::abi::call<u32>(0x02b0caf0u, sub550) != 0u) {
            botw::abi::call<void>(0x02af4174u, boss_actor, 1u);
        }
    }

    if (botw::abi::call<u32>(0x02b62774u) != 0u) {
        botw::GuestLocal<SiteBossDieProcLink> link{};
        link->mFlag8 = 0u;
        link->mFlag0 = 0u;
        link->mWord4 = 0u;
        void* ref = botw::abi::call<void*>(0x02b62ba8u);
        if (detail::readField<s32>(ref, 4) == -1) {
            botw::abi::call<void>(0x031f9dc0u, link.ptr(), nullptr);
        } else {
            void* lock = botw::abi::call<void*>(0x0378d87cu, detail::readPtr(ref, 0));
            void* proc = botw::abi::call<void*>(0x0378d8dcu, detail::readPtr(ref, 0),
                                                detail::readField<s32>(ref, 4),
                                                detail::readField<u8>(ref, 8));
            if (proc != nullptr) {
                void* target = checkSiteBossDynamicCast(proc, 0x10485cd8u, 0x10485cdcu, 0x100a107cu)
                                   ? proc
                                   : nullptr;
                botw::abi::call<void>(0x031f9dc0u, link.ptr(), target);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        }
        botw::GuestLocal<be<u32>> msg_type(0x080000b2u);
        void* handle = botw::abi::call<void*>(0x030e0414u, link.ptr());
        botw::abi::call<void>(0x030e9a28u, this, handle, msg_type.ptr(), 0u);
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
    }
}

void SiteBossDie::leave_() {
    releaseSiteBossEffect(mEffectHandle, mEffectGen);
    auto* enemy_actor = reinterpret_cast<SiteBossDieActorView*>(detail::ptrOf(mActor));
    if (checkSiteBossDynamicCast(enemy_actor, 0x10487aa4u, 0x10487aa0u, 0x100a10ccu)) {
        botw::abi::call<void>(0x02b573d0u, &enemy_actor->mSub1918);
        enemy_actor->mFlag191c = 0u;
    }
}

void SiteBossDie::calc_() {
    auto* actor = reinterpret_cast<SiteBossDieActorView*>(detail::ptrOf(mActor));
    const auto* src_pair = detail::globalPtr<const SiteBossDiePair>(0x100a1054u);
    botw::GuestLocal<SiteBossDiePair> pair{};
    pair->mWord0 = static_cast<u32>(src_pair->mWord0);
    pair->mWord4 = static_cast<u32>(src_pair->mWord4);
    if (botw::abi::call<u32>(0x0370f324u, detail::ptrOf(actor->mSub394), 59u, 0u, 0u, 0u,
                             pair.ptr(), 1u) != 0u) {
        const u64 handle = botw::abi::call<u64>(0x031abb78u, detail::ptrOf(mActor),
                                                detail::globalPtr(0x100a1108u));
        mEffectHandle = detail::globalPtr<void>(static_cast<u32>(handle >> 32));
        mEffectGen = static_cast<u32>(handle);
        detail::vcallAt<void>(this, 0x0c, 0x104);
    }
    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
        releaseSiteBossEffect(mEffectHandle, mEffectGen);
        detail::setFinished(this);
    }
}

bool SiteBossDie::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6ecu, 0x1048a6f0u, 0x100a108cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a106cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a105cu>>(type);
}

bool SiteBossDie::isFinished() const {
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x023c3344, &SiteBossDie::isFinished);
BOTW_EXPORT(0x023c2cb8, &SiteBossDie::calc_);
BOTW_EXPORT(0x023c2ef4, &SiteBossDie::loadParams_);

BOTW_EXPORT(0x023c2868, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023c28bc, &SiteBossDie::init_);
BOTW_EXPORT(0x023c28c4, &SiteBossDie::enter_);
BOTW_EXPORT(0x023c2dec, &SiteBossDie::leave_);
BOTW_EXPORT(0x023c3288, &SiteBossDie::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
