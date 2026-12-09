#include "Game/Actor/AI/aiCliffCheckSelect.h"

namespace uking::ai {

bool CliffCheckSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b880u, 0x1048b884u, 0x100dc088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dc078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dc068u>>(type);
}

bool CliffCheckSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool CliffCheckSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool CliffCheckSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

BOTW_EXPORT(0x0254a220, (&constructAiZero<CliffCheckSelect, kAiCtor, 0x100dc10cu>));
BOTW_EXPORT(0x0254a2ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0254a7dc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0254a818, &aiPostLeave);
BOTW_EXPORT(0x0254a824, &CliffCheckSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0254a8e0, &CliffCheckSelect::isChangeable);
BOTW_EXPORT(0x0254a91c, &CliffCheckSelect::isFailed);
BOTW_EXPORT(0x0254a958, &CliffCheckSelect::isFinished);

} // namespace uking::ai
