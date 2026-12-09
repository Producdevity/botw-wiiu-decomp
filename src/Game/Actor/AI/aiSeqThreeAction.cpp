#include "Game/Actor/AI/aiSeqThreeAction.h"

namespace uking::ai {

bool SeqThreeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d958u, 0x1048d95cu, 0x10150b3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10150b2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10150b1cu>>(type);
}

BOTW_EXPORT(0x028963d4, (&constructAiZero<SeqThreeAction, kAiCtor, 0x10150bd4u>));
BOTW_EXPORT(0x02896460, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02896954, &aiPostLeave);
BOTW_EXPORT(0x02896960, &SeqThreeAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
