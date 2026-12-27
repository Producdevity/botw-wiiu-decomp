// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class NPCBuyHorse : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

  protected:
    u8 mFlag10{};
    BOTW_PAD(0x11, 0x03);
    sead::Vector3f mVec14{};
    BOTW_PAD(0x20, 0x24);
    gptr<void> mEventBindUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCBuyHorse, mFlag10, 0x10);
        BOTW_CHECK_OFFSET(NPCBuyHorse, mVec14, 0x14);
        BOTW_CHECK_OFFSET(NPCBuyHorse, mEventBindUnit_a, 0x44);
    }
};
BOTW_CHECK_SIZE(NPCBuyHorse, 0x48);

} // namespace uking::action
