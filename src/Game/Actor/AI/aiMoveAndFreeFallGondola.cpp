#include "Game/Actor/AI/aiMoveAndFreeFallGondola.h"

namespace uking::ai {

bool MoveAndFreeFallGondola::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02510960u, this, heap);
}

void MoveAndFreeFallGondola::leave_() { botw::abi::call<void>(0x025117b8u, this); }

bool MoveAndFreeFallGondola::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e80u, 0x10486e84u, 0x1012a04cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486e8cu, 0x10486e90u, 0x1012a014u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012a004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10129ff4u>>(type);
}

BOTW_EXPORT(0x02772f00, &MoveAndFreeFallGondola::init_);
BOTW_EXPORT(0x0277303c, &MoveAndFreeFallGondola::leave_);
BOTW_EXPORT(0x02773a04, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02773a40, &aiPostLeave);
BOTW_EXPORT(0x02773a4c, &MoveAndFreeFallGondola::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
