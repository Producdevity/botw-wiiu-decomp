#include "Game/Actor/AI/aiDgnObj_DLC_SliderBlock.h"

namespace uking::ai {

bool DgnObj_DLC_SliderBlock::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba00u, 0x1048ba04u, 0x100e0678u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e0668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e0658u>>(type);
}

BOTW_EXPORT(0x02563288, &DgnObj_DLC_SliderBlock::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02563380, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025633bc, &aiPostLeave);

} // namespace uking::ai
