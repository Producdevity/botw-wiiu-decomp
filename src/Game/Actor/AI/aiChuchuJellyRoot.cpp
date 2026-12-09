#include "Game/Actor/AI/aiChuchuJellyRoot.h"

namespace uking::ai {

bool ChuchuJellyRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026dc570u, this, heap);
}

void ChuchuJellyRoot::leave_() { botw::abi::call<void>(0x026dc8d4u, this); }

bool ChuchuJellyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b820u, 0x1048b824u, 0x100dac64u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b214u, 0x1048b218u, 0x100dac54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dac44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dac34u>>(type);
}

void ChuchuJellyRoot::loadParams_() { botw::abi::call<void>(0x026dc8d8u, this); }

BOTW_EXPORT(0x02543548, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026dc51cu>);
BOTW_EXPORT(0x0254359c, &ChuchuJellyRoot::init_);
BOTW_EXPORT(0x025437dc, &ChuchuJellyRoot::leave_);
BOTW_EXPORT(0x02543884, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025438c0, &aiPostLeave);
BOTW_EXPORT(0x025438cc, &ChuchuJellyRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x025437e0, &ChuchuJellyRoot::loadParams_);

} // namespace uking::ai
