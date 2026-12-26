#include "Game/Actor/AI/aiDungeonRotateTagCont.h"

namespace uking::ai {

void DungeonRotateTagCont::leave_() { botw::abi::call<void>(0x0258a710u, this); }

bool DungeonRotateTagCont::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bba0u, 0x1048bba4u, 0x100e6540u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bb98u, 0x1048bb9cu, 0x100e6530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e6520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e6510u>>(type);
}

bool DungeonRotateTagCont::init_(sead::Heap* heap) {
    constexpr u32 kDungeonRotateTagInOrderInit = 0x0258a510u;
    if (!botw::abi::call<bool>(kDungeonRotateTagInOrderInit, this, heap))
        return false;
    *mIsContinueRotateOrMove_a = false;
    return true;
}

BOTW_EXPORT(0x0258a104, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0258a238, &DungeonRotateTagCont::leave_);
BOTW_EXPORT(0x0258a31c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0258a358, &aiPostLeave);
BOTW_EXPORT(0x0258a364, &DungeonRotateTagCont::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0258a098, (&constructAiZero<DungeonRotateTagCont, 0x0258a4a0u, 0x100e6570u, 0x4u>));
BOTW_EXPORT(0x0258a158, &DungeonRotateTagCont::init_);

} // namespace uking::ai
