// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMamonoShopStand.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool MamonoShopStand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a44u, 0x10489a40u, 0x1007bcb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007bca8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007bc98u>>(type);
}

bool MamonoShopStand::init_(sead::Heap* heap) {
    (void)heap;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x330);
    botw::abi::call<void>(0x0398749cu, val_1, detail::fieldPtr(this, 0x10));
    return true;
}

BOTW_EXPORT(0x022f3c9c, &MamonoShopStand::init_);
BOTW_EXPORT(0x022f3c48, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022f4518, &MamonoShopStand::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
