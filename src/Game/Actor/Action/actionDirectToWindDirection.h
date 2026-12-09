// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DirectToWindDirection : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<f32>> mRotMax_s{};
    gptr<const sead::Vector3f> mFrontDir_s{};
    gptr<const sead::Vector3f> mUpDir_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DirectToWindDirection, mRotSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(DirectToWindDirection, mRotMax_s, 0x14);
        BOTW_CHECK_OFFSET(DirectToWindDirection, mFrontDir_s, 0x18);
        BOTW_CHECK_OFFSET(DirectToWindDirection, mUpDir_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(DirectToWindDirection, 0x20);

} // namespace uking::action
