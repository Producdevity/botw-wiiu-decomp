// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayASForDemo.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayASForDemo::loadParams_() {
    getStaticParam(&mAnimeDrivenSettings_s, "AnimeDrivenSettings");
    getDynamicParam(&mTargetIndex_d, "TargetIndex");
    getDynamicParam(&mSeqBank_d, "SeqBank");
    getDynamicParam(&mIsEnabledAnimeDriven_d, "IsEnabledAnimeDriven");
    getDynamicParam(&mClothWarpMode_d, "ClothWarpMode");
    getDynamicParam(&mMorphingFrame_d, "MorphingFrame");
    getDynamicParam(&mIsIgnoreSame_d, "IsIgnoreSame");
    getDynamicParam(&mASName_d, "ASName");
}

bool PlayASForDemo::init_(sead::Heap* heap) { return true; }

bool PlayASForDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487fccu, 0x10487fd0u, 0x1008dae4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008dad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008dac4u>>(type);
}

void PlayASForDemo::leave_() {
    botw::abi::call<void>(0x02358a58u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
    if (val_1 == 0) {
        u32 res_2 = botw::abi::call<u32>(0x02357cdcu, this);
        if (res_2 == 0) {
            u8 val_3 = detail::readField<u8>(this, 0x3d);
            if (val_3 == 0) {
                return;
            }
            u32 res_4 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x34),
                                             detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x34), res_4);
            return;
        } else {
            botw::abi::call<void>(0x02358ac4u, this);
            u32 res_5 = botw::abi::call<u32>(0x02357a90u, this);
            if (res_5 == 0) {
                u8 val_6 = detail::readField<u8>(this, 0x3d);
                if (val_6 == 0) {
                    return;
                }
                u32 res_7 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x34),
                                                 detail::ptrOf(mActor));
                botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x34), res_7);
                return;
            } else {
                u8 val_8 = detail::readField<u8>(this, 0x74);
                if (val_8 == 0) {
                    u8 val_9 = detail::readField<u8>(this, 0x3d);
                    if (val_9 == 0) {
                        return;
                    }
                    u32 res_10 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x34),
                                                      detail::ptrOf(mActor));
                    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x34), res_10);
                    return;
                } else {
                    botw::abi::call<void>(0x02358ad8u, this);
                    u8 val_11 = detail::readField<u8>(this, 0x3d);
                    if (val_11 == 0) {
                        return;
                    }
                    u32 res_12 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x34),
                                                      detail::ptrOf(mActor));
                    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x34), res_12);
                    return;
                }
            }
        }
    } else {
        botw::abi::call<void>(0x034bfbe0u, val_1);
        u32 res_13 = botw::abi::call<u32>(0x02357cdcu, this);
        if (res_13 == 0) {
            u8 val_14 = detail::readField<u8>(this, 0x3d);
            if (val_14 == 0) {
                return;
            }
            u32 res_15 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x34),
                                              detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x34), res_15);
            return;
        } else {
            botw::abi::call<void>(0x02358ac4u, this);
            u32 res_16 = botw::abi::call<u32>(0x02357a90u, this);
            if (res_16 == 0) {
                u8 val_17 = detail::readField<u8>(this, 0x3d);
                if (val_17 == 0) {
                    return;
                }
                u32 res_18 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x34),
                                                  detail::ptrOf(mActor));
                botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x34), res_18);
                return;
            } else {
                u8 val_19 = detail::readField<u8>(this, 0x74);
                if (val_19 == 0) {
                    u8 val_20 = detail::readField<u8>(this, 0x3d);
                    if (val_20 == 0) {
                        return;
                    }
                    u32 res_21 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x34),
                                                      detail::ptrOf(mActor));
                    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x34), res_21);
                    return;
                } else {
                    botw::abi::call<void>(0x02358ad8u, this);
                    u8 val_22 = detail::readField<u8>(this, 0x3d);
                    if (val_22 == 0) {
                        return;
                    }
                    u32 res_23 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x34),
                                                      detail::ptrOf(mActor));
                    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x34), res_23);
                    return;
                }
            }
        }
    }
}

BOTW_EXPORT(0x02358b30, &PlayASForDemo::leave_);
BOTW_EXPORT(0x02358bdc, &PlayASForDemo::loadParams_);

BOTW_EXPORT(0x02357a88, &PlayASForDemo::init_);
BOTW_EXPORT(0x02359e68, &PlayASForDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
