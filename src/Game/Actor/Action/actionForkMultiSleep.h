// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkMultiSleep : public ksys::act::ai::Action {
  public:
    static void destroy(ForkMultiSleep* self, u32 flags);
    bool init_(sead::Heap* heap);

    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mNum_s{};
    sead::SafeString mPartsBaseName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ForkMultiSleep, mNum_s, 0x10);
        BOTW_CHECK_OFFSET(ForkMultiSleep, mPartsBaseName_s, 0x14);
    }
};
BOTW_CHECK_SIZE(ForkMultiSleep, 0x1c);

} // namespace uking::action
