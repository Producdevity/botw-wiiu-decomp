// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitOnObj.h"

namespace uking::action {

bool WaitOnObj::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae4cu, 0x1048ae50u, 0x100b7fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a9bcu, 0x1048a9b8u, 0x100b7fc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b7fb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b7fa0u>>(type);
}

BOTW_EXPORT(0x0244a800, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02401490u>);
BOTW_EXPORT(0x0244ab28, &WaitOnObj::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
