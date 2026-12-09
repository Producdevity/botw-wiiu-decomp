#include "Game/Actor/AI/aiRitoHeroSoulGiftRoot.h"

namespace uking::ai {

bool RitoHeroSoulGiftRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026a7f90u, this, heap);
}

void RitoHeroSoulGiftRoot::leave_() { botw::abi::call<void>(0x026a82acu, this); }

bool RitoHeroSoulGiftRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7e0u, 0x1048d7e4u, 0x1014b394u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c1b0u, 0x1048c1b4u, 0x1014b374u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014b364u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014b354u>>(type);
}

BOTW_EXPORT(0x028754b8, &RitoHeroSoulGiftRoot::init_);
BOTW_EXPORT(0x02875818, &RitoHeroSoulGiftRoot::leave_);
BOTW_EXPORT(0x02875cec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02875d28, &aiPostLeave);
BOTW_EXPORT(0x02875d34, &RitoHeroSoulGiftRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
