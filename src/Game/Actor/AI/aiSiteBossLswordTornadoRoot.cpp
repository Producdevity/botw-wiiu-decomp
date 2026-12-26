#include "Game/Actor/AI/aiSiteBossLswordTornadoRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10156d78u>;
using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10156da8u>;
using BossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x10156db8u>;

struct ActorLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0C);

struct EnemyLinkView {
    BOTW_PAD(0x0, 0xbf0);
    be<u32> subBf0;
};
BOTW_CHECK_OFFSET(EnemyLinkView, subBf0, 0xbf0);

struct ActorLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_OFFSET(ActorLinkData, mgr, 0x0);
BOTW_CHECK_OFFSET(ActorLinkData, handleId, 0x4);
BOTW_CHECK_OFFSET(ActorLinkData, handleFlag, 0x8);

} // namespace

void SiteBossLswordTornadoRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* boss = dynamicCast<BossTypeNode>(rawPtr(mActor), 0xE8u)) {
        fieldAt<be<u32>>(boss, 0xF00) =
            static_cast<u32>(fieldAt<be<u32>>(boss, 0xF00)) & ~0x00040000u;
    }
    botw::abi::call<void>(0x028bcba4u, this);
}

void SiteBossLswordTornadoRoot::leave_() {
    auto* enemy =
        reinterpret_cast<EnemyLinkView*>(dynamicCast<EnemyTypeNode>(rawPtr(mActor), 0xe8u));
    bool has_link = false;
    if (enemy != nullptr) {
        botw::GuestLocal<sead::SafeString> link_name(rodataStr<0x10156f58u>("Tornado"));
        const u32 link = botw::abi::call<u32>(0x031271f0u, &enemy->subBf0, link_name.ptr(), 1u);
        has_link = botw::abi::call<u32>(0x0378da88u, link) != 0u;
    }
    if (!has_link)
        return;

    botw::GuestLocal<ActorLinkLocal> ref{};
    ref.ptr()->actor = 0u;
    ref.ptr()->acquired = 0u;
    ref.ptr()->flag = 0u;

    botw::GuestLocal<sead::SafeString> link_name(rodataStr<0x10156f58u>("Tornado"));
    auto* link = botw::abi::call<ActorLinkData*>(0x031271f0u, &enemy->subBf0, link_name.ptr());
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

    if (botw::abi::call<u32>(0x030e0f04u, ref.ptr()) == 0u) {
        botw::GuestLocal<be<u32>> msg_id{};
        *msg_id.ptr() = 0x08000004u;
        void* dst = botw::abi::call<void*>(0x030e0414u, ref.ptr());
        botw::abi::call<void>(0x03799f3cu, rawPtr(mActor), dst, msg_id.ptr(), nullptr, 1u);
    }
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

bool SiteBossLswordTornadoRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db24u, 0x1048db20u, 0x10156d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10156d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10156d48u>>(type);
}

BOTW_EXPORT(0x028bcd48, &SiteBossLswordTornadoRoot::enter_);
BOTW_EXPORT(0x028bd734, &SiteBossLswordTornadoRoot::leave_);
BOTW_EXPORT(0x028be3dc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028be418, &aiPostLeave);
BOTW_EXPORT(0x028be424, &SiteBossLswordTornadoRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
