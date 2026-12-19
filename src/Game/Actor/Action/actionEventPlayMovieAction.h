// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventPlayMovieAction : public ksys::act::ai::Action {
  public:
    static EventPlayMovieAction* construct(EventPlayMovieAction* self, const InitArg* arg);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::SafeString mFileName_d{};
    BOTW_PAD(0x18, 0x48);

    static void checkOffsets_() { BOTW_CHECK_OFFSET(EventPlayMovieAction, mFileName_d, 0x10); }
};
BOTW_CHECK_SIZE(EventPlayMovieAction, 0x60);

} // namespace uking::action
