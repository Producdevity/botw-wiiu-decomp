// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArrowShootMove.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

ArrowShootMove* ArrowShootMove::construct(ArrowShootMove* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<ArrowShootMove*>(detail::allocObject(0xf4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001ccd4u);

    for (s32 off = 0x10; off < 0x50; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 val_f = detail::readGlobal<u32>(0x1001cbb0u);
    detail::writeField<u32>(self, 0x50, 0u);
    for (s32 off = 0x54; off < 0x64; off += 4)
        detail::writeField<u32>(self, off, val_f);

    botw::GuestLocal<be<u32>> init_val(val_f);
    botw::abi::call<void>(0x03793f74u, detail::addOffset(self, 0x64), init_val.ptr());
    botw::abi::call<void>(0x0379393cu, detail::addOffset(self, 0x70));

    for (s32 off = 0x94; off < 0xe4; off += 4)
        detail::writeField<u32>(self, off, val_f);

    detail::writeField<u32>(self, 0xe4, 0u);
    detail::writeField<u8>(self, 0xe8, 0xffu);
    detail::writeField<u32>(self, 0xec, val_f);
    detail::writeField<u8>(self, 0xf0, 0u);
    detail::writeField<u8>(self, 0xf1, 0u);
    detail::writeField<u8>(self, 0xf2, 0u);
    return self;
}

void ArrowShootMove::loadParams_() {
    getDynamicParam(&mIsShootByPlayer_d, "IsShootByPlayer");
    getDynamicParam(&mFirstSpeed_d, "FirstSpeed");
    getDynamicParam(&mAccel_d, "Accel");
    getDynamicParam(&mAimSpeed_d, "AimSpeed");
    getDynamicParam(&mFallAccel_d, "FallAccel");
    getDynamicParam(&mFallAimSpeed_d, "FallAimSpeed");
    getDynamicParam(&mGravity_d, "Gravity");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mAtPoint_d, "AtPoint");
    getDynamicParam(&mAtRange_d, "AtRange");
    getDynamicParam(&mAtImpulse_d, "AtImpulse");
    getDynamicParam(&mAtImpact_d, "AtImpact");
    getDynamicParam(&mRelativeVel_d, "RelativeVel");
    getDynamicParam(&mAtAttr_d, "AtAttr");
    getStaticParam(&mFallSpeedRatioByRange_s, "FallSpeedRatioByRange");
    getDynamicParam(&mAtMinDamage_d, "AtMinDamage");
}

bool ArrowShootMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104876a4u, 0x104876a0u, 0x1001cb40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001cb30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001cb20u>>(type);
}

void ArrowShootMove::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0xf1);
    if (val_1 != 0) {
        botw::abi::call<void>(0x020e50bcu, this);
        return;
    }
    botw::abi::call<void>(0x020e4fa0u, this);
    botw::abi::call<void>(0x020e50bcu, this);
}

BOTW_EXPORT(0x020e26fc, &ArrowShootMove::construct);
BOTW_EXPORT(0x020e5140, &ArrowShootMove::leave_);
BOTW_EXPORT(0x020e29ac, &ArrowShootMove::loadParams_);

BOTW_EXPORT(0x020e81f8, &ArrowShootMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020e82b4, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
