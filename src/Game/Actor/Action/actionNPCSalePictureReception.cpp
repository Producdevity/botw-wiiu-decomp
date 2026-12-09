// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCSalePictureReception.h"

namespace uking::action {

void NPCSalePictureReception::loadParams_() { getDynamicParam(&mTableName_d, "TableName"); }

bool NPCSalePictureReception::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489de8u, 0x10489decu, 0x100858a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085890u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085880u>>(type);
}

BOTW_EXPORT(0x0231fa5c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231fde0, &NPCSalePictureReception::loadParams_);
BOTW_EXPORT(0x023203c8, &NPCSalePictureReception::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
