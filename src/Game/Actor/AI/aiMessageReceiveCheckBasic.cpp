#include "Game/Actor/AI/aiMessageReceiveCheckBasic.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool MessageReceiveCheckBasic::handleMessage_(const ksys::Message& message) {
    if (msgType(message) == 0x08000004u) {
        mStatePad[0] = 1u;
        return true;
    }
    return false;
}

bool MessageReceiveCheckBasic::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc30u, 0x1048cc34u, 0x101273f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101273e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101273d0u>>(type);
}

BOTW_EXPORT(0x02761d84, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02761f94, &MessageReceiveCheckBasic::handleMessage_);
BOTW_EXPORT(0x02762120, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0276215c, &aiPostLeave);
BOTW_EXPORT(0x02762168, &MessageReceiveCheckBasic::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
