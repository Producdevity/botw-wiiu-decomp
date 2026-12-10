// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionElectricAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ElectricAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488128u, 0x1048812cu, 0x10037ab8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487af8u, 0x10487afcu, 0x10037aa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x10037a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10037a88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10037a78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10037a68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10037a58u>>(type);
}

void ElectricAttack::loadParams_() {
    botw::abi::call<void>(0x0242a698u, this); // base::loadParams_
    getStaticParam(&mVoltage_s, "Voltage");
    getStaticParam(&mMaxTimer_s, "MaxTimer");
    getStaticParam(&mMaxKeepTimer_s, "MaxKeepTimer");
    getStaticParam(&mHitAfterTime_s, "HitAfterTime");
    getStaticParam(&mElectricActorName_s, "ElectricActorName");
    getStaticParam(&mElectricActorKey_s, "ElectricActorKey");
}

bool ElectricAttack::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x0242a610u, this, heap);
    if (res_1 == 0) {
        return false;
    }
    u32 res_2 = botw::abi::call<u32>(0x0217e944u, this, heap);
    return (res_2) != 0;
}

void ElectricAttack::calc_() {
    botw::abi::call<void>(0x0242a690u, this);
    u32 res_1 = botw::abi::call<u32>(0x0217f0d4u, this);
    u8 val_2 = detail::readField<u8>(this, 0x70);
    if (res_1 == 0) {
        if (val_2 == 0) {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x58));
            f32 fval_3 = detail::readField<f32>(this, 0x58);
            if (!(fval_3 > 1.1920929e-07f)) {
                botw::abi::call<void>(0x0217f290u, this);
                detail::setFinished(this);
                return;
            } else {
                f32 fval_4 = detail::readField<f32>(this, 0x64);
                if (fval_4 > 1.1920929e-07f) {
                    return;
                }
                botw::abi::call<void>(0x0217f290u, this);
                detail::setFinished(this);
                return;
            }
        } else {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x64));
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x58));
            f32 fval_5 = detail::readField<f32>(this, 0x58);
            if (!(fval_5 > 1.1920929e-07f)) {
                botw::abi::call<void>(0x0217f290u, this);
                detail::setFinished(this);
                return;
            } else {
                f32 fval_6 = detail::readField<f32>(this, 0x64);
                if (fval_6 > 1.1920929e-07f) {
                    return;
                }
                botw::abi::call<void>(0x0217f290u, this);
                detail::setFinished(this);
                return;
            }
        }
    } else {
        if (val_2 != 0) {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x64));
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x58));
            f32 fval_7 = detail::readField<f32>(this, 0x58);
            if (!(fval_7 > 1.1920929e-07f)) {
                botw::abi::call<void>(0x0217f290u, this);
                detail::setFinished(this);
                return;
            } else {
                f32 fval_8 = detail::readField<f32>(this, 0x64);
                if (fval_8 > 1.1920929e-07f) {
                    return;
                }
                botw::abi::call<void>(0x0217f290u, this);
                detail::setFinished(this);
                return;
            }
        } else {
            detail::writeField<u8>(this, 0x70, static_cast<u8>(1u));
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x64));
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x58));
            f32 fval_9 = detail::readField<f32>(this, 0x58);
            if (!(fval_9 > 1.1920929e-07f)) {
                botw::abi::call<void>(0x0217f290u, this);
                detail::setFinished(this);
                return;
            } else {
                f32 fval_10 = detail::readField<f32>(this, 0x64);
                if (fval_10 > 1.1920929e-07f) {
                    return;
                }
                botw::abi::call<void>(0x0217f290u, this);
                detail::setFinished(this);
                return;
            }
        }
    }
}

void ElectricAttack::leave_() {
    botw::abi::call<void>(0x0217f290u, this);
    botw::abi::call<void>(0x0242a694u, this);
}

BOTW_EXPORT(0x0217ed68, &ElectricAttack::init_);
BOTW_EXPORT(0x0217f43c, &ElectricAttack::calc_);
BOTW_EXPORT(0x0217f4e0, &ElectricAttack::leave_);
BOTW_EXPORT(0x0217f8d8, &ElectricAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0217f514, &ElectricAttack::loadParams_);

} // namespace uking::action
