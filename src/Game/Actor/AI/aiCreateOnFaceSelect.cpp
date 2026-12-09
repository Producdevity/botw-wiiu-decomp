#include "Game/Actor/AI/aiCreateOnFaceSelect.h"

namespace uking::ai {

bool CreateOnFaceSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b908u, 0x1048b90cu, 0x100de628u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100de618u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100de608u>>(type);
}

bool CreateOnFaceSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool CreateOnFaceSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0255a0b4, (&constructAiZero<CreateOnFaceSelect, kAiCtor, 0x100de668u>));
BOTW_EXPORT(0x0255a120, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0255a260, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0255a29c, &aiPostLeave);
BOTW_EXPORT(0x0255a2a8, &CreateOnFaceSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0255a364, &CreateOnFaceSelect::isFinished);

BOTW_EXPORT(0x0255a3a0, &CreateOnFaceSelect::isFailed);

} // namespace uking::ai
