// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRun.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Run::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3a8u, 0x1048a3acu, 0x10097280u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x10097270u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10097260u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10097250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10097240u>>(type);
}

BOTW_EXPORT(0x02391d6c, &Run::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02391c04, &constructActionWithPad<Run, 0x1009729cu, 0x022f88ccu, 0x80u>);

} // namespace uking::action
