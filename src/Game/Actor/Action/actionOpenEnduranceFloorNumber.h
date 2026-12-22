// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OpenEnduranceFloorNumber : public ksys::act::ai::Action {
  public:
    static OpenEnduranceFloorNumber* construct(OpenEnduranceFloorNumber* self, const InitArg* arg);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mMstxt_s{};
    sead::SafeString mSubMstxt_d{};
    sead::SafeString mLabelName_d{};
    sead::SafeString mGameDataIntFloorNum_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OpenEnduranceFloorNumber, mMstxt_s, 0x10);
        BOTW_CHECK_OFFSET(OpenEnduranceFloorNumber, mSubMstxt_d, 0x18);
        BOTW_CHECK_OFFSET(OpenEnduranceFloorNumber, mLabelName_d, 0x20);
        BOTW_CHECK_OFFSET(OpenEnduranceFloorNumber, mGameDataIntFloorNum_d, 0x28);
    }
};
BOTW_CHECK_SIZE(OpenEnduranceFloorNumber, 0x30);

} // namespace uking::action
