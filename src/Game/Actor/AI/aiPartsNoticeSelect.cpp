#include "Game/Actor/AI/aiPartsNoticeSelect.h"

namespace uking::ai {

bool PartsNoticeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cfd4u, 0x1048cfd8u, 0x10136440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10136430u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10136420u>>(type);
}

bool PartsNoticeSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool PartsNoticeSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x027e5df4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e63f0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e642c, &aiPostLeave);
BOTW_EXPORT(0x027e6438, &PartsNoticeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027e64f4, &PartsNoticeSelect::isFinished);
BOTW_EXPORT(0x027e6530, &PartsNoticeSelect::isFailed);

} // namespace uking::ai
