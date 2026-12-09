#include "Game/Actor/AI/aiCliffCheckToTargetPosDirSelect.h"

namespace uking::ai {

bool CliffCheckToTargetPosDirSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool CliffCheckToTargetPosDirSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool CliffCheckToTargetPosDirSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool CliffCheckToTargetPosDirSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b894u, 0x1048b890u, 0x100dc3d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b880u, 0x1048b884u, 0x100dc3c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dc3b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dc3a8u>>(type);
}

void CliffCheckToTargetPosDirSelect::loadParams_() { botw::abi::call<void>(0x0254a670u, this); }

BOTW_EXPORT(0x0254b490, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0254a2acu>);
BOTW_EXPORT(0x0254b6b0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0254b6ec, &aiPostLeave);
BOTW_EXPORT(0x0254b6f8, &CliffCheckToTargetPosDirSelect::isChangeable);
BOTW_EXPORT(0x0254b734, &CliffCheckToTargetPosDirSelect::isFailed);
BOTW_EXPORT(0x0254b770, &CliffCheckToTargetPosDirSelect::isFinished);
BOTW_EXPORT(0x0254b7ac, &CliffCheckToTargetPosDirSelect::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0254b4f8, &CliffCheckToTargetPosDirSelect::loadParams_);

} // namespace uking::ai
