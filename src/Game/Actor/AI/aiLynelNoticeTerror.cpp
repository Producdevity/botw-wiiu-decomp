#include "Game/Actor/AI/aiLynelNoticeTerror.h"

namespace uking::ai {

bool LynelNoticeTerror::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025d18dcu, this, heap);
}

void LynelNoticeTerror::leave_() { botw::abi::call<void>(0x025d2814u, this); }

bool LynelNoticeTerror::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cb24u, 0x1048cb28u, 0x101231b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bd84u, 0x1048bd88u, 0x10123198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10123188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10123178u>>(type);
}

void LynelNoticeTerror::loadParams_() { botw::abi::call<void>(0x025d2818u, this); }

BOTW_EXPORT(0x02748ebc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025d176cu>);
BOTW_EXPORT(0x02748f10, &LynelNoticeTerror::init_);
BOTW_EXPORT(0x02748f1c, &LynelNoticeTerror::leave_);
BOTW_EXPORT(0x02749130, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0274916c, &aiPostLeave);
BOTW_EXPORT(0x02749178, &LynelNoticeTerror::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02748f20, &LynelNoticeTerror::loadParams_);

} // namespace uking::ai
