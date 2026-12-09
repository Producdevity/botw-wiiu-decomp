#include "Game/Actor/AI/aiForbidDoubleNoticeSelect.h"

namespace uking::ai {

bool ForbidDoubleNoticeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bfe4u, 0x1048bfe8u, 0x100f84b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f84a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f8498u>>(type);
}

bool ForbidDoubleNoticeSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool ForbidDoubleNoticeSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0261ce5c, (&constructAiZero<ForbidDoubleNoticeSelect, kAiCtor, 0x100f852cu>));
BOTW_EXPORT(0x0261cec0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0261d25c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0261d298, &aiPostLeave);
BOTW_EXPORT(0x0261d2a4, &ForbidDoubleNoticeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0261d360, &ForbidDoubleNoticeSelect::isFinished);
BOTW_EXPORT(0x0261d39c, &ForbidDoubleNoticeSelect::isFailed);

} // namespace uking::ai
