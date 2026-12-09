#include "Game/Actor/AI/aiNPCClerkRoot.h"

namespace uking::ai {

bool NPCClerkRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce24u, 0x1048ce28u, 0x1012dd9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x1012dd8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012dd7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012dd6cu>>(type);
}

void NPCClerkRoot::loadParams_() { botw::abi::call<void>(0x027bdaacu, this); }

BOTW_EXPORT(0x02796e8c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02796ec8, &aiPostLeave);
BOTW_EXPORT(0x02796f14, &NPCClerkRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02795e94, &NPCClerkRoot::loadParams_);

} // namespace uking::ai
