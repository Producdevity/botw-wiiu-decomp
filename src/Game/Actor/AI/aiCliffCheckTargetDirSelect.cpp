#include "Game/Actor/AI/aiCliffCheckTargetDirSelect.h"

namespace uking::ai {

bool CliffCheckTargetDirSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool CliffCheckTargetDirSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool CliffCheckTargetDirSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool CliffCheckTargetDirSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b88cu, 0x1048b888u, 0x100dc254u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b880u, 0x1048b884u, 0x100dc244u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dc234u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dc224u>>(type);
}

BOTW_EXPORT(0x0254aa00, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0254a2acu>);
BOTW_EXPORT(0x0254b234, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0254b270, &aiPostLeave);
BOTW_EXPORT(0x0254b27c, &CliffCheckTargetDirSelect::isChangeable);
BOTW_EXPORT(0x0254b2b8, &CliffCheckTargetDirSelect::isFailed);
BOTW_EXPORT(0x0254b2f4, &CliffCheckTargetDirSelect::isFinished);
BOTW_EXPORT(0x0254b330, &CliffCheckTargetDirSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
