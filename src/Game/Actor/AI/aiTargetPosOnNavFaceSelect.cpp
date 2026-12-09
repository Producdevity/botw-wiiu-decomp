#include "Game/Actor/AI/aiTargetPosOnNavFaceSelect.h"

namespace uking::ai {

bool TargetPosOnNavFaceSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df6cu, 0x1048df70u, 0x10168bc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10168bb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10168ba8u>>(type);
}

bool TargetPosOnNavFaceSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetPosOnNavFaceSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0292dc14, (&constructAiZero<TargetPosOnNavFaceSelect, kAiCtor, 0x10168c44u>));
BOTW_EXPORT(0x0292dc84, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0292e5ac, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0292e5e8, &aiPostLeave);
BOTW_EXPORT(0x0292e5f4, &TargetPosOnNavFaceSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0292e6b0, &TargetPosOnNavFaceSelect::isFinished);
BOTW_EXPORT(0x0292e6ec, &TargetPosOnNavFaceSelect::isFailed);

} // namespace uking::ai
