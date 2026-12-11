// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRandomSelectThreeActionBase.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "botw/globals.h"
#include <bit>

namespace uking::ai {

void RandomSelectThreeActionBase::enter_(ksys::act::ai::InlineParamPack* params) {
    const f32 ratioA = botw::abi::call<f32>(0x0284c9c0u, this);
    const f32 ratioB = botw::abi::call<f32>(0x0284ca2cu, this);
    const f32 ratioC = botw::abi::call<f32>(0x0284ca98u, this);
    const f32 sumAB = ratioA + ratioB;
    const f32 total = sumAB + ratioC;

    const u32 randBits =
        botw::abi::call<u32>(0x030c499cu, rawPtr(botw::global_at<gptr<void>, 0x1046c948u>()));
    const f32 unit = std::bit_cast<f32>((randBits >> 9) | 0x3f800000u) - 1.0f;
    const f32 roll = unit * total;

    if (roll < ratioA)
        botw::abi::call<void>(0x0284cb04u, this, params);
    else if (roll < sumAB)
        botw::abi::call<void>(0x0284cb34u, this, params);
    else
        botw::abi::call<void>(0x0284cb64u, this, params);
}

void RandomSelectThreeActionBase::loadParams_() {
    getStaticParam(&mCorrectRatioA_s, "CorrectRatioA");
    getStaticParam(&mCorrectRatioB_s, "CorrectRatioB");
    getStaticParam(&mCorrectRatioC_s, "CorrectRatioC");
}

void RandomSelectThreeActionBase::leave_() {}

bool RandomSelectThreeActionBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d628u, 0x1048d62cu, 0x10145388u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10145378u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10145368u>>(type);
}

bool RandomSelectThreeActionBase::isFinished() const {
    return forwardOrFlagBool<0x01u, 0x2cu>(this);
}

bool RandomSelectThreeActionBase::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0284ccec, &RandomSelectThreeActionBase::loadParams_);

BOTW_EXPORT(0x0284c94c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0284cb94, &RandomSelectThreeActionBase::enter_);
BOTW_EXPORT(0x0284cce8, &RandomSelectThreeActionBase::leave_);
BOTW_EXPORT(0x0284cdfc, &RandomSelectThreeActionBase::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0284ceb8, &RandomSelectThreeActionBase::isFinished);
BOTW_EXPORT(0x0284cf1c, &RandomSelectThreeActionBase::isFailed);

} // namespace uking::ai
