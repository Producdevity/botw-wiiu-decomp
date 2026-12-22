// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRememberMesOneActorEnemyRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

RememberMesOneActorEnemyRoot*
RememberMesOneActorEnemyRoot::construct(RememberMesOneActorEnemyRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<RememberMesOneActorEnemyRoot*>(detail::allocObject(0x16cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e6eb4u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1014a6e4u);
    detail::writeGuestPtr(self, 0x130, 0x10263a00u);
    detail::writeGuestPtr(self, 0x134, 0x10263910u);

    void* sub138 = detail::addOffset(self, 0x138);
    botw::abi::call<void>(0x0378dca0u, sub138);
    detail::writeField<u32>(sub138, 0x0c, 0xffffffffu);
    detail::writeField<u32>(sub138, 0x10, 0xffffffffu);
    detail::writeField<u32>(sub138, 0x14, 0u);
    detail::writeField<u32>(sub138, 0x18, 0u);
    detail::writeField<u8>(sub138, 0x1c, 0u);
    detail::writeGuestPtr(sub138, 0x20, 0x101ad710u);

    void* sub15c = detail::addOffset(sub138, 0x24);
    botw::abi::call<void>(0x0378dca0u, sub15c);
    detail::writeField<u32>(sub15c, 0x0c, 0u);
    return self;
}

void RememberMesOneActorEnemyRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mRememberKey_s, "RememberKey");
}

void RememberMesOneActorEnemyRoot::leave_() { botw::abi::call<void>(0x025e83d8u, this); }

bool RememberMesOneActorEnemyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b508u, 0x1048b50cu, 0x1014a670u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x1014a630u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014a620u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014a610u>>(type);
}

BOTW_EXPORT(0x02870e30, &RememberMesOneActorEnemyRoot::construct);
BOTW_EXPORT(0x028711b0, &RememberMesOneActorEnemyRoot::loadParams_);

BOTW_EXPORT(0x028711ac, &RememberMesOneActorEnemyRoot::leave_);
BOTW_EXPORT(0x02871550, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02871704, &RememberMesOneActorEnemyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
