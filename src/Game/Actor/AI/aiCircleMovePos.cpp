#include "Game/Actor/AI/aiCircleMovePos.h"

namespace uking::ai {

bool CircleMovePos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025460e8u, this, heap);
}

void CircleMovePos::leave_() { botw::abi::call<void>(0x0254720cu, this); }

bool CircleMovePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b870u, 0x1048b874u, 0x100dbd90u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b854u, 0x1048b850u, 0x100dbd80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dbd70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dbd60u>>(type);
}

void CircleMovePos::loadParams_() {
    botw::abi::call<void>(0x02547210u, this);
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

BOTW_EXPORT(0x02549748, &CircleMovePos::loadParams_);
BOTW_EXPORT(0x025496e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02546094u>);
BOTW_EXPORT(0x02549738, &CircleMovePos::init_);
BOTW_EXPORT(0x02549744, &CircleMovePos::leave_);
BOTW_EXPORT(0x02549afc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02549b38, &aiPostLeave);
BOTW_EXPORT(0x02549b50, &CircleMovePos::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
