#include "Game/Actor/AI/aiRemainsWaterRoot.h"

namespace uking::ai {

bool RemainsWaterRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02862e28u, this, heap);
}

bool RemainsWaterRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d788u, 0x1048d78cu, 0x10149ac8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d718u, 0x1048d71cu, 0x10149ab8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10149aa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10149a98u>>(type);
}

BOTW_EXPORT(0x0286b4a8, &RemainsWaterRoot::init_);
BOTW_EXPORT(0x0286bbb0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0286bbec, &aiPostLeave);
BOTW_EXPORT(0x0286bbf8, &RemainsWaterRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
