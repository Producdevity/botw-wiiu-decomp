// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossBowRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using SiteBossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x10155428u>;

struct SiteBossAiCtrlView {
    BOTW_PAD(0x0, 0xd0);
    be<u16> flagsD0;
};
BOTW_CHECK_OFFSET(SiteBossAiCtrlView, flagsD0, 0xd0);

struct SiteBossActorView {
    BOTW_PAD(0x0, 0x4);
    sead::SafeString name4;
    BOTW_PAD(0xc, 0x384);
    gptr<SiteBossAiCtrlView> aiCtrl390;
    BOTW_PAD(0x394, 0xb48);
    be<s32> modeEdc;
    BOTW_PAD(0xee0, 0x20);
    be<u32> flagsF00;
    u8 subF04[4];
    BOTW_PAD(0xf08, 0xa10);
    u8 sub1918[4];
};
BOTW_CHECK_OFFSET(SiteBossActorView, name4, 0x4);
BOTW_CHECK_OFFSET(SiteBossActorView, aiCtrl390, 0x390);
BOTW_CHECK_OFFSET(SiteBossActorView, modeEdc, 0xedc);
BOTW_CHECK_OFFSET(SiteBossActorView, flagsF00, 0xf00);
BOTW_CHECK_OFFSET(SiteBossActorView, subF04, 0xf04);
BOTW_CHECK_OFFSET(SiteBossActorView, sub1918, 0x1918);

bool safeStringEquals(sead::SafeString* lhs, const char* rhs_str) {
    botw::GuestLocal<sead::SafeString> rhs(rhs_str);
    virtualCall<void>(lhs, 0x4u, 2);
    virtualCall<void>(lhs, 0x4u, 2);
    virtualCall<void>(rhs.ptr(), 0x4u, 2);
    const char* a = lhs->cstr();
    const char* b = rhs->cstr();
    if (a == b)
        return true;
    for (u32 i = 0; i <= 0x80000u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == 0u)
            return true;
    }
    return false;
}

} // namespace

bool SiteBossBowRoot::init_(sead::Heap* heap) {
    if (botw::abi::call<u32>(0x028c5430u, this, heap) == 0u)
        return false;

    mPhaseState = 0;

    if (auto* boss = reinterpret_cast<SiteBossActorView*>(
            dynamicCast<SiteBossTypeNode>(rawPtr(mActor), 0xe8u))) {
        if (safeStringEquals(&boss->name4, rodataStr<0x10155514u>("Enemy_SiteBoss_Bow_R"))) {
            boss->modeEdc = 8;
        } else {
            boss->modeEdc = (static_cast<u8>(*rawPtr(mFlag44_s)) == 0u) ? 4 : 0;
        }

        const s32 base_power = static_cast<s32>(*rawPtr(mReflectArrowAttackPower_s));
        u32 mult = botw::abi::call<u32>(0x02485dd8u);
        const u32 mode = static_cast<u32>(boss->modeEdc);
        const s32 step = static_cast<s32>(*rawPtr(mAttackStep24_s));
        if (mode - 4u < 4u)
            mult = 3u;
        else if (mode - 8u < 4u)
            mult = 4u;

        const s32 total = base_power + step * static_cast<s32>(mult);
        const s32 scaled = static_cast<s32>(static_cast<f32>(total) * 0.8f);
        botw::abi::call<void>(0x02b57a7cu, boss->sub1918, 0u, total, scaled);
    }

    botw::abi::call<void>(0x0378dce8u, mLinkAc, rawPtr(mActor), 0u);

    if (botw::abi::call<u32>(0x0294ba8cu) == 0u) {
        for (u32 i = 0; i < 4u; ++i)
            botw::abi::call<void>(0x028afd94u, this, i, heap);
        for (u32 i = 0; i < 4u; ++i)
            botw::abi::call<void>(0x028aff6cu, this, i);
        for (u32 i = 0; i < 24u; ++i)
            botw::abi::call<void>(0x028b0258u, this, i);
    }

    if (static_cast<u8>(*rawPtr(mFlag44_s)) == 0u && botw::abi::call<u32>(0x02e181c0u, 0u) == 0u &&
        static_cast<s32>(mPhaseState) == 0) {
        if (auto* boss = reinterpret_cast<SiteBossActorView*>(
                dynamicCast<SiteBossTypeNode>(rawPtr(mActor), 0xe8u))) {
            for (u32 i = 0; i < 4u; ++i)
                botw::abi::call<void>(0x02a207e4u, boss->subF04, i);
            for (u32 i = 0; i < 4u; ++i)
                botw::abi::call<void>(0x02a1e11cu, boss->subF04, 0u, i);
        }
        mPhaseState = 1;
    }

    return true;
}

void SiteBossBowRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028c573cu, this, params);

    auto* boss =
        reinterpret_cast<SiteBossActorView*>(dynamicCast<SiteBossTypeNode>(rawPtr(mActor), 0xe8u));

    bool has_tag = false;
    if (boss == nullptr) {
        has_tag = botw::abi::call<u32>(0x03394870u, rawPtr(mActor), 0xd459613au) != 0u;
    } else {
        if (static_cast<s32>(mPhaseState) == 1)
            boss->flagsF00 = static_cast<u32>(boss->flagsF00) | 0x00020000u;

        if (botw::abi::call<u32>(0x03394870u, rawPtr(mActor), 0xd459613au) != 0u) {
            boss->modeEdc = 8;
        } else {
            boss->modeEdc = (static_cast<u8>(*rawPtr(mFlag44_s)) == 0u) ? 4 : 0;
        }
        boss->flagsF00 = static_cast<u32>(boss->flagsF00) | 0x00800000u;
        has_tag = botw::abi::call<u32>(0x03394870u, rawPtr(mActor), 0xd459613au) != 0u;
    }

    bool skip_flag_check = false;
    if (has_tag) {
        auto* val_ptr = virtualCall<const be<s32>*>(boss, 0xe8u, 86);
        const s32 val = val_ptr != nullptr ? static_cast<s32>(*val_ptr) : 1;
        skip_flag_check = val > 0;
    }

    if (!skip_flag_check && botw::abi::call<u32>(0x02e181c0u, 0u) != 0u) {
        mPhaseState = 2;
    } else if (static_cast<s32>(mPhaseState) == 0) {
        if (boss != nullptr) {
            for (u32 i = 0; i < 4u; ++i)
                botw::abi::call<void>(0x02a207e4u, boss->subF04, i);
            for (u32 i = 0; i < 4u; ++i)
                botw::abi::call<void>(0x02a1e11cu, boss->subF04, 0u, i);
            boss->flagsF00 = static_cast<u32>(boss->flagsF00) | 0x00020000u;
        }
        mPhaseState = 1;
    }

    bool need_effect = true;
    if (botw::abi::call<u32>(0x02e181c0u, 0u) == 0u) {
        if (virtualCall<u32>(this, 0x0cu, 25) != 0u) {
            botw::GuestLocal<sead::SafeString> key(rodataStr<0x1015552cu>("出現デモ待ち"));
            need_effect = botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u;
        } else {
            need_effect = false;
        }
    }

    if (need_effect) {
        botw::abi::call<void>(0x02476efcu, rawPtr(mActor), 1u, 1u);
        mHasActiveEffect = 1u;
    } else {
        mHasActiveEffect = 0u;
    }

    auto* ai_ctrl = rawPtr(reinterpret_cast<SiteBossActorView*>(rawPtr(mActor))->aiCtrl390);
    if (((static_cast<u16>(ai_ctrl->flagsD0) >> 7) & 1u) != 0u)
        boss->flagsF00 = static_cast<u32>(boss->flagsF00) & ~0x00020000u;
}

void SiteBossBowRoot::leave_() {
    botw::abi::call<void>(0x028c63c0u, this);
    if (botw::abi::call<u32>(0x030ea31cu, this) == 0u) {
        mPhaseState = 0;
        for (s32 i = 0; i < 4; ++i)
            botw::abi::call<void>(0x028b0eecu, this, i);
    }

    auto* ai_ctrl = rawPtr(reinterpret_cast<SiteBossActorView*>(rawPtr(mActor))->aiCtrl390);
    if (botw::abi::call<u32>(0x0315aec8u, ai_ctrl) == 0u &&
        static_cast<u8>(mHasActiveEffect) != 0u) {
        mHasActiveEffect = 0u;
        botw::abi::call<void>(0x02476efcu, rawPtr(mActor), 0, 1);
    }
}

void SiteBossBowRoot::loadParams_() {
    botw::abi::call<void>(0x028c65a8u, this); // uking::ai::SiteBossRoot::loadParams_
    getStaticParam(&mArrowRainAttackPower_s, "ArrowRainAttackPower");
    getStaticParam(&mAtMinPower_s, "AtMinPower");
    getStaticParam(&mReflectArrowAttackPower_s, "ReflectArrowAttackPower");
    getStaticParam(&mDemoName_s, "DemoName");
}

bool SiteBossBowRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dae8u, 0x1048daecu, 0x101553d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dae0u, 0x1048dae4u, 0x101553b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101553a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10155398u>>(type);
}

BOTW_EXPORT(0x028b0544, &SiteBossBowRoot::init_);
BOTW_EXPORT(0x028b0964, &SiteBossBowRoot::enter_);
BOTW_EXPORT(0x028b10a4, &SiteBossBowRoot::leave_);
BOTW_EXPORT(0x028b1154, &SiteBossBowRoot::loadParams_);

BOTW_EXPORT(0x028b1470, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028b14c0, &SiteBossBowRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
