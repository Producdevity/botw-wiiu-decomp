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

bool SiteBossDie::init_(sead::Heap* heap) { return true; }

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
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this);
    if (res_1 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this);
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
BOTW_EXPORT(0x023c3288, &SiteBossDie::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
