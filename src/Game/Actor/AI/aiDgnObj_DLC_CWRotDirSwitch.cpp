#include "Game/Actor/AI/aiDgnObj_DLC_CWRotDirSwitch.h"

namespace uking::ai {

bool DgnObj_DLC_CWRotDirSwitch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b9b0u, 0x1048b9b4u, 0x100dfe34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dfe24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dfe14u>>(type);
}

BOTW_EXPORT(0x02561000, (&constructAiZero<DgnObj_DLC_CWRotDirSwitch, kAiCtor, 0x100dfe58u>));
BOTW_EXPORT(0x02561064, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02561254, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02561290, &aiPostLeave);
BOTW_EXPORT(0x0256129c, &DgnObj_DLC_CWRotDirSwitch::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
