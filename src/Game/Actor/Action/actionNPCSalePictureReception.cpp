// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCSalePictureReception.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void NPCSalePictureReception::loadParams_() { getDynamicParam(&mTableName_d, "TableName"); }

bool NPCSalePictureReception::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489de8u, 0x10489decu, 0x100858a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085890u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085880u>>(type);
}

void NPCSalePictureReception::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02e1aa0cu, nullptr, 0u);
    u32 res_1 = botw::abi::call<u32>(0x03075d04u);
    if (res_1 != 0) {
        botw::abi::call<void>(0x03075c08u, res_1);
        return;
    } else {
        detail::writeField<u8>(this, 0x18, static_cast<u8>(0u));
        auto* gval_2 = detail::readGlobalPtr(0x104868f4u);
        if (gval_2 != nullptr) {
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_3 == 0) {
                return;
            }
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            if (detail::fieldPtr(detail::ptrOf(mActor), 0xafc) == nullptr) {
                return;
            }
            void* ptr_4 = detail::readPtr(detail::ptrOf(mActor), 0x39c);
            u32 val_5 = detail::readField<u32>(ptr_4, 0xb0);
            u32 res_6 = botw::abi::call<u32>(
                0x02e4ae9cu, detail::fieldPtr(detail::ptrOf(mActor), 0xafc), val_5,
                detail::fieldPtr(detail::ptrOf(mActor), 0x4), &mTableName_d, 0u);
            if (res_6 == 0) {
                detail::writeField<u32>(this, 0x1c, static_cast<u32>(0u));
                botw::abi::call<void>(0x03075facu, detail::fieldPtr(detail::ptrOf(mActor), 0xafc));
                return;
            }
            detail::writeField<u8>(this, 0x18, static_cast<u8>(1u));
            detail::writeField<u32>(this, 0x1c, static_cast<u32>(0u));
            botw::abi::call<void>(0x03075facu, detail::fieldPtr(detail::ptrOf(mActor), 0xafc));
            return;
        } else {
            detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x100858d0u));
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 res_7 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_7 == 0) {
                return;
            }
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            if (detail::fieldPtr(detail::ptrOf(mActor), 0xafc) == nullptr) {
                return;
            }
            void* ptr_8 = detail::readPtr(detail::ptrOf(mActor), 0x39c);
            u32 val_9 = detail::readField<u32>(ptr_8, 0xb0);
            u32 res_10 = botw::abi::call<u32>(
                0x02e4ae9cu, detail::fieldPtr(detail::ptrOf(mActor), 0xafc), val_9,
                detail::fieldPtr(detail::ptrOf(mActor), 0x4), &mTableName_d, 0u);
            if (res_10 == 0) {
                detail::writeField<u32>(this, 0x1c, static_cast<u32>(0u));
                botw::abi::call<void>(0x03075facu, detail::fieldPtr(detail::ptrOf(mActor), 0xafc));
                return;
            }
            detail::writeField<u8>(this, 0x18, static_cast<u8>(1u));
            detail::writeField<u32>(this, 0x1c, static_cast<u32>(0u));
            botw::abi::call<void>(0x03075facu, detail::fieldPtr(detail::ptrOf(mActor), 0xafc));
            return;
        }
    }
}

BOTW_EXPORT(0x0231fab8, &NPCSalePictureReception::enter_);
BOTW_EXPORT(0x0231fa5c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231fde0, &NPCSalePictureReception::loadParams_);
BOTW_EXPORT(0x023203c8, &NPCSalePictureReception::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
