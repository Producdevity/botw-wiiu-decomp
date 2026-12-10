// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetMaterialVisible.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SetMaterialVisible::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a524u, 0x1048a528u, 0x1009bc48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009bc38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009bc28u>>(type);
}

bool SetMaterialVisible::init_(sead::Heap* heap) { return true; }

void SetMaterialVisible::loadParams_() {
    getStaticParam(&mIsVisible_s, "IsVisible");
    getDynamicParam(&mMaterialName_d, "MaterialName");
}

bool SetMaterialVisible::oneShot_() {
    if (detail::ptrOf(mActor) == nullptr) {
        return false;
    }
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x330);
    if (val_1 == 0) {
        return false;
    }
    u32 res_2 = botw::abi::call<u32>(0x039860ecu, val_1, &mMaterialName_d);
    if ((static_cast<s32>(res_2) >> 0x10) == -1) {
        return false;
    }
    if (static_cast<s32>(static_cast<s16>(res_2)) == -1) {
        return false;
    }
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x1c);
    u8 val_4 = detail::readField<u8>(detail::ptrOf(mIsVisible_s), 0x0);
    if (static_cast<u32>((static_cast<s32>(res_2) >> 0x10)) >= val_3) {
        auto* gval_5 = detail::readGlobalPtr(0x00000000u);
        detail::vcallAt<void>(gval_5, 0x74, 0x1b4, static_cast<s32>(static_cast<s16>(res_2)),
                              val_4);
        return true;
    }
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_1), 0x24);
    u32 val_7 = detail::readField<u32>(detail::globalPtr(((static_cast<s32>(res_2) >> 0x10) << 2u)),
                                       static_cast<s32>(val_6));
    void* ptr_8 = detail::readPtr(detail::globalPtr(val_7), 0x0);
    detail::vcallAt<void>(ptr_8, 0x74, 0x1b4, static_cast<s32>(static_cast<s16>(res_2)), val_4,
                          ((static_cast<s32>(res_2) >> 0x10) << 2u));
    return true;
}

BOTW_EXPORT(0x023a7580, &SetMaterialVisible::oneShot_);
BOTW_EXPORT(0x023a7a78, &SetMaterialVisible::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023a752c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a7650, &SetMaterialVisible::init_);
BOTW_EXPORT(0x023a7658, &SetMaterialVisible::loadParams_);

} // namespace uking::action
