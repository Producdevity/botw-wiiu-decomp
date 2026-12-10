// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTerrainHideCenter.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool TerrainHideCenter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049013cu, 0x1049293cu, 0x1029bdc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029bdb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029bda0u>>(type);
}

bool TerrainHideCenter::init_(sead::Heap* heap) {
    (void)heap;
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
    return true;
}

void TerrainHideCenter::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    if (val_1 == 0) {
        return;
    }
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
    botw::abi::tail_call<void>(0x0326e730u, this, 1u, 1u, 1u, 1u);
}

BOTW_EXPORT(0x0326ea10, &TerrainHideCenter::init_);
BOTW_EXPORT(0x0326eef4, &TerrainHideCenter::leave_);
BOTW_EXPORT(0x0326f000, &TerrainHideCenter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
