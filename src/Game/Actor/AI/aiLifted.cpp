// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLifted.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool Lifted::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca3cu, 0x1048ca38u, 0x1011f3acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011f39cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011f38cu>>(type);
}

void Lifted::enter_(ksys::act::ai::InlineParamPack*) {
    fieldAt<be<u32>>(this, 0x24u) = 0u;
    fieldAt<u8>(this, 0x48u) = 0;
    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(this) + 0x2Cu);
    virtualCall<void>(reinterpret_cast<u8*>(this) + 0x2Cu, 0x20u, 2);

    ksys::act::Actor* actor = mActor;
    if (void* body = fieldAt<gptr<void>>(actor, 0xF4u))
        botw::abi::call<void>(0x03489294u, body, 0u);
    fieldAt<u8>(this, 0x28u) = 0;
    botw::abi::call<void>(0x0339bd70u, actor);

    if (!botw::abi::call<bool>(0x030ea2f4u, this)) {
        if ((static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) & 0x40000000u) != 0u ||
            botw::abi::call<bool>(0x02951ac0u, actor)) {
            botw::abi::call<void>(0x0272d704u, this);
            return;
        }
    }
    botw::abi::call<void>(0x0272d6f4u, this);
}

void Lifted::loadParams_() { getStaticParam(&mIsGetItem_s, "IsGetItem"); }

BOTW_EXPORT(0x0272e630, &Lifted::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0272d724, &Lifted::enter_);
BOTW_EXPORT(0x0272e224, &Lifted::loadParams_);
} // namespace uking::ai
