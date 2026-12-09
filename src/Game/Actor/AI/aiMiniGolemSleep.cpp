#include "Game/Actor/AI/aiMiniGolemSleep.h"

namespace uking::ai {

bool MiniGolemSleep::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028e7fd8u, this, heap);
}

bool MiniGolemSleep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc9cu, 0x1048cca0u, 0x10128c84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c218u, 0x1048c21cu, 0x10128c44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10128c34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10128c24u>>(type);
}

BOTW_EXPORT(0x027694c8, &MiniGolemSleep::init_);
BOTW_EXPORT(0x02769a7c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02769ab8, &aiPostLeave);
BOTW_EXPORT(0x02769c20, &MiniGolemSleep::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
