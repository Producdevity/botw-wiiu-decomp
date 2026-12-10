// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerStopInAir.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerStopInAir::loadParams_() { getDynamicParam(&mNoFixed_d, "NoFixed"); }

bool PlayerStopInAir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490050u, 0x104910ecu, 0x101d9a90u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d9a80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d9a60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d9a50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d9a40u>>(type);
}

bool PlayerStopInAir::isChangeable() const { return true; }

void PlayerStopInAir::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x894);
        if ((val_2 & 0x800000u) == 0u) {
            detail::setFinished(this);
            return;
        }
        f32 fval_3 = detail::readGlobal<f32>(0x10549dd0u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12c8, fval_3);
        f32 fval_4 = detail::readGlobal<f32>(0x10549dd4u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12cc, fval_4);
        f32 fval_5 = detail::readGlobal<f32>(0x10549dd8u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12d0, fval_5);
        detail::setFinished(this);
        return;
    } else {
        botw::abi::call<void>(0x0344ae90u, res_1, detail::globalPtr(0x10549dd0u));
        u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x894);
        if ((val_6 & 0x800000u) == 0u) {
            detail::setFinished(this);
            return;
        }
        f32 fval_7 = detail::readGlobal<f32>(0x10549dd0u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12c8, fval_7);
        f32 fval_8 = detail::readGlobal<f32>(0x10549dd4u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12cc, fval_8);
        f32 fval_9 = detail::readGlobal<f32>(0x10549dd8u);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x12d0, fval_9);
        detail::setFinished(this);
        return;
    }
}

BOTW_EXPORT(0x02cde13c, &PlayerStopInAir::calc_);
BOTW_EXPORT(0x02cde4a0, &PlayerStopInAir::loadParams_);

BOTW_EXPORT(0x02cdeab0, &PlayerStopInAir::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdebf0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cdec44, &PlayerStopInAir::isChangeable);

BOTW_EXPORT(0x02cddc50, &constructActionWithPad<PlayerStopInAir, 0x101d9abcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
