// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AreaLocation : public ksys::act::ai::Action {
  public:
    static AreaLocation* construct(AreaLocation* self, const InitArg* arg);

    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mLocationPriority_m{};
    sead::SafeString mMessageID_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AreaLocation, mLocationPriority_m, 0x10);
        BOTW_CHECK_OFFSET(AreaLocation, mMessageID_m, 0x14);
    }
};
BOTW_CHECK_SIZE(AreaLocation, 0x1c);

} // namespace uking::action
