#include "Game/Actor/AI/aiMiniGolemLifted.h"

namespace uking::ai {

bool MiniGolemLifted::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025b7ae0u, this, heap);
}

bool MiniGolemLifted::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc80u, 0x1048cc84u, 0x10128658u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bd38u, 0x1048bd34u, 0x10128648u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10128610u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10128600u>>(type);
}

BOTW_EXPORT(0x02768090, &MiniGolemLifted::init_);
BOTW_EXPORT(0x027684b0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027684ec, &aiPostLeave);
BOTW_EXPORT(0x027685a0, &MiniGolemLifted::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
