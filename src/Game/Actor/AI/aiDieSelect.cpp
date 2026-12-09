#include "Game/Actor/AI/aiDieSelect.h"

namespace uking::ai {

bool DieSelect::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b804u, 0x1048b808u, 0x100e0834u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e0824u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e0814u>>(type);
}

BOTW_EXPORT(0x025633dc, (&constructAiZero<DieSelect, kAiCtor, 0x100e089cu>));
BOTW_EXPORT(0x02563440, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02563954, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02563990, &aiPostLeave);
BOTW_EXPORT(0x0256399c, &DieSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
