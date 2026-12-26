// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GanonBeastASPlayFromActiveWp : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x18);
    sead::SafeString mASName_s{};
    gptr<void> mWeakPointActiveFlag_a{};
    sead::FixedSafeString<32> mFullASName{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonBeastASPlayFromActiveWp, mASName_s, 0x28);
        BOTW_CHECK_OFFSET(GanonBeastASPlayFromActiveWp, mWeakPointActiveFlag_a, 0x30);
        BOTW_CHECK_OFFSET(GanonBeastASPlayFromActiveWp, mFullASName, 0x34);
    }
};
BOTW_CHECK_SIZE(GanonBeastASPlayFromActiveWp, 0x60);

} // namespace uking::action
