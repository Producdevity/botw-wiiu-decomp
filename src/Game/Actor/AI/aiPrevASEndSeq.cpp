#include "Game/Actor/AI/aiPrevASEndSeq.h"

namespace uking::ai {

bool PrevASEndSeq::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d060u, 0x1048d064u, 0x101378b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101378a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10137898u>>(type);
}

BOTW_EXPORT(0x027eaef8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027eb254, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027eb290, &aiPostLeave);
BOTW_EXPORT(0x027eb29c, &PrevASEndSeq::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
