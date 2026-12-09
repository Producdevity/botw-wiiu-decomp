#include "Game/Actor/AI/aiDgnObj_DLC_CW_WithEntityBody00.h"

namespace uking::ai {

bool DgnObj_DLC_CW_WithEntityBody00::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b9d8u, 0x1048b9dcu, 0x100e0090u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b9a0u, 0x1048b9a4u, 0x100e0080u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e0070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e0060u>>(type);
}

void DgnObj_DLC_CW_WithEntityBody00::loadParams_() { botw::abi::call<void>(0x02560414u, this); }

BOTW_EXPORT(0x02561894, &DgnObj_DLC_CW_WithEntityBody00::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025619dc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02561a18, &aiPostLeave);
BOTW_EXPORT(0x02561850, &DgnObj_DLC_CW_WithEntityBody00::loadParams_);

} // namespace uking::ai
