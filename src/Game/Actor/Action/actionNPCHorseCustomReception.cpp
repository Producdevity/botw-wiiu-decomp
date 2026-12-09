// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCHorseCustomReception.h"

namespace uking::action {

bool NPCHorseCustomReception::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d08u, 0x10489d0cu, 0x10083608u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100835f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100835e8u>>(type);
}

bool NPCHorseCustomReception::init_(sead::Heap* heap) { return true; }

void NPCHorseCustomReception::loadParams_() {
    getDynamicParam(&mCustomItemType_d, "CustomItemType");
}

BOTW_EXPORT(0x02316394, &NPCHorseCustomReception::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02315a24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02315a78, &NPCHorseCustomReception::init_);
BOTW_EXPORT(0x02315a80, &NPCHorseCustomReception::loadParams_);

} // namespace uking::action
