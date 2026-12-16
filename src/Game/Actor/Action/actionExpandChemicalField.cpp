// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionExpandChemicalField.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ExpandChemSubView {
    BOTW_PAD(0x00, 0x10);
    be<u32> mFlags10{};
};
BOTW_CHECK_OFFSET(ExpandChemSubView, mFlags10, 0x10);

struct ExpandChemActorView {
    BOTW_PAD(0x000, 0x364);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0x48);
    gptr<ExpandChemSubView> mSub3b0{};
};
BOTW_CHECK_OFFSET(ExpandChemActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(ExpandChemActorView, mSub3b0, 0x3b0);

} // namespace

void ExpandChemicalField::leave_() {
    if (detail::readBool(*detail::ptrOf(mIsUseAtCollision_m))) {
        botw::abi::call<void>(0x02c19cc4u, detail::ptrOf(mActor));
    }
    auto* actor = reinterpret_cast<ExpandChemActorView*>(detail::ptrOf(mActor));
    if (auto* sub = detail::ptrOf(actor->mSub3b0)) {
        sub->mFlags10 = static_cast<u32>(sub->mFlags10) & ~0x40u;
        actor->mFlags364 = static_cast<u32>(actor->mFlags364) & ~0x2000u;
    }

    if (auto* h = detail::ptrOf(mHandleA)) {
        if (static_cast<u32>(h->mId) == static_cast<u32>(mHandleAId)) {
            auto* sys = detail::ptrOf(h->mSystem);
            const u32 p1 = static_cast<u32>(*detail::ptrOf(h->mParamPtr));
            botw::abi::call<void>(0x03b9f470u, sys, detail::globalPtr(0x10045080u), p1);
            auto* h2 = detail::ptrOf(mHandleA);
            const u32 p2 = static_cast<u32>(*detail::ptrOf(h2->mParamPtr));
            botw::abi::call<void>(0x03ba12a8u, sys, h2, detail::globalPtr(0x10045080u), p2);
            botw::abi::call<void>(0x03b95c88u, detail::ptrOf(mHandleA));
        }
    }
    if (auto* h = detail::ptrOf(mHandleB)) {
        if (static_cast<u32>(h->mId) == static_cast<u32>(mHandleBId)) {
            auto* sys = detail::ptrOf(h->mSystem);
            const u32 p1 = static_cast<u32>(*detail::ptrOf(h->mParamPtr));
            botw::abi::call<void>(0x03b9f470u, sys, detail::globalPtr(0x100450a4u), p1);
            auto* h2 = detail::ptrOf(mHandleB);
            const u32 p2 = static_cast<u32>(*detail::ptrOf(h2->mParamPtr));
            botw::abi::call<void>(0x03ba12a8u, sys, h2, detail::globalPtr(0x100450a4u), p2);
            botw::abi::call<void>(0x03b95c88u, detail::ptrOf(mHandleB));
        }
    }
}

void ExpandChemicalField::loadParams_() {
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackAttr_m, "AttackAttr");
    getMapUnitParam(&mAttackType_m, "AttackType");
    getMapUnitParam(&mCutGrassType_m, "CutGrassType");
    getMapUnitParam(&mAttackTarget_m, "AttackTarget");
    getMapUnitParam(&mAttackDirType_m, "AttackDirType");
    getMapUnitParam(&mScaleTime_m, "ScaleTime");
    getMapUnitParam(&mIsReuseActor_m, "IsReuseActor");
    getMapUnitParam(&mIsUseAtCollision_m, "IsUseAtCollision");
    getMapUnitParam(&mXLinkKey_m, "XLinkKey");
}

bool ExpandChemicalField::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885e8u, 0x104885ecu, 0x10045070u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10045030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10045020u>>(type);
}

BOTW_EXPORT(0x021caf00, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021cb734, &ExpandChemicalField::leave_);
BOTW_EXPORT(0x021cb870, &ExpandChemicalField::loadParams_);
BOTW_EXPORT(0x021cbad8, &ExpandChemicalField::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
