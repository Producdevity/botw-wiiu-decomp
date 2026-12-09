#include "Game/Actor/AI/aiNPCArtistRoot.h"

namespace uking::ai {

bool NPCArtistRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cdfcu, 0x1048ce00u, 0x1012d094u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x1012d054u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012d044u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012d034u>>(type);
}

BOTW_EXPORT(0x0278c5e8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0278c624, &aiPostLeave);
BOTW_EXPORT(0x0278c638, &NPCArtistRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
