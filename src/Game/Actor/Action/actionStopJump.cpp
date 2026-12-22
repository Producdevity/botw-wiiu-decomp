// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStopJump.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool StopJump::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a9b0u, 0x1048a9b4u, 0x100aa53cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100aa52cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100aa51cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aa50cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aa4fcu>>(type);
}

bool StopJump::init_(sead::Heap* heap) { return true; }

void StopJump::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }

void StopJump::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpLoopAS_s, "JumpLoopAS");
    getStaticParam(&mLandingAS_s, "LandingAS");
}

bool StopJump::isFinished() const {
    if (mFlags.isOn(Flag_Finished))
        return true;
    if (detail::readField<s32>(this, 0x2c) != 1)
        return false;
    if (static_cast<u8>(*mLandingAS_s.cstr()) != detail::readGlobal<u8>(0x10263a00u))
        return false;
    return botw::abi::call<bool>(0x02c1b6c0u, detail::ptrOf(mActor), 0u) ||
           botw::abi::call<bool>(0x029586f0u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x0240121c, &StopJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02400d50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02400da4, &StopJump::init_);
BOTW_EXPORT(0x02401004, &StopJump::leave_);
BOTW_EXPORT(0x02401008, &StopJump::loadParams_);
BOTW_EXPORT(0x024010a4, &StopJump::isFinished);

} // namespace uking::action
