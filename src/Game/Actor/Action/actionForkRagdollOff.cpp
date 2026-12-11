// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkRagdollOff.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct RagdollUnitView {
    BOTW_PAD(0x00, 0x3c);
    u8 mBody[0x04]{};
};
BOTW_CHECK_OFFSET(RagdollUnitView, mBody, 0x3c);

void disableRagdollImpl(ksys::act::Actor* actorPtr, gptr<gptr<void>> ragdollUnitField) {
    if (auto* chara = dynamicCastActor<void, 0x10485ce0u, 0x10485ce4u, 0x10058348u>(actorPtr)) {
        botw::abi::call<void>(0x02af4174u, chara, 1u);
    }
    auto* unit = detail::ptrOf(*detail::ptrOf(ragdollUnitField));
    auto* guard = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10487b54u));
    auto* typeInfo = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10488774u));
    if (static_cast<u32>(*guard) == 0) {
        *guard = 1u;
        *typeInfo = 0x100583a8u;
    }
    if (unit && detail::vcallAt<u32>(unit, 0x00, 0x0c, typeInfo) != 0) {
        auto* view = reinterpret_cast<RagdollUnitView*>(unit);
        botw::abi::call<void>(0x03c6fe5cu, detail::globalPtr(0x10549864u), view->mBody);
    }
}

} // namespace

void ForkRagdollOff::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    if (static_cast<s32>(*detail::ptrOf(mOffTiming_s)) != 0) {
        return;
    }
    disableRagdollImpl(detail::ptrOf(mActor), mRagdollUnit_a);
}

bool ForkRagdollOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d40u, 0x10488d44u, 0x10058338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10058318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10058308u>>(type);
}

void ForkRagdollOff::loadParams_() {
    getStaticParam(&mOffTiming_s, "OffTiming");
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

void ForkRagdollOff::calc_() {}

BOTW_EXPORT(0x0221b664, &ForkRagdollOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0221b388, &ForkRagdollOff::loadParams_);

BOTW_EXPORT(0x0221b130, &ForkRagdollOff::enter_);
BOTW_EXPORT(0x0221b260, &ForkRagdollOff::calc_);

} // namespace uking::action
