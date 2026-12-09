#include "Game/Actor/AI/aiSunAI.h"

namespace uking::ai {

bool SunAI::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd04u, 0x1048dd08u, 0x10160990u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10160980u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10160970u>>(type);
}

BOTW_EXPORT(0x02906784, (&constructAiZero<SunAI, kAiCtor, 0x101609b0u>));
BOTW_EXPORT(0x029068f8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02906934, &aiPostLeave);
BOTW_EXPORT(0x02906940, &SunAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029069fc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
