#include "Game/Actor/AI/aiEnemyLifted.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using EnemyActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485ce0u, 0x10485ce4u, 0x100ec4e4u>;
using HolderActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100ec4d4u>;
using PlayerActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486320u, 0x10486324u, 0x100ec504u>;

} // namespace

void EnemyLifted::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* enemy = dynamicCast<EnemyActorTypeNode>(static_cast<void*>(mActor), 0xE8u)) {
        auto& flags = fieldAt<u8>(enemy, 0x708);
        flags = static_cast<u8>(flags & ~1u);
    }
    botw::abi::call<void>(0x0294f720u, static_cast<void*>(mActor), 4u, &fieldAt<u8>(this, 0x2C));
    botw::abi::call<void>(0x025b7ae8u, this);
}

void EnemyLifted::leave_() {
    void* actor = mActor;
    botw::abi::call<void>(0x0378b1f0u, actor, 0u);
    botw::abi::call<void>(0x02951d24u, actor);
    botw::GuestCString grab_cs("Grab");
    botw::GuestLocal<sead::SafeString> grab_str(grab_cs.cstr());
    botw::abi::call<void>(0x0339bd18u, actor, grab_str.ptr());
    if (void* enemy = dynamicCast<EnemyActorTypeNode>(actor, 0xE8u)) {
        auto& flags = fieldAt<u8>(enemy, 0x708);
        flags = static_cast<u8>(flags | 1u);
    }
    botw::abi::call<void>(0x0294f828u, static_cast<void*>(mActor), &fieldAt<u8>(this, 0x2C));
    auto& actor_flags = fieldAt<be<u32>>(actor, 0x364);
    actor_flags = static_cast<u32>(actor_flags) & ~0x40000000u;
    if (void* phys = fieldAt<gptr<void>>(actor, 0x3A0)) {
        auto& phys_flags = fieldAt<be<u32>>(phys, 0x10);
        phys_flags = static_cast<u32>(phys_flags) & ~0x800u;
    }
}

bool EnemyLifted::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd38u, 0x1048bd34u, 0x100ec4c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ec48cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ec47cu>>(type);
}

BOTW_EXPORT(0x025b7b3c, &EnemyLifted::enter_);
BOTW_EXPORT(0x025b8398, &EnemyLifted::leave_);
BOTW_EXPORT(0x025b895c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025b8998, &aiPostLeave);
BOTW_EXPORT(0x025b89a4, &EnemyLifted::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
