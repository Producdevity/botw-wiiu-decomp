// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEscapeOppositeToTargetInWater.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

EscapeOppositeToTargetInWater*
EscapeOppositeToTargetInWater::construct(EscapeOppositeToTargetInWater* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<EscapeOppositeToTargetInWater*>(detail::allocObject(0x4cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100f5930u);
    for (s32 off = 0x20; off <= 0x30; off += 4)
        detail::writeField<u32>(self, off, 0u);
    const f32 init_val = detail::readGlobal<f32>(0x100f5884u);
    for (s32 off = 0x34; off <= 0x48; off += 4)
        detail::writeField<f32>(self, off, init_val);
    return self;
}

void EscapeOppositeToTargetInWater::loadParams_() {
    getStaticParam(&mRunAwayDistanceMax_s, "RunAwayDistanceMax");
    getStaticParam(&mAllowRandAngleVertical_s, "AllowRandAngleVertical");
    getStaticParam(&mAllowRandAngleHorizontal_s, "AllowRandAngleHorizontal");
    getStaticParam(&mDivePercent_s, "DivePercent");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool EscapeOppositeToTargetInWater::init_(sead::Heap* heap) { return true; }

void EscapeOppositeToTargetInWater::leave_() {}

bool EscapeOppositeToTargetInWater::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf28u, 0x1048bf24u, 0x100f5874u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f5864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f5854u>>(type);
}

BOTW_EXPORT(0x02607aa0, &EscapeOppositeToTargetInWater::construct);
BOTW_EXPORT(0x02607f2c, &EscapeOppositeToTargetInWater::loadParams_);

BOTW_EXPORT(0x02607bcc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02607c20, &EscapeOppositeToTargetInWater::init_);
BOTW_EXPORT(0x02607f28, &EscapeOppositeToTargetInWater::leave_);
BOTW_EXPORT(0x02608794, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026087dc, &EscapeOppositeToTargetInWater::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
