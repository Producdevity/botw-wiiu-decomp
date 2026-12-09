#include "Game/Actor/AI/aiGanonRecognizeRoot.h"

namespace uking::ai {

bool GanonRecognizeRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c168u, 0x1048c16cu, 0x100fea0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fe9fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fe9ecu>>(type);
}

BOTW_EXPORT(0x02645378, (&constructAiZero<GanonRecognizeRoot, kAiCtor, 0x100fea3cu>));
BOTW_EXPORT(0x026453dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02645594, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026455d0, &aiPostLeave);
BOTW_EXPORT(0x026455dc, &GanonRecognizeRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
