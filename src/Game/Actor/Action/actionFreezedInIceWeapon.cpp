// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreezedInIceWeapon.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FreezedInIceWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488edcu, 0x10488ee0u, 0x1005d36cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488ed4u, 0x10488ed8u, 0x1005d35cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005d34cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005d33cu>>(type);
}

void FreezedInIceWeapon::loadParams_() { botw::abi::tail_call<void>(0x03269ec0u, this); }

void FreezedInIceWeapon::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a0);
    if (val_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
        if (val_2 == 0) {
            botw::abi::call<void>(0x0339db2cu, detail::ptrOf(mActor));
            u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x398);
            if (val_3 == 0) {
                return;
            }
            void* ptr_4 = detail::readPtr(detail::ptrOf(mActor), 0x398);
            u32 val_5 = detail::readField<u32>(ptr_4, 0x90);
            detail::writeField<u32>(ptr_4, 0x90, static_cast<u32>((val_5 & 0xfffff7ffu)));
            return;
        } else {
            botw::abi::call<void>(0x03485e4cu, val_2);
            botw::abi::call<void>(0x0339db2cu, detail::ptrOf(mActor));
            u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x398);
            if (val_6 == 0) {
                return;
            }
            void* ptr_7 = detail::readPtr(detail::ptrOf(mActor), 0x398);
            u32 val_8 = detail::readField<u32>(ptr_7, 0x90);
            detail::writeField<u32>(ptr_7, 0x90, static_cast<u32>((val_8 & 0xfffff7ffu)));
            return;
        }
    } else {
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_1), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_1), 0x10,
                                static_cast<u32>((val_9 & 0xfffdffffu)));
        u32 val_10 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
        if (val_10 == 0) {
            botw::abi::call<void>(0x0339db2cu, detail::ptrOf(mActor));
            u32 val_11 = detail::readField<u32>(detail::ptrOf(mActor), 0x398);
            if (val_11 == 0) {
                return;
            }
            void* ptr_12 = detail::readPtr(detail::ptrOf(mActor), 0x398);
            u32 val_13 = detail::readField<u32>(ptr_12, 0x90);
            detail::writeField<u32>(ptr_12, 0x90, static_cast<u32>((val_13 & 0xfffff7ffu)));
            return;
        } else {
            botw::abi::call<void>(0x03485e4cu, val_10);
            botw::abi::call<void>(0x0339db2cu, detail::ptrOf(mActor));
            u32 val_14 = detail::readField<u32>(detail::ptrOf(mActor), 0x398);
            if (val_14 == 0) {
                return;
            }
            void* ptr_15 = detail::readPtr(detail::ptrOf(mActor), 0x398);
            u32 val_16 = detail::readField<u32>(ptr_15, 0x90);
            detail::writeField<u32>(ptr_15, 0x90, static_cast<u32>((val_16 & 0xfffff7ffu)));
            return;
        }
    }
}

BOTW_EXPORT(0x02232cfc, &FreezedInIceWeapon::leave_);
BOTW_EXPORT(0x02232d80, &FreezedInIceWeapon::loadParams_);
BOTW_EXPORT(0x02232bcc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02232e64, &FreezedInIceWeapon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02232b68,
            &constructActionWithPad<FreezedInIceWeapon, 0x1005d398u, 0x03269c7cu, 0x0u>);

} // namespace uking::action
