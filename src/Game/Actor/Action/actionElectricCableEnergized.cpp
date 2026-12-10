// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionElectricCableEnergized.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ElectricCableEnergized::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488138u, 0x1048813cu, 0x10037fd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10037fc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10037fb4u>>(type);
}

void ElectricCableEnergized::calc_() {
    u32 val_1 = detail::readField<u32>(this, 0x10);
    auto* gval_2 = detail::readGlobalPtr(0x1047be88u);
    if (val_1 == 0) {
        u32 val_3 = detail::readField<u32>(this, 0x14);
        if (val_3 == 0) {
            detail::setFinished(this);
            return;
        } else {
            botw::abi::call<void>(0x031992ecu, val_3);
            detail::setFinished(this);
            return;
        }
    } else {
        u32 val_4 = detail::readField<u32>(this, 0x14);
        if (val_4 == 0) {
            botw::abi::call<void>(0x031992ecu, val_1);
            u32 val_5 = detail::readField<u32>(this, 0x14);
            if (val_5 == 0) {
                detail::setFinished(this);
                return;
            } else {
                botw::abi::call<void>(0x031992ecu, val_5);
                detail::setFinished(this);
                return;
            }
        } else {
            if (gval_2 == nullptr) {
                f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x180);
                if (fval_6 > 0.0f) {
                    return;
                }
                void* ptr_7 = detail::readPtr(this, 0x14);
                f32 fval_8 = detail::readField<f32>(ptr_7, 0x180);
                if (fval_8 > 0.0f) {
                    return;
                }
                botw::abi::call<void>(0x031992ecu, val_1);
                u32 val_9 = detail::readField<u32>(this, 0x14);
                botw::abi::call<void>(0x031992ecu, val_9);
                detail::setFinished(this);
                return;
            } else {
                u32 val_10 = detail::readField<u32>(gval_2, 0x45c);
                if (val_10 <= 8u) {
                    botw::abi::call<void>(0x03635dd0u, nullptr, val_1, val_4, 5u);
                    u32 val_11 = detail::readField<u32>(this, 0x10);
                    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x180);
                    if (fval_12 > 0.0f) {
                        return;
                    }
                    void* ptr_13 = detail::readPtr(this, 0x14);
                    f32 fval_14 = detail::readField<f32>(ptr_13, 0x180);
                    if (fval_14 > 0.0f) {
                        return;
                    }
                    botw::abi::call<void>(0x031992ecu, val_11);
                    u32 val_15 = detail::readField<u32>(this, 0x14);
                    botw::abi::call<void>(0x031992ecu, val_15);
                    detail::setFinished(this);
                    return;
                } else {
                    void* ptr_16 = detail::readPtr(gval_2, 0x464);
                    u32 val_17 = detail::readField<u32>(ptr_16, 0x20);
                    botw::abi::call<void>(0x03635dd0u, val_17, val_1, val_4, 5u);
                    u32 val_18 = detail::readField<u32>(this, 0x10);
                    f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_18), 0x180);
                    if (fval_19 > 0.0f) {
                        return;
                    }
                    void* ptr_20 = detail::readPtr(this, 0x14);
                    f32 fval_21 = detail::readField<f32>(ptr_20, 0x180);
                    if (fval_21 > 0.0f) {
                        return;
                    }
                    botw::abi::call<void>(0x031992ecu, val_18);
                    u32 val_22 = detail::readField<u32>(this, 0x14);
                    botw::abi::call<void>(0x031992ecu, val_22);
                    detail::setFinished(this);
                    return;
                }
            }
        }
    }
}

BOTW_EXPORT(0x02180d48, &ElectricCableEnergized::calc_);
BOTW_EXPORT(0x02180c70, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02180f00, &ElectricCableEnergized::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
