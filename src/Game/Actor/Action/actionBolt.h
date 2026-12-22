// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class Bolt : public ksys::act::ai::Action {
  public:
    static Bolt* construct(Bolt* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    gptr<const be<bool>> mIsNoBindAlive_m{};
    BOTW_PAD(0x14, 0x18);
    be<u32> mMsgData[4]{};
    be<u8> mHasMsg{};
    BOTW_PAD(0x3d, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Bolt, mIsNoBindAlive_m, 0x10);
        BOTW_CHECK_OFFSET(Bolt, mMsgData, 0x2c);
        BOTW_CHECK_OFFSET(Bolt, mHasMsg, 0x3c);
    }
};
BOTW_CHECK_SIZE(Bolt, 0x40);

} // namespace uking::action
