// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTerrainCalcCenter.h"

#include "Game/Actor/Action/actionCommon.h"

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

bool TerrainCalcCenter::init_(sead::Heap* heap) {
    (void)heap;
    u32 val_1 = detail::readField<u32>(this, 0x20);
    detail::writeField<u32>(this, 0x20, static_cast<u32>(((val_1 | 4u) & 0xfffffffdu)));
    return true;
}

void TerrainCalcCenter::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* gval_1 = detail::readGlobalPtr(0x1047aff0u);
    if (gval_1 == nullptr) {
        botw::abi::call<void>(0x03417cc4u, nullptr);
        u32 val_2 = detail::readField<u32>(this, 0x20);
        detail::writeField<u32>(this, 0x20, static_cast<u32>((val_2 | 1u)));
        return;
    } else {
        u32 val_3 = detail::readField<u32>(gval_1, 0x1c);
        if (static_cast<s32>(val_3) == 1) {
            return;
        }
        botw::abi::call<void>(0x03417cc4u, nullptr);
        u32 val_4 = detail::readField<u32>(this, 0x20);
        detail::writeField<u32>(this, 0x20, static_cast<u32>((val_4 | 1u)));
        return;
    }
}

void TerrainCalcCenter::leave_() {
    u32 val_1 = detail::readField<u32>(this, 0x20);
    if ((val_1 & 1u) == 0u) {
        return;
    }
    botw::abi::tail_call<void>(0x0326d28cu, this);
}

BOTW_EXPORT(0x0326d360, &TerrainCalcCenter::init_);
BOTW_EXPORT(0x0326d378, &TerrainCalcCenter::enter_);
BOTW_EXPORT(0x0326d59c, &TerrainCalcCenter::leave_);
BOTW_EXPORT(0x0326d5ac, &TerrainCalcCenter::loadParams_);

BOTW_EXPORT(0x0326e5a0, &TerrainCalcCenter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
