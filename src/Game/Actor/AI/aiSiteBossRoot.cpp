// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10157ffcu>;
using SiteBossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x1015800cu>;

void pushRootDemoState(void* actor) {
    if (void* ctrl = rawPtr(fieldAt<gptr<void>>(actor, 0x394u))) {
        botw::GuestCString cs("Root");
        botw::GuestLocal<sead::SafeString> key(cs.cstr());
        botw::abi::call<void>(0x0370e85cu, ctrl, key.ptr());
    }
}

} // namespace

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

BOTW_EXPORT(0x028c63c0, &SiteBossRoot::leave_);
BOTW_EXPORT(0x028c65a8, &SiteBossRoot::loadParams_);
BOTW_EXPORT(0x028c67bc, &SiteBossRoot::handleMessage_);

BOTW_EXPORT(0x028c70dc, &SiteBossRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028d8608, &SiteBossRoot::hasPreDeleteCb);

} // namespace uking::ai
