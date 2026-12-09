// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SetPartBind : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

    void leave_();
    bool isChangeable() const;
    bool isFailed() const;
    bool isFinished() const;

  protected:
    sead::SafeString mBaseNodeName_s{};
    sead::SafeString mPartialNodeName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetPartBind, mBaseNodeName_s, 0x20);
        BOTW_CHECK_OFFSET(SetPartBind, mPartialNodeName_s, 0x28);
    }
};
BOTW_CHECK_SIZE(SetPartBind, 0x30);

} // namespace uking::ai
