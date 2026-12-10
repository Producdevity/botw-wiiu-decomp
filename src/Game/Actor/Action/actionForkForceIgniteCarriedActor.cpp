// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkForceIgniteCarriedActor.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkForceIgniteCarriedActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488accu, 0x10488ad0u, 0x10052ad0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10052ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10052ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10052aa0u>>(type);
}

bool ForkForceIgniteCarriedActor::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x0221d9ecu, this, heap);
    if (res_1 == 0) {
        return false;
    }
    u32 res_2 = detail::vcallAt<u32>(detail::fieldPtr(this, 0x1c), 0x8, 0x3c, heap);
    if (res_2 != 0) {
        return true;
    }
    return false;
}

void ForkForceIgniteCarriedActor::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        void* ptr_2 = detail::readPtr(this, 0x18);
        u8 val_3 = detail::readField<u8>(ptr_2, 0x0);
        if (val_3 == 0) {
            return;
        }
        u32 res_4 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
        if (res_4 != 0) {
            return;
        }
        detail::setFailed(this);
        return;
    } else {
        u32 res_5 = detail::vcallAt<u32>(this, 0xc, 0x24);
        if (res_5 == 0) {
            u32 val_6 = detail::readField<u32>(this, 0x30);
            if (static_cast<s32>(val_6) == 3) {
                botw::abi::call<void>(0x0221da90u, this);
                return;
            }
            if (static_cast<s32>(val_6) == 4) {
                detail::setFailed(this);
                return;
            }
            botw::abi::call<void>(0x0221da14u, this);
            detail::vcallAt<void>(detail::fieldPtr(this, 0x1c), 0x8, 0x4c);
            botw::abi::call<void>(0x02443b38u, detail::fieldPtr(this, 0x1c));
            return;
        } else {
            void* ptr_7 = detail::readPtr(this, 0x18);
            u8 val_8 = detail::readField<u8>(ptr_7, 0x0);
            if (val_8 == 0) {
                return;
            }
            u32 res_9 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
            if (res_9 != 0) {
                return;
            }
            detail::setFailed(this);
            return;
        }
    }
}

void ForkForceIgniteCarriedActor::leave_() {
    detail::vcallAt<void>(detail::fieldPtr(this, 0x1c), 0x8, 0x54);
    botw::abi::call<void>(0x0221da18u, this);
}

BOTW_EXPORT(0x02206074, &ForkForceIgniteCarriedActor::init_);
BOTW_EXPORT(0x0220614c, &ForkForceIgniteCarriedActor::calc_);
BOTW_EXPORT(0x0220623c, &ForkForceIgniteCarriedActor::leave_);
BOTW_EXPORT(0x022063dc, &ForkForceIgniteCarriedActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
