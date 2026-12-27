#include "Game/Actor/AI/aiEnemyLifted.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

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

void EnemyLifted::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (void* phys_sub = detail::readPtr(actor, 0x3a0)) {
        const u32 flags = detail::readField<u32>(phys_sub, 0x10);
        if ((flags & 0x800u) != 0u)
            detail::writeField<u32>(phys_sub, 0x10, flags & ~0x800u);
    }

    auto* child = vcallGetCurrentChild();
    if (detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u) {
        botw::GuestLocal<sead::SafeString> state_land(sead::SafeString::fromGuestAddr(0x100ec56cu));
        if (botw::abi::call<u32>(0x037b82e8u, this, state_land.ptr()) != 0u) {
            botw::abi::call<void>(0x025b7becu, this);
            return;
        }

        botw::GuestLocal<sead::SafeString> state_lift(sead::SafeString::fromGuestAddr(0x100ec574u));
        if (botw::abi::call<u32>(0x037b82e8u, this, state_lift.ptr()) == 0u) {
            setFinished();
            return;
        }

        if (botw::abi::call<u32>(0x0378af6cu, actor) == 0u) {
            setFailed();
            return;
        }

        if (botw::abi::call<u32>(0x02951afcu, actor) != 0u) {
            void* parent = botw::abi::call<void*>(0x0378af6cu, actor);
            if (detail::readGlobal<u32>(0x10486320u) == 0u) {
                detail::writeGlobal<u32>(0x10486324u, 0x100ec504u);
                detail::writeGlobal<u32>(0x10486320u, 1u);
            }
            if (parent != nullptr &&
                detail::vcallAt<u32>(parent, 0xe8, 0x0c, detail::globalPtr(0x10486324u)) == 0u) {
                parent = nullptr;
            }
            void* target_pos = botw::abi::call<void*>(0x02951c60u, actor);
            botw::abi::call<void>(0x025b7c94u, this, target_pos, parent != nullptr ? 1u : 0u);
            return;
        }

        if (botw::abi::call<u32>(0x02951b8cu, actor) != 0u) {
            detail::vcallAt<void>(this, 0x0c, 0x114);
            return;
        }

        void* parent = botw::abi::call<void*>(0x0378af6cu, actor);
        if (detail::readGlobal<u32>(0x10486320u) == 0u) {
            detail::writeGlobal<u32>(0x10486324u, 0x100ec504u);
            detail::writeGlobal<u32>(0x10486320u, 1u);
        }
        if (parent != nullptr &&
            detail::vcallAt<u32>(parent, 0xe8, 0x0c, detail::globalPtr(0x10486324u)) != 0u &&
            (detail::readField<u32>(parent, 0x854) & 0x400u) != 0u) {
            botw::abi::call<void>(0x0378b1f0u, actor, 0u);
            botw::abi::call<void>(0x0378a374u, actor, 0u);
            return;
        }

        setFailed();
        botw::abi::call<void>(0x0378b1f0u, actor, 0u);
        return;
    }

    botw::GuestLocal<sead::SafeString> state_lift(sead::SafeString::fromGuestAddr(0x100ec574u));
    if (botw::abi::call<u32>(0x037b82e8u, this, state_lift.ptr()) != 0u) {
        void* parent = botw::abi::call<void*>(0x0378af6cu, actor);
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x100ec4d4u);
        }
        if (parent == nullptr ||
            detail::vcallAt<u32>(parent, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u ||
            (detail::readField<u32>(parent, 0x364) & 0x40u) != 0u) {
            setFailed();
            return;
        }

        if (botw::abi::call<u32>(0x02951afcu, actor) != 0u) {
            const u32 lift_flag = botw::abi::call<u32>(0x03396334u, actor);
            void* target_pos = botw::abi::call<void*>(0x02951c60u, actor);
            botw::abi::call<void>(0x025b7c94u, this, target_pos, lift_flag);
            return;
        }

        if (botw::abi::call<u32>(0x02951bd4u, actor) != 0u ||
            botw::abi::call<u32>(0x02951b8cu, actor) != 0u) {
            detail::vcallAt<void>(this, 0x0c, 0x114);
            return;
        }

        void* parent2 = botw::abi::call<void*>(0x0378af6cu, actor);
        if (detail::readGlobal<u32>(0x10486320u) == 0u) {
            detail::writeGlobal<u32>(0x10486324u, 0x100ec504u);
            detail::writeGlobal<u32>(0x10486320u, 1u);
        }
        if (parent2 != nullptr &&
            detail::vcallAt<u32>(parent2, 0xe8, 0x0c, detail::globalPtr(0x10486324u)) != 0u &&
            (detail::readField<u32>(parent2, 0x854) & 0x400u) != 0u) {
            botw::abi::call<void>(0x0378b1f0u, actor, 0u);
            botw::abi::call<void>(0x0378a374u, actor, 0u);
        }
        return;
    }

    botw::GuestLocal<sead::SafeString> state_other(sead::SafeString::fromGuestAddr(0x100ec57cu));
    if (botw::abi::call<u32>(0x037b82e8u, this, state_other.ptr()) != 0u) {
        if (botw::abi::call<u32>(0x0378af6cu, actor) == 0u)
            setFailed();
        return;
    }

    const f32 scale = detail::readGlobal<f32>(0x100ec568u);
    const f32 vx = detail::readField<f32>(actor, 0x25c) * scale;
    const f32 vy = detail::readField<f32>(actor, 0x260) * scale;
    const f32 vz = detail::readField<f32>(actor, 0x264) * scale;
    detail::writeField<f32>(this, 0x20, vx);
    detail::writeField<f32>(this, 0x24, vy);
    detail::writeField<f32>(this, 0x28, vz);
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
BOTW_EXPORT(0x025b7ebc, &EnemyLifted::calc_);
BOTW_EXPORT(0x025b8398, &EnemyLifted::leave_);
BOTW_EXPORT(0x025b895c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025b8998, &aiPostLeave);
BOTW_EXPORT(0x025b89a4, &EnemyLifted::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
