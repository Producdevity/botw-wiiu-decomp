#include "Game/Actor/AI/aiMessageReceiveCheck.h"

namespace uking::ai {

bool MessageReceiveCheck::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02761dd8u, this, heap);
}

void MessageReceiveCheck::leave_() { botw::abi::call<void>(0x02761f8cu, this); }

bool MessageReceiveCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc38u, 0x1048cc3cu, 0x10127268u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cc30u, 0x1048cc34u, 0x10127208u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101271f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101271e8u>>(type);
}

BOTW_EXPORT(0x027617cc, &MessageReceiveCheck::init_);
BOTW_EXPORT(0x027618cc, &MessageReceiveCheck::leave_);
BOTW_EXPORT(0x02761a54, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02761bb0, &aiPostLeave);
BOTW_EXPORT(0x02761bbc, &MessageReceiveCheck::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
