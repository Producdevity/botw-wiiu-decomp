#include "Game/Actor/AI/aiWaterSurface.h"

namespace uking::ai {

bool WaterSurface::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0296cae4u, this, heap);
}

bool WaterSurface::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e21cu, 0x1048e220u, 0x10170394u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048e214u, 0x1048e218u, 0x10170384u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10170374u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10170364u>>(type);
}

BOTW_EXPORT(0x0296b9e8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0296ca6cu>);
BOTW_EXPORT(0x0296ba3c, &WaterSurface::init_);
BOTW_EXPORT(0x0296c3b0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0296c3ec, &aiPostLeave);
BOTW_EXPORT(0x0296c3f8, &WaterSurface::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
