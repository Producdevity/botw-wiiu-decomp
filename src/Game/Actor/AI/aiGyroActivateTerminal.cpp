#include "Game/Actor/AI/aiGyroActivateTerminal.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

GyroActivateTerminal* GyroActivateTerminal::construct(GyroActivateTerminal* self,
                                                      const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<GyroActivateTerminal*>(kOperatorNew, 0x50u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1010d508u);

    void* sub20 = detail::fieldPtr(self, 0x20);
    detail::writeField<u32>(sub20, 0x20, 0x1010d474u);
    botw::abi::call<void>(0x0378dca0u, sub20);
    detail::writeField<u32>(sub20, 0x14, 0u);
    detail::writeField<u32>(sub20, 0x18, 0u);
    detail::writeField<u32>(sub20, 0x10, 0xffffffffu);
    detail::writeField<u32>(sub20, 0x0c, 0xffffffffu);
    detail::writeField<u8>(sub20, 0x1c, 0u);
    detail::writeField<u8>(sub20, 0x28, 0u);
    detail::writeField<u32>(sub20, 0x24, 0x01800012u);
    detail::writeField<u32>(sub20, 0x20, 0x101ad020u);
    detail::writeField<u32>(sub20, 0x20, 0x1010d494u);
    detail::writeField<u8>(self, 0x4c, 0u);
    return self;
}

bool GyroActivateTerminal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c544u, 0x1048c548u, 0x1010d464u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010d454u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010d444u>>(type);
}

BOTW_EXPORT(0x026a5b08, &GyroActivateTerminal::construct);
BOTW_EXPORT(0x026a628c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026a62c8, &aiPostLeave);
BOTW_EXPORT(0x026a62e4, &GyroActivateTerminal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
