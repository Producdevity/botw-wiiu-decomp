// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCreateEpona.h"

namespace uking::action {

bool CreateEpona::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d58u, 0x10487d5cu, 0x1002ddc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002dd38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002dd28u>>(type);
}

bool CreateEpona::init_(sead::Heap* heap) { return true; }

void CreateEpona::loadParams_() {
    getStaticParam(&mAreaSearchCharacterRadius_s, "AreaSearchCharacterRadius");
    getStaticParam(&mAreaThreshold_s, "AreaThreshold");
    getStaticParam(&mAreaSearchRadius_s, "AreaSearchRadius");
    getStaticParam(&mCreateStartRate_s, "CreateStartRate");
}

BOTW_EXPORT(0x0214cddc, &CreateEpona::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0214c008, &CreateEpona::init_);
BOTW_EXPORT(0x0214c99c, &CreateEpona::loadParams_);

} // namespace uking::action
