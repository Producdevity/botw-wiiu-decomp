// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class Horse : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void calc_();
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& message);

  private:
    static void sendDeathRequest_(void* horse, s32 param_a, s32 param_b);
    bool isChildNamed_(const char* name) const;
    bool isChildNamedExact_(const char* name) const;
    void changeChildWithS32_(const char* child_name, const char* param_name, s32 value);
    void changeChildWithBool_(const char* child_name, const char* param_name, bool value);
    void updateRidingAndStateFlags_(void* horse, void* horse_ai_state, bool flag_25);
    bool tryEnterDeath_(void* horse, void* horse_ai_state);
    bool tryHandleAbyssAndSwim_(void* horse, bool flag_25, u8 state_byte);
    bool tryHandleFreezeAndShock_(void* horse, u8 state_byte);
    bool tryHandleFall_(void* horse, void* horse_ai_state, const void* prev_as);
    void updatePostWaitOrUnmount_(void* horse_ai_state, const void* prev_as);

  protected:
    gptr<const be<f32>> mDistanceFall_s{};
    gptr<const be<f32>> mDistanceFallDie_s{};
    u8 mFlags28{};
    u8 mPad29[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(Horse, mDistanceFall_s, 0x20);
        BOTW_CHECK_OFFSET(Horse, mDistanceFallDie_s, 0x24);
        BOTW_CHECK_OFFSET(Horse, mFlags28, 0x28);
    }
};
BOTW_CHECK_SIZE(Horse, 0x2c);

} // namespace uking::ai
