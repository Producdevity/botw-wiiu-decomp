#include "Game/Actor/AI/aiUnderWaterDepthSelect.h"

namespace uking::ai {

bool UnderWaterDepthSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e118u, 0x1048e11cu, 0x1016d034u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016d024u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016d014u>>(type);
}

bool UnderWaterDepthSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool UnderWaterDepthSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool UnderWaterDepthSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x0294afbc, (&constructAiZero<UnderWaterDepthSelect, kAiCtor, 0x1016d098u>));
BOTW_EXPORT(0x0294b048, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0294b41c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0294b458, &aiPostLeave);
BOTW_EXPORT(0x0294b464, &UnderWaterDepthSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0294b520, &UnderWaterDepthSelect::isFailed);
BOTW_EXPORT(0x0294b55c, &UnderWaterDepthSelect::isFinished);
BOTW_EXPORT(0x0294b598, &UnderWaterDepthSelect::isChangeable);

} // namespace uking::ai
