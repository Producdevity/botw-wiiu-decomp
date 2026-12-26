#include "Game/Actor/AI/aiSeqCloseDistTwoAction.h"

namespace uking::ai {

bool SeqCloseDistTwoAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d914u, 0x1048d910u, 0x1014f254u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1b4u, 0x1048b1b8u, 0x1014f244u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014f234u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014f224u>>(type);
}

bool SeqCloseDistTwoAction::isChangeable() const { return SeqTwoAction::isChangeable(); }

BOTW_EXPORT(0x0288f12c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0288f7f8, &aiPostLeave);
BOTW_EXPORT(0x0288f900, &SeqCloseDistTwoAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0288f804, &SeqCloseDistTwoAction::isChangeable);

} // namespace uking::ai
