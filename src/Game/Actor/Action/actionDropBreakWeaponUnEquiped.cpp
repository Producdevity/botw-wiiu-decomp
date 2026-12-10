// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDropBreakWeaponUnEquiped.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DropBreakWeaponUnEquiped::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488038u, 0x1048803cu, 0x10034f10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10034f00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10034ef0u>>(type);
}

bool DropBreakWeaponUnEquiped::init_(sead::Heap* heap) { return true; }

void DropBreakWeaponUnEquiped::leave_() {}

void DropBreakWeaponUnEquiped::loadParams_() {
    getStaticParam(&mBoundNum_s, "BoundNum");
    getStaticParam(&mKillTimer_s, "KillTimer");
}

void DropBreakWeaponUnEquiped::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x02c1b5c4u, detail::ptrOf(mActor), 0u);
    if (res_1 != 0) {
        u32 val_2 = detail::readField<u32>(this, 0x1c);
        detail::writeField<u32>(this, 0x1c, static_cast<u32>((val_2 - 1u)));
        if (static_cast<s32>((val_2 - 1u)) > 0) {
            botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x18), -1.0f);
            f32 fval_3 = detail::readField<f32>(this, 0x18);
            if (fval_3 > 0.0f) {
                return;
            }
            botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
            detail::setFinished(this);
            return;
        } else {
            botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
            detail::setFinished(this);
            botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x18), -1.0f);
            f32 fval_4 = detail::readField<f32>(this, 0x18);
            if (fval_4 > 0.0f) {
                return;
            }
            botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
            detail::setFinished(this);
            return;
        }
    } else {
        u32 res_5 = botw::abi::call<u32>(0x02c1b6c0u, detail::ptrOf(mActor), 0u);
        if (res_5 == 0) {
            botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x18), -1.0f);
            f32 fval_6 = detail::readField<f32>(this, 0x18);
            if (fval_6 > 0.0f) {
                return;
            }
            botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
            detail::setFinished(this);
            return;
        } else {
            u32 val_7 = detail::readField<u32>(this, 0x1c);
            detail::writeField<u32>(this, 0x1c, static_cast<u32>((val_7 - 1u)));
            if (static_cast<s32>((val_7 - 1u)) > 0) {
                botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x18), -1.0f);
                f32 fval_8 = detail::readField<f32>(this, 0x18);
                if (fval_8 > 0.0f) {
                    return;
                }
                botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
                detail::setFinished(this);
                return;
            } else {
                botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
                detail::setFinished(this);
                botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x18), -1.0f);
                f32 fval_9 = detail::readField<f32>(this, 0x18);
                if (fval_9 > 0.0f) {
                    return;
                }
                botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
                detail::setFinished(this);
                return;
            }
        }
    }
}

BOTW_EXPORT(0x02170450, &DropBreakWeaponUnEquiped::calc_);
BOTW_EXPORT(0x02170660, &DropBreakWeaponUnEquiped::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021702e4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02170338, &DropBreakWeaponUnEquiped::init_);
BOTW_EXPORT(0x02170508, &DropBreakWeaponUnEquiped::leave_);
BOTW_EXPORT(0x0217050c, &DropBreakWeaponUnEquiped::loadParams_);

} // namespace uking::action
