// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppearFollowChallenge.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AppearFollowChallenge::loadParams_() {
    getMapUnitParam(&mGimmickTimeLimit_m, "GimmickTimeLimit");
    getMapUnitParam(&mIsBillboard_m, "IsBillboard");
}

void AppearFollowChallenge::leave_() {}

bool AppearFollowChallenge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d58u, 0x10486d54u, 0x1000a9e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000a948u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000a938u>>(type);
}

bool AppearFollowChallenge::init_(sead::Heap* heap) {
    (void)heap;
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mGimmickTimeLimit_m), 0x0);
    detail::writeField<f32>(this, 0x2b8, 0.0909090936f);
    detail::writeField<f32>(this, 0x2ac, fval_1);
    return true;
}

BOTW_EXPORT(0x02067bb8, &AppearFollowChallenge::init_);
BOTW_EXPORT(0x020680ac, &AppearFollowChallenge::loadParams_);

BOTW_EXPORT(0x020680a8, &AppearFollowChallenge::leave_);
BOTW_EXPORT(0x0206a7f8, &AppearFollowChallenge::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
