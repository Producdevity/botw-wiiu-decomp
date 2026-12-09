#include "Game/Actor/AI/aiCloseSmallAttack.h"

namespace uking::ai {

bool CloseSmallAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8b0u, 0x1048b8b4u, 0x100dcb9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b8acu, 0x1048b8a8u, 0x100dcb8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dcb54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dcb44u>>(type);
}

BOTW_EXPORT(0x0254eae0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0254eb1c, &aiPostLeave);
BOTW_EXPORT(0x0254eb98, &CloseSmallAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
