// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ArmorBindNodeAction : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mBoneName_d{};
    gptr<sead::Vector3f> mPosOffset_d{};
    gptr<sead::Vector3f> mRotOffsetXyz_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ArmorBindNodeAction, mBoneName_d, 0x10);
        BOTW_CHECK_OFFSET(ArmorBindNodeAction, mPosOffset_d, 0x18);
        BOTW_CHECK_OFFSET(ArmorBindNodeAction, mRotOffsetXyz_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(ArmorBindNodeAction, 0x20);

} // namespace uking::action
