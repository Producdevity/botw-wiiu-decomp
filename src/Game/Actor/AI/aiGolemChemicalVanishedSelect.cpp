#include "Game/Actor/AI/aiGolemChemicalVanishedSelect.h"

namespace uking::ai {

bool GolemChemicalVanishedSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c240u, 0x1048c244u, 0x10101c4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10101c3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10101c2cu>>(type);
}

bool GolemChemicalVanishedSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool GolemChemicalVanishedSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x026598ac, (&constructAiZero<GolemChemicalVanishedSelect, kAiCtor, 0x10101ca8u>));
BOTW_EXPORT(0x02659918, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02659b10, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02659b4c, &aiPostLeave);
BOTW_EXPORT(0x02659b58, &GolemChemicalVanishedSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02659c14, &GolemChemicalVanishedSelect::isFinished);
BOTW_EXPORT(0x02659c50, &GolemChemicalVanishedSelect::isFailed);

} // namespace uking::ai
