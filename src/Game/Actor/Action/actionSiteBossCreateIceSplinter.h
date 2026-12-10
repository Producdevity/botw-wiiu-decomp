// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SiteBossCreateIceSplinter : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mASName_s{};
    gptr<be<s32>> mIgnitionNum_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossCreateIceSplinter, mASName_s, 0x10);
        BOTW_CHECK_OFFSET(SiteBossCreateIceSplinter, mIgnitionNum_d, 0x18);
    }
};
BOTW_CHECK_SIZE(SiteBossCreateIceSplinter, 0x1c);

} // namespace uking::action
