// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetRupee.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GetRupee::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489078u, 0x1048907cu, 0x100628c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489048u, 0x1048904cu, 0x100628b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100628a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10062894u>>(type);
}

BOTW_EXPORT(0x02254050, &GetRupee::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0225414c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02253f34, &constructActionWithPad<GetRupee, 0x100628d4u, 0x02253254u, 0x0u>);

} // namespace uking::action
