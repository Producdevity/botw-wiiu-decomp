// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolemReaction.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

GolemReaction* GolemReaction::construct(GolemReaction* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<GolemReaction*>(kOperatorNew, 0xb4u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x10103178u);

    fieldAt<be<u32>>(self, 0x20u) = 0u;
    fieldAt<be<u32>>(self, 0x24u) = 0u;
    fieldAt<be<u32>>(self, 0x28u) = 0u;
    for (u32 off = 0x2cu; off <= 0x84u; off += 8u) {
        fieldAt<be<u32>>(self, off) = 0x10263a00u;
        fieldAt<be<u32>>(self, off + 4u) = 0x10263910u;
    }

    const u32 actor_raw = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x8cu) = 0u;
    fieldAt<u8>(self, 0x94u) = 1u;
    fieldAt<be<u32>>(self, 0x90u) = 0u;

    const u32 val_2f7c = static_cast<u32>(botw::global_at<be<u32>, 0x10102f7cu>());
    fieldAt<be<u32>>(self, 0x98u) = actor_raw;
    fieldAt<be<u32>>(self, 0x9cu) = val_2f7c;
    fieldAt<be<u32>>(self, 0xa0u) = val_2f7c;
    fieldAt<be<u32>>(self, 0xa4u) = val_2f7c;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xa8u);
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool GolemReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c290u, 0x1048c294u, 0x10102ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10102ed4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10102ec4u>>(type);
}

bool GolemReaction::init_(sead::Heap* heap) { return true; }

void GolemReaction::loadParams_() {
    getStaticParam(&mClimbLimitTime_s, "ClimbLimitTime");
    getStaticParam(&mClampRestClimbTime_s, "ClampRestClimbTime");
    getStaticParam(&mIgnoreBombTime_s, "IgnoreBombTime");
    getStaticParam(&mRightArmTgtBodyName_s, "RightArmTgtBodyName");
    getStaticParam(&mLeftArmTgtBodyName_s, "LeftArmTgtBodyName");
    getStaticParam(&mBreakArmLXLinkKey_s, "BreakArmLXLinkKey");
    getStaticParam(&mBodyArmLName1_s, "BodyArmLName1");
    getStaticParam(&mBodyArmLName2_s, "BodyArmLName2");
    getStaticParam(&mChmArmLName_s, "ChmArmLName");
    getStaticParam(&mArmLMaterialName_s, "ArmLMaterialName");
    getStaticParam(&mBreakArmRXLinkKey_s, "BreakArmRXLinkKey");
    getStaticParam(&mBodyArmRName1_s, "BodyArmRName1");
    getStaticParam(&mBodyArmRName2_s, "BodyArmRName2");
    getStaticParam(&mChmArmRName_s, "ChmArmRName");
    getStaticParam(&mArmRMaterialName_s, "ArmRMaterialName");
    getAITreeVariable(&mGolemClimbedTime_a, "GolemClimbedTime");
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

BOTW_EXPORT(0x0265e570, &GolemReaction::construct);
BOTW_EXPORT(0x026601b8, &GolemReaction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0265e840, &GolemReaction::init_);
BOTW_EXPORT(0x0265fc90, &GolemReaction::loadParams_);

} // namespace uking::ai
