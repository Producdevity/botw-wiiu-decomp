// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class Lifted : public ksys::act::ai::Ai {
  public:
    static Lifted* construct(Lifted* self, const InitArg* arg);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    gptr<const be<bool>> mIsGetItem_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(Lifted, mIsGetItem_s, 0x20); }
};
BOTW_CHECK_SIZE(Lifted, 0x24);

} // namespace uking::ai
