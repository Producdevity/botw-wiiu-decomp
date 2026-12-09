#include "Game/Actor/AI/aiPipeDrawing.h"

namespace uking::ai {

bool PipeDrawing::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d008u, 0x1048d00cu, 0x10136d34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10136d24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10136d14u>>(type);
}

BOTW_EXPORT(0x027e8180, (&constructAiZero<PipeDrawing, kAiCtor, 0x10136e08u>));
BOTW_EXPORT(0x027e81e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e8c60, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e8c9c, &aiPostLeave);
BOTW_EXPORT(0x027e8ca8, &PipeDrawing::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
