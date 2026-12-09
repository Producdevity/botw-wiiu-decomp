#include "Game/Actor/AI/aiLastBossShootGaleArrowRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1011daa0u>;
using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cdcu, 0x10485cd8u, 0x1011da60u>;

struct ActorAcquireHandle {
    u8 flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    u8 flag8{};
    u8 pad9[3]{};
};

struct FixedString48 {
    u8 data[48]{};
};

} // namespace

bool LastBossShootGaleArrowRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027231fcu, this, heap);
}

void LastBossShootGaleArrowRoot::calc_() { botw::abi::call<void>(0x0272470cu, this); }

bool LastBossShootGaleArrowRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8ecu, 0x1048c8f0u, 0x1011da70u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c0d0u, 0x1048c0ccu, 0x1011da50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011d9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011d9c8u>>(type);
}

void LastBossShootGaleArrowRoot::loadParams_() { botw::abi::call<void>(0x02724aa4u, this); }

BOTW_EXPORT(0x02721f4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02722ee0u>);
BOTW_EXPORT(0x02721fa0, &LastBossShootGaleArrowRoot::init_);
BOTW_EXPORT(0x02722438, &LastBossShootGaleArrowRoot::calc_);
BOTW_EXPORT(0x02722c2c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02722c68, &aiPostLeave);
BOTW_EXPORT(0x02722c74, &LastBossShootGaleArrowRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0272263c, &LastBossShootGaleArrowRoot::loadParams_);

} // namespace uking::ai
