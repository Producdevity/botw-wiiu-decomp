#include "Game/Actor/Action/actionNPCArtistAnchorWait.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCArtistAnchorWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c88u, 0x10489c8cu, 0x10081becu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489c70u, 0x10489c74u, 0x10081bdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10081bccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10081bbcu>>(type);
}

BOTW_EXPORT(0x0230da6c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0230c078u>);
BOTW_EXPORT(0x0230dd00, &NPCArtistAnchorWait::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0230da08,
            &constructActionWithPad<NPCArtistAnchorWait, 0x10081c1cu, 0x0230bf9cu, 0x60u>);

} // namespace uking::action
