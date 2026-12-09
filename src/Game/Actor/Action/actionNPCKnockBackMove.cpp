// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCKnockBackMove.h"

namespace uking::action {

void NPCKnockBackMove::loadParams_() {
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mMoveDir_d, "MoveDir");
}

bool NPCKnockBackMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d4cu, 0x10489d48u, 0x100840b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100840a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10084094u>>(type);
}

BOTW_EXPORT(0x02318730, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02318ba8, &NPCKnockBackMove::loadParams_);
BOTW_EXPORT(0x02319000, &NPCKnockBackMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
