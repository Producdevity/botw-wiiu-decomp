#include "Game/Actor/AI/aiWindBoxPlace.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"

namespace uking::ai {

bool WindBoxPlace::updateForPreDelete() { return callSubobject<0x30u, 0x036703fcu, bool>(this); }

bool WindBoxPlace::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e2c8u, 0x1048e2ccu, 0x10172e14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10172e04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10172df4u>>(type);
}

BOTW_EXPORT(0x0297b980, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0297b9bc, &aiPostLeave);
BOTW_EXPORT(0x0297b9c8, &WindBoxPlace::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0297ba84, &WindBoxPlace::updateForPreDelete);

} // namespace uking::ai
