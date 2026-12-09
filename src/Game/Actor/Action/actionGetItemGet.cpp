// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetItemGet.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GetItemGet::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489060u, 0x10489064u, 0x100625e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489048u, 0x1048904cu, 0x100625d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100625c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100625b0u>>(type);
}

BOTW_EXPORT(0x02253968, &GetItemGet::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02253a64, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02253854, &constructActionWithPad<GetItemGet, 0x100625f0u, 0x02253254u, 0x0u>);

} // namespace uking::action
