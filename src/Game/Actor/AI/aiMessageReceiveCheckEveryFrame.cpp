#include "Game/Actor/AI/aiMessageReceiveCheckEveryFrame.h"

namespace uking::ai {

bool MessageReceiveCheckEveryFrame::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02761dd8u, this, heap);
}

void MessageReceiveCheckEveryFrame::leave_() { botw::abi::call<void>(0x02761f8cu, this); }

bool MessageReceiveCheckEveryFrame::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc40u, 0x1048cc44u, 0x10127580u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cc30u, 0x1048cc34u, 0x10127570u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10127560u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10127550u>>(type);
}

BOTW_EXPORT(0x02762290, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02761d84u>);
BOTW_EXPORT(0x027622e4, &MessageReceiveCheckEveryFrame::init_);
BOTW_EXPORT(0x0276232c, &MessageReceiveCheckEveryFrame::leave_);
BOTW_EXPORT(0x027624c0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027624fc, &aiPostLeave);
BOTW_EXPORT(0x02762508, &MessageReceiveCheckEveryFrame::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
