// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWillBallParabolaAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void WillBallParabolaAttack::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mMaxHeight_s, "MaxHeight");
    getStaticParam(&mMinMoveXZ_s, "MinMoveXZ");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mGravityScale_s, "GravityScale");
}

bool WillBallParabolaAttack::init_(sead::Heap* heap) { return true; }

bool WillBallParabolaAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b01cu, 0x1048b018u, 0x100bd0a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bd090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bd080u>>(type);
}

void WillBallParabolaAttack::calc_() {
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x260);
    if (!(fval_1 < 0.0f)) {
        u8 val_2 = detail::readField<u8>(this, 0x28);
        if (val_2 == 0) {
            return;
        }
        u32 res_3 = botw::abi::call<u32>(0x02c1b6c0u, detail::ptrOf(mActor), 0u);
        if (res_3 == 0) {
            return;
        }
        detail::setFinished(this);
        return;
    } else {
        detail::writeField<u8>(this, 0x28, static_cast<u8>(1u));
        u32 res_4 = botw::abi::call<u32>(0x02c1b6c0u, detail::ptrOf(mActor), 0u);
        if (res_4 == 0) {
            return;
        }
        detail::setFinished(this);
        return;
    }
}

void WillBallParabolaAttack::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    f32 fval_2 = detail::readField<f32>(this, 0x24);
    botw::abi::tail_call<void>(0x0348cfa4u, val_1, fval_2);
}

BOTW_EXPORT(0x02467b1c, &WillBallParabolaAttack::calc_);
BOTW_EXPORT(0x02467ba0, &WillBallParabolaAttack::leave_);
BOTW_EXPORT(0x02467bbc, &WillBallParabolaAttack::loadParams_);

BOTW_EXPORT(0x02467690, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024676e4, &WillBallParabolaAttack::init_);
BOTW_EXPORT(0x02468070, &WillBallParabolaAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
