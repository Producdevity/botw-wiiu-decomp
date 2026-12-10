// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OpenDungeonSmallTitle : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mMstxt_s{};
    sead::SafeString mSubMstxt_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OpenDungeonSmallTitle, mMstxt_s, 0x10);
        BOTW_CHECK_OFFSET(OpenDungeonSmallTitle, mSubMstxt_d, 0x18);
    }
};
BOTW_CHECK_SIZE(OpenDungeonSmallTitle, 0x20);

} // namespace uking::action
