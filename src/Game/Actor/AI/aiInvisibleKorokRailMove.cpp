#include "Game/Actor/AI/aiInvisibleKorokRailMove.h"

namespace uking::ai {

bool InvisibleKorokRailMove::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026ee374u, this, heap);
}

bool InvisibleKorokRailMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c718u, 0x1048c71cu, 0x10114870u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c710u, 0x1048c714u, 0x10114860u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10114850u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10114840u>>(type);
}

void InvisibleKorokRailMove::loadParams_() { botw::abi::call<void>(0x026ef164u, this); }

BOTW_EXPORT(0x026d7ab4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026ee320u>);
BOTW_EXPORT(0x026d7b08, &InvisibleKorokRailMove::init_);
BOTW_EXPORT(0x026d7d1c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026d7d58, &aiPostLeave);
BOTW_EXPORT(0x026d7d6c, &InvisibleKorokRailMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026d7c8c, &InvisibleKorokRailMove::loadParams_);

} // namespace uking::ai
