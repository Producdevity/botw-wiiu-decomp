// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSideStep.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

SideStep* SideStep::construct(SideStep* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<SideStep*>(detail::allocObject(0xa0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1009ede0u);

    for (s32 off = 0x10; off <= 0x24; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x1009ed54u);
    botw::GuestLocal<be<u32>> init_val(f_val);
    botw::abi::call<void>(0x03793f74u, detail::addOffset(self, 0x28), init_val.ptr());

    for (s32 off = 0x58; off <= 0x64; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x68, 0x1009ed1cu);
    detail::writeField<u8>(self, 0x6c, 0u);
    detail::writeGuestPtr(self, 0x68, 0x101b21bcu);

    for (s32 off = 0x70; off <= 0x98; off += 4)
        detail::writeField<u32>(self, off, f_val);
    detail::writeField<u8>(self, 0x9c, 0xffu);
    return self;
}

void SideStep::loadParams_() {
    getStaticParam(&mRotSpeedRatio_s, "RotSpeedRatio");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SideStep::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a660u, 0x1048a65cu, 0x1009ed44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009ed0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009ecfcu>>(type);
}

bool SideStep::isChangeable() const { return false; }

void SideStep::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023b6db4u, this);
    f32 fres_1 = botw::abi::call<f32>(0x023b6e04u, this);
    detail::writeField<f32>(this, 0x94, fres_1);
    f32 fres_2 = botw::abi::call<f32>(0x023b6e6cu, this);
    detail::writeField<f32>(this, 0x98, fres_2);
    botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 4u, detail::fieldPtr(this, 0x58));
}

void SideStep::leave_() {
    f32 fval_1 = detail::readField<f32>(this, 0x94);
    botw::abi::call<void>(0x023b720cu, this, fval_1);
    f32 fval_2 = detail::readField<f32>(this, 0x98);
    botw::abi::call<void>(0x023b7308u, this, fval_2);
    botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x58));
}

BOTW_EXPORT(0x023b68e4, &SideStep::construct);
BOTW_EXPORT(0x023b6eb4, &SideStep::enter_);
BOTW_EXPORT(0x023b7664, &SideStep::leave_);
BOTW_EXPORT(0x023b76ac, &SideStep::loadParams_);

BOTW_EXPORT(0x023b7b74, &SideStep::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b7c30, &SideStep::isChangeable);

} // namespace uking::action
