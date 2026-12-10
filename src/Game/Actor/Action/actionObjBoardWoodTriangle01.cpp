// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionObjBoardWoodTriangle01.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ObjBoardWoodTriangle01::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489efcu, 0x10489f00u, 0x10088cf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10088cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10088cb0u>>(type);
}

bool ObjBoardWoodTriangle01::init_(sead::Heap* heap) {
    (void)heap;
    u16 val_1 = detail::readField<u16>(detail::ptrOf(mActor), 0x4a6);
    detail::writeField<u16>(detail::ptrOf(mActor), 0x4a6, static_cast<u16>((val_1 | 2u)));
    return true;
}

void ObjBoardWoodTriangle01::leave_() {
    void* obj_1 = botw::abi::call<void*>(0x02c19628u, this);
    detail::vcallAt<void>(obj_1, 0x4, 0x1c);
    u32 val_2 = detail::readField<u32>(obj_1, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037a7f44u, detail::ptrOf(mActor), val_2,
                                     detail::globalPtr(0x10088e24u));
    if (res_3 == 0) {
        return;
    }
    botw::abi::call<void>(0x03485f68u, res_3);
}

BOTW_EXPORT(0x0233d270, &ObjBoardWoodTriangle01::init_);
BOTW_EXPORT(0x0233e330, &ObjBoardWoodTriangle01::leave_);
BOTW_EXPORT(0x0233e750, &ObjBoardWoodTriangle01::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
