// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossRoot.h"

#include "Game/Actor/AI/aiGuest.h"
#include "botw/globals.h"

namespace uking::ai {

namespace {

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10157ffcu>;
using SiteBossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x1015800cu>;

struct SiteBossPartSubView {
    BOTW_PAD(0x00, 0x19c);
    be<u32> mFlags19c{};
};
BOTW_CHECK_OFFSET(SiteBossPartSubView, mFlags19c, 0x19c);

struct SiteBossPartView {
    BOTW_PAD(0x00, 0x14);
    gptr<SiteBossPartSubView> mSub{};
    BOTW_PAD(0x18, 0x6e);
    u8 mFlags86{};
    BOTW_PAD(0x87, 0xf9);
    be<f32> mValue180{};
};
BOTW_CHECK_OFFSET(SiteBossPartView, mSub, 0x14);
BOTW_CHECK_OFFSET(SiteBossPartView, mFlags86, 0x86);
BOTW_CHECK_OFFSET(SiteBossPartView, mValue180, 0x180);

struct SiteBossActorView {
    BOTW_PAD(0x00, 0x330);
    gptr<void> mField330{};
    BOTW_PAD(0x334, 0x60);
    gptr<void> mAsCtrl{};
    BOTW_PAD(0x398, 0x164);
    gptr<void> mField4FC{};
    BOTW_PAD(0x500, 0x9c0);
    be<f32> mWeakPointDamageRate{};
    BOTW_PAD(0xec4, 0x04);
    be<s32> mBlownOffAtWeakPointHitNum{};
    BOTW_PAD(0xecc, 0x1c);
    u8 mFlagEE8{};
};
BOTW_CHECK_OFFSET(SiteBossActorView, mField330, 0x330);
BOTW_CHECK_OFFSET(SiteBossActorView, mAsCtrl, 0x394);
BOTW_CHECK_OFFSET(SiteBossActorView, mField4FC, 0x4fc);
BOTW_CHECK_OFFSET(SiteBossActorView, mWeakPointDamageRate, 0xec0);
BOTW_CHECK_OFFSET(SiteBossActorView, mBlownOffAtWeakPointHitNum, 0xec8);
BOTW_CHECK_OFFSET(SiteBossActorView, mFlagEE8, 0xee8);

void configureChemicalPart(void* siteBoss, u32 keyAddr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(keyAddr));
    auto* part = botw::abi::call<SiteBossPartView*>(0x03799dd4u, siteBoss, key.ptr());
    if (!part)
        return;

    botw::abi::call<void>(0x03198230u, part, 1);
    const u32 flags = static_cast<u32>(part->mSub->mFlags19c);
    const bool needsReset =
        ((flags & 0x100u) != 0u && (flags & 0x8u) != 0u && (part->mFlags86 & 4u) == 0u) ||
        static_cast<f32>(part->mValue180) > 0.0f;
    if (needsReset)
        botw::abi::call<void>(0x03199310u, part, 0);
}

void pushRootDemoState(void* actor) {
    if (void* ctrl = rawPtr(fieldAt<gptr<void>>(actor, 0x394u))) {
        botw::GuestCString cs("Root");
        botw::GuestLocal<sead::SafeString> key(cs.cstr());
        botw::abi::call<void>(0x0370e85cu, ctrl, key.ptr());
    }
}

} // namespace

bool SiteBossRoot::init_(sead::Heap* heap) {
    (void)heap;
    if (!dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xe8u))
        return false;

    if (void* siteBoss = dynamicCast<SiteBossTypeNode>(rawPtr(mActor), 0xe8u)) {
        virtualCall<void>(siteBoss, 0xe8u, 50, 1);
        configureChemicalPart(siteBoss, 0x10158034u);
        configureChemicalPart(siteBoss, 0x10158044u);

        auto* bossView = reinterpret_cast<SiteBossActorView*>(siteBoss);
        bossView->mWeakPointDamageRate =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(*mWeakPointDamageRate_s)));
        bossView->mBlownOffAtWeakPointHitNum = static_cast<s32>(*mBlownOffAtWeakPointHitNum_s);

        const char* flagStr = mIsPlayed_DemoFlagName_s.cstr();
        if (flagStr[0] != '\0') {
            auto* actorView = reinterpret_cast<SiteBossActorView*>(rawPtr(mActor));
            if (rawPtr(actorView->mField4FC) != nullptr &&
                botw::abi::call<s32>(0x02e1cc84u, &mIsPlayed_DemoFlagName_s, 0) != 0) {
                bossView->mFlagEE8 = 1u;
            }
        }
    }

    if (void* mgr = rawPtr(botw::global_at<gptr<void>, 0x1046f37cu>())) {
        auto* actorView = reinterpret_cast<SiteBossActorView*>(rawPtr(mActor));
        botw::abi::call<void>(0x033ee718u, mgr, rawPtr(actorView->mField330));
    }

    mFlag71 = 0u;
    auto* actorView = reinterpret_cast<SiteBossActorView*>(rawPtr(mActor));
    if (void* ctrl = rawPtr(actorView->mAsCtrl)) {
        botw::GuestLocal<sead::SafeString> rootKey(sead::SafeString::fromGuestAddr(0x1015802cu));
        botw::abi::call<void>(0x0370e85cu, ctrl, rootKey.ptr());
    }
    return true;
}

void SiteBossRoot::leave_() {
    void* site_boss = dynamicCast<SiteBossTypeNode>(rawPtr(mActor), 0xE8u);
    if (!site_boss)
        return;

    void* actor = rawPtr(mActor);
    if (botw::abi::call<bool>(0x030ea31cu, rawPtr(fieldAt<gptr<void>>(actor, 0x390u)))) {
        if (!botw::abi::call<bool>(0x02b7a89cu, rawPtr(mActor), 0.5f)) {
            pushRootDemoState(rawPtr(mActor));
            botw::abi::call<void>(0x02b757d4u, rawPtr(mActor), 1);
        }
        if (void* link = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
            void* tag = botw::global_ptr_at<u8, 0x10549dd0u>();
            botw::abi::call<void>(0x0344ae90u, link, tag);
            botw::abi::call<void>(0x0344afc8u, link, tag);
        }
        if (botw::abi::call<bool>(0x02b7a89cu, rawPtr(mActor), 0.5f)) {
            u32 boss_flags = fieldAt<be<u32>>(site_boss, 0xF00u);
            if ((boss_flags & 0x80u) != 0u)
                fieldAt<be<u32>>(site_boss, 0xF00u) = boss_flags & ~0x80u;
            botw::abi::call<void>(0x02488fd0u, site_boss);
        }
    } else if (botw::abi::call<bool>(0x0315aec8u,
                                     rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x390u)))) {
        if (void* ctrl = virtualCall<void*>(site_boss, 0xE8u, 126))
            virtualCall<void>(ctrl, 0x1Cu, 11, static_cast<u8*>(site_boss) + 0xE8Cu);
        botw::abi::call<void>(0x02488fd0u, site_boss);
    }

    botw::abi::call<void>(0x024879ccu, site_boss);
    botw::abi::call<void>(0x02489020u, site_boss);
    botw::abi::call<void>(0x03078afcu, 0);
}

bool SiteBossRoot::handleMessage_(const ksys::Message& message) {
    const auto* msg_type = virtualCall<const be<u32>*>(&message, 0x00u, 3);
    return *msg_type == 0x03000007u;
}

void SiteBossRoot::loadParams_() {
    getStaticParam(&mOffFlagIndexAtClipping_s, "OffFlagIndexAtClipping");
    getStaticParam(&mAddAttackPower_s, "AddAttackPower");
    getStaticParam(&mForceRecoverHitMax_s, "ForceRecoverHitMax");
    getStaticParam(&mForceRecoverDamageMax_s, "ForceRecoverDamageMax");
    getStaticParam(&mAddForceRecoverHitNum_s, "AddForceRecoverHitNum");
    getStaticParam(&mAddForceRecoverDamage_s, "AddForceRecoverDamage");
    getStaticParam(&mBlownOffAtWeakPointHitNum_s, "BlownOffAtWeakPointHitNum");
    getStaticParam(&mDemoPlayHPRate_s, "DemoPlayHPRate");
    getStaticParam(&mWeakPointDamageRate_s, "WeakPointDamageRate");
    getStaticParam(&mIsRemainBoss_s, "IsRemainBoss");
    getStaticParam(&mDemoName_s, "DemoName");
    getStaticParam(&mNormalEntryName_s, "NormalEntryName");
    getStaticParam(&mAtDownEntryName_s, "AtDownEntryName");
    getStaticParam(&mIsPlayed_DemoFlagName_s, "IsPlayed_DemoFlagName");
    getMapUnitParam(&mUniqueNameMessageLabel_m, "UniqueNameMessageLabel");
}

bool SiteBossRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dae0u, 0x1048dae4u, 0x10157fbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10157facu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10157f9cu>>(type);
}

bool SiteBossRoot::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x028c5430, &SiteBossRoot::init_);
BOTW_EXPORT(0x028c63c0, &SiteBossRoot::leave_);
BOTW_EXPORT(0x028c65a8, &SiteBossRoot::loadParams_);
BOTW_EXPORT(0x028c67bc, &SiteBossRoot::handleMessage_);

BOTW_EXPORT(0x028c70dc, &SiteBossRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028d8608, &SiteBossRoot::hasPreDeleteCb);

} // namespace uking::ai
