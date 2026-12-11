#include "Game/Actor/AI/aiAddCarried.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"

namespace uking::ai {

bool AddCarried::updateForPreDelete() { return callSubobject<0x38u, 0x02b1b9f0u, bool>(this); }

bool AddCarried::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x024be03cu, this, heap); }

void AddCarried::leave_() { botw::abi::call<void>(0x024be9c8u, this); }

bool AddCarried::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b15cu, 0x1048b160u, 0x100c6aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b154u, 0x1048b158u, 0x100c6a90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c6a80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c6a70u>>(type);
}

void AddCarried::loadParams_() { botw::abi::call<void>(0x024beb4cu, this); }

BOTW_EXPORT(0x024bdc64, &AddCarried::init_);
BOTW_EXPORT(0x024bdc6c, &AddCarried::leave_);
BOTW_EXPORT(0x024bdd88, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024bddc4, &aiPostLeave);
BOTW_EXPORT(0x024bdde8, &AddCarried::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024bdc70, &AddCarried::loadParams_);

BOTW_EXPORT(0x024bddd0, &AddCarried::updateForPreDelete);

} // namespace uking::ai
