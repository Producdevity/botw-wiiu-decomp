// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DamageField : public ksys::act::ai::Action {
  public:
    static DamageField* construct(DamageField* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mFieldType_s{};
    gptr<const be<s32>> mRigidSetName_s{};
    gptr<const be<bool>> mIsChangeRigidWorldMode_s{};
    gptr<const be<bool>> mIsUseCollisionInfo_s{};
    sead::SafeString mRigidBodyName_s{};
    sead::SafeString mCollisionInfoName_s{};
    BOTW_PAD(0x30, 0x14);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DamageField, mFieldType_s, 0x10);
        BOTW_CHECK_OFFSET(DamageField, mRigidSetName_s, 0x14);
        BOTW_CHECK_OFFSET(DamageField, mIsChangeRigidWorldMode_s, 0x18);
        BOTW_CHECK_OFFSET(DamageField, mIsUseCollisionInfo_s, 0x1c);
        BOTW_CHECK_OFFSET(DamageField, mRigidBodyName_s, 0x20);
        BOTW_CHECK_OFFSET(DamageField, mCollisionInfoName_s, 0x28);
    }
};
BOTW_CHECK_SIZE(DamageField, 0x44);

} // namespace uking::action
