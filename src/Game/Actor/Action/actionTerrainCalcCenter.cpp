// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTerrainCalcCenter.h"

namespace uking::action {

void TerrainCalcCenter::loadParams_() {
    getDynamicParam(&mlevel_d, "level");
    getDynamicParam(&mtype_d, "type");
    getDynamicParam(&mmeshReso_d, "meshReso");
    getDynamicParam(&mpos_d, "pos");
}

bool TerrainCalcCenter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490138u, 0x10492938u, 0x1029ba7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029ba6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029ba5cu>>(type);
}

BOTW_EXPORT(0x0326d5ac, &TerrainCalcCenter::loadParams_);

BOTW_EXPORT(0x0326e5a0, &TerrainCalcCenter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
