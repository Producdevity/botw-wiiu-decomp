#include "Game/Actor/AI/aiNewMannequinRoot.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

NewMannequinRoot* NewMannequinRoot::construct(NewMannequinRoot* self, const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<NewMannequinRoot*>(kOperatorNew, 0x58u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u32>(self, 0x0c, 0x1012c66cu);

    void* sub28 = detail::fieldPtr(self, 0x28);
    detail::writeField<u32>(sub28, 0x20, 0x1012c5d4u);
    botw::abi::call<void>(0x0378dca0u, sub28);
    detail::writeField<u32>(sub28, 0x14, 0u);
    detail::writeField<u32>(sub28, 0x18, 0u);
    detail::writeField<u32>(sub28, 0x10, 0xffffffffu);
    detail::writeField<u32>(sub28, 0x0c, 0xffffffffu);
    detail::writeField<u8>(sub28, 0x1c, 0u);
    detail::writeField<u8>(sub28, 0x28, 0u);
    detail::writeField<u32>(sub28, 0x24, 0x01800029u);
    detail::writeField<u32>(sub28, 0x20, 0x101ad020u);
    detail::writeField<u8>(sub28, 0x2d, 0u);
    detail::writeField<u8>(sub28, 0x2c, 0u);
    detail::writeField<u32>(sub28, 0x20, 0x1012c5f4u);
    return self;
}

bool NewMannequinRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cdc8u, 0x1048cdccu, 0x1012c5c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012c5b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012c5a4u>>(type);
}

BOTW_EXPORT(0x0278750c, &NewMannequinRoot::construct);
BOTW_EXPORT(0x02787a40, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02787a7c, &aiPostLeave);
BOTW_EXPORT(0x02787aa0, &NewMannequinRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
