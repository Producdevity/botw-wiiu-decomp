#include "Game/Actor/AI/aiItemAmiiboRoot.h"

namespace uking::ai {

bool ItemAmiiboRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c738u, 0x1048c73cu, 0x10114eecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10114edcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10114eccu>>(type);
}

BOTW_EXPORT(0x026d8df0, (&constructAiZero<ItemAmiiboRoot, kAiCtor, 0x1011506cu>));
BOTW_EXPORT(0x026d8e60, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026da000, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026da03c, &aiPostLeave);
BOTW_EXPORT(0x026da218, &ItemAmiiboRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
