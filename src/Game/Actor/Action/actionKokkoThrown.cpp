// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKokkoThrown.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool KokkoThrown::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489858u, 0x1048985cu, 0x10075d1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048729cu, 0x104872a0u, 0x10075d0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10075cd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10075cc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10075cb4u>>(type);
}

void KokkoThrown::loadParams_() {
    botw::abi::call<void>(0x02425604u, this);
    getStaticParam(&mGravityScale_s, "GravityScale");
    getAITreeVariable(&mIsChangeableStateFreeFall_a, "IsChangeableStateFreeFall");
}

void KokkoThrown::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02425bccu, this);
    u8 val_1 = detail::readField<u8>(this, 0x54);
    detail::writeField<u8>(this, 0x6c, static_cast<u8>(0u));
    detail::writeField<f32>(this, 0x68, 1.0f);
    if (val_1 != 0) {
        detail::writeField<u8>(detail::ptrOf(mIsChangeableStateFreeFall_a), 0x0,
                               static_cast<u8>(0u));
        return;
    }
    u8 val_2 = detail::readField<u8>(this, 0x55);
    if (val_2 != 0) {
        detail::writeField<u8>(detail::ptrOf(mIsChangeableStateFreeFall_a), 0x0,
                               static_cast<u8>(0u));
        return;
    }
    if (detail::ptrOf(mActor) == nullptr) {
        detail::writeField<u8>(detail::ptrOf(mIsChangeableStateFreeFall_a), 0x0,
                               static_cast<u8>(0u));
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_3 == 0) {
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
        if (val_4 == 0) {
            detail::writeField<u8>(detail::ptrOf(mIsChangeableStateFreeFall_a), 0x0,
                                   static_cast<u8>(0u));
            return;
        }
        f32 fres_5 = botw::abi::call<f32>(0x0348d008u, val_4);
        detail::writeField<f32>(this, 0x68, fres_5);
        detail::writeField<u8>(detail::ptrOf(mIsChangeableStateFreeFall_a), 0x0,
                               static_cast<u8>(0u));
        return;
    } else {
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_3), 0xe0);
        detail::writeField<f32>(this, 0x68, fval_6);
        detail::writeField<u8>(detail::ptrOf(mIsChangeableStateFreeFall_a), 0x0,
                               static_cast<u8>(0u));
        return;
    }
}

void KokkoThrown::calc_() {
    botw::abi::call<void>(0x02425f40u, this);
    u32 res_1 = botw::abi::call<u32>(0x022c7fb4u, this);
    if (res_1 == 0) {
        u8 val_2 = detail::readField<u8>(this, 0x55);
        detail::writeField<u8>(this, 0x6c, static_cast<u8>(val_2));
        return;
    } else {
        if (detail::ptrOf(mActor) == nullptr) {
            u8 val_3 = detail::readField<u8>(this, 0x55);
            detail::writeField<u8>(this, 0x6c, static_cast<u8>(val_3));
            return;
        } else {
            u32 res_4 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
            if (res_4 == 0) {
                u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
                if (val_5 == 0) {
                    u8 val_6 = detail::readField<u8>(this, 0x55);
                    detail::writeField<u8>(this, 0x6c, static_cast<u8>(val_6));
                    return;
                } else {
                    f32 fval_7 = detail::readField<f32>(detail::ptrOf(mGravityScale_s), 0x0);
                    botw::abi::call<void>(0x0348cfa4u, val_5, fval_7);
                    u8 val_8 = detail::readField<u8>(this, 0x55);
                    detail::writeField<u8>(this, 0x6c, static_cast<u8>(val_8));
                    return;
                }
            } else {
                f32 fval_9 = detail::readField<f32>(detail::ptrOf(mGravityScale_s), 0x0);
                botw::abi::call<void>(0x0344a37cu, res_4, fval_9);
                u8 val_10 = detail::readField<u8>(this, 0x55);
                detail::writeField<u8>(this, 0x6c, static_cast<u8>(val_10));
                return;
            }
        }
    }
}

void KokkoThrown::leave_() {
    botw::abi::call<void>(0x02426290u, this);
    if (detail::ptrOf(mActor) == nullptr) {
        detail::writeField<u8>(detail::ptrOf(mIsChangeableStateFreeFall_a), 0x0,
                               static_cast<u8>(1u));
        return;
    } else {
        u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
        if (res_1 == 0) {
            u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
            if (val_2 == 0) {
                detail::writeField<u8>(detail::ptrOf(mIsChangeableStateFreeFall_a), 0x0,
                                       static_cast<u8>(1u));
                return;
            } else {
                f32 fval_3 = detail::readField<f32>(this, 0x68);
                botw::abi::call<void>(0x0348cfa4u, val_2, fval_3);
                detail::writeField<u8>(detail::ptrOf(mIsChangeableStateFreeFall_a), 0x0,
                                       static_cast<u8>(1u));
                return;
            }
        } else {
            f32 fval_4 = detail::readField<f32>(this, 0x68);
            botw::abi::call<void>(0x0344a37cu, res_1, fval_4);
            detail::writeField<u8>(detail::ptrOf(mIsChangeableStateFreeFall_a), 0x0,
                                   static_cast<u8>(1u));
            return;
        }
    }
}

BOTW_EXPORT(0x022c7f08, &KokkoThrown::enter_);
BOTW_EXPORT(0x022c7fdc, &KokkoThrown::calc_);
BOTW_EXPORT(0x022c8074, &KokkoThrown::leave_);
BOTW_EXPORT(0x022c80fc, &KokkoThrown::loadParams_);
BOTW_EXPORT(0x022c824c, &KokkoThrown::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
