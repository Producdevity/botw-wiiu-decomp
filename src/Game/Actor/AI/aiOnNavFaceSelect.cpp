#include "Game/Actor/AI/aiOnNavFaceSelect.h"

namespace uking::ai {

bool OnNavFaceSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool OnNavFaceSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf94u, 0x1048cf98u, 0x10135c90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10135c80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10135c70u>>(type);
}

BOTW_EXPORT(0x027e4064, (&constructAiZero<OnNavFaceSelect, kAiCtor, 0x10135ce0u>));
BOTW_EXPORT(0x027e40c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e41e0, &OnNavFaceSelect::isFinished);
BOTW_EXPORT(0x027e4308, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e4344, &aiPostLeave);
BOTW_EXPORT(0x027e4350, &OnNavFaceSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
