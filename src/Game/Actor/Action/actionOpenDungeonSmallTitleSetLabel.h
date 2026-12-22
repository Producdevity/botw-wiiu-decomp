// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OpenDungeonSmallTitleSetLabel : public ksys::act::ai::Action {
  public:
    static OpenDungeonSmallTitleSetLabel* construct(OpenDungeonSmallTitleSetLabel* self,
                                                    const InitArg* arg);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mMstxt_s{};
    sead::SafeString mSubMstxt_d{};
    sead::SafeString mLabelName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OpenDungeonSmallTitleSetLabel, mMstxt_s, 0x10);
        BOTW_CHECK_OFFSET(OpenDungeonSmallTitleSetLabel, mSubMstxt_d, 0x18);
        BOTW_CHECK_OFFSET(OpenDungeonSmallTitleSetLabel, mLabelName_d, 0x20);
    }
};
BOTW_CHECK_SIZE(OpenDungeonSmallTitleSetLabel, 0x28);

} // namespace uking::action
