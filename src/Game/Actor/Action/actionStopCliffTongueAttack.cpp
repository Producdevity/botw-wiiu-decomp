// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStopCliffTongueAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool StopCliffTongueAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a994u, 0x1048a990u, 0x100aa0a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489f4cu, 0x10489f50u, 0x100aa090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aa080u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aa070u>>(type);
}

bool StopCliffTongueAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023415ecu, this, heap);
}

void StopCliffTongueAttack::loadParams_() {
    botw::abi::call<void>(0x02341794u, this);
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mRigidName_s, "RigidName");
}

void StopCliffTongueAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023415f4u, this);
    f32 fres_1 = botw::abi::call<f32>(0x02950a18u, detail::ptrOf(mActor));
    detail::writeField<f32>(this, 0x38, fres_1);
    f32 fres_2 = botw::abi::call<f32>(0x02950a5cu, detail::ptrOf(mActor));
    detail::writeField<f32>(this, 0x3c, fres_2);
    detail::writeField<u32>(this, 0x34, static_cast<u32>(0u));
}

void StopCliffTongueAttack::leave_() {
    botw::abi::call<void>(0x0234174cu, this);
    botw::abi::call<void>(0x02c19c50u, detail::ptrOf(mActor), &mRigidName_s);
    botw::abi::call<void>(0x02950880u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x023fedfc, &StopCliffTongueAttack::enter_);
BOTW_EXPORT(0x023ff834, &StopCliffTongueAttack::leave_);
BOTW_EXPORT(0x023ff874, &StopCliffTongueAttack::loadParams_);
BOTW_EXPORT(0x023fedf8, &StopCliffTongueAttack::init_);
BOTW_EXPORT(0x023feda4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02341598u>);
BOTW_EXPORT(0x023ffcb0, &StopCliffTongueAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
