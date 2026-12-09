#include "Game/Actor/AI/aiSoundTriggerTag.h"

namespace uking::ai {

bool SoundTriggerTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049024cu, 0x10492960u, 0x1029d650u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1029d640u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029d630u>>(type);
}

BOTW_EXPORT(0x03276b98, &aiHandlePendingChildChange);
BOTW_EXPORT(0x03276bd4, &aiPostLeave);
BOTW_EXPORT(0x03276be0, &SoundTriggerTag::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03276c9c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
