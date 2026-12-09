#include "Game/Actor/AI/aiCameraEditRoot.h"

namespace uking::ai {

bool CameraEditRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490168u, 0x10490640u, 0x101bd6c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101bd6b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101bd6a4u>>(type);
}

BOTW_EXPORT(0x02bfb5ec, (&constructAiZero<CameraEditRoot, kAiCtor, 0x101bd768u>));
BOTW_EXPORT(0x02bfb950, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02bfb98c, &aiPostLeave);
BOTW_EXPORT(0x02bfbb68, &CameraEditRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02bfbc24, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
