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

} // namespace

void SiteBossLswordTornadoRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* boss = dynamicCast<BossTypeNode>(rawPtr(mActor), 0xE8u)) {
        fieldAt<be<u32>>(boss, 0xF00) =
            static_cast<u32>(fieldAt<be<u32>>(boss, 0xF00)) & ~0x00040000u;
    }
    botw::abi::call<void>(0x028bcba4u, this);
}

bool SiteBossLswordTornadoRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db24u, 0x1048db20u, 0x10156d68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10156d58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10156d48u>>(type);
}

BOTW_EXPORT(0x028bcd48, &SiteBossLswordTornadoRoot::enter_);
BOTW_EXPORT(0x028be3dc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028be418, &aiPostLeave);
BOTW_EXPORT(0x028be424, &SiteBossLswordTornadoRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
