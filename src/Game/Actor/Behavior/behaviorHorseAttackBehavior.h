// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::actor {
struct ModelView;
} // namespace uking::actor

namespace uking::behavior {

struct HorseInfo;

class HorseAttackBehavior : public ksys::act::ai::Behavior {
  public:
    static void destroy(HorseAttackBehavior* self, u32 flags);
    void enter();
    void calc();
    void leave();

  protected:
    /// Attack that the collision of the horse makes.
    enum class Attack : u32 { None, KickBack, Trample, Charge };

    struct AttackSetting {
        Attack mAttack = Attack::None;
        f32 mPowerScale = 1.0f;
        s32 mHitCount = 0;
    };

    AttackSetting findAttack_(const HorseInfo& info) const;
    void startAttack_(const AttackSetting& setting, HorseInfo* info, const actor::ModelView* model);
    void enableAttackBody_(void* body_set, Attack attack, const HorseInfo& info) const;

    gptr<const be<f32>> mChargeAttackOffsetY_s;
    gptr<const u8> mRemoveBodyOnLeave;
    sead::SafeString mAttackBodyName;
    u8 mLeftAnkle[0x20];
    u8 mRightAnkle[0x20];
    u8 mHead[0x20];
    u8 mAttackBone[0x20];
    be<Attack> mAttack;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mChargeAttackOffsetY_s, 0x14);
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mRemoveBodyOnLeave, 0x18);
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mAttackBodyName, 0x1c);
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mLeftAnkle, 0x24);
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mRightAnkle, 0x44);
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mHead, 0x64);
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mAttackBone, 0x84);
        BOTW_CHECK_OFFSET(HorseAttackBehavior, mAttack, 0xa4);
    }
};
BOTW_CHECK_SIZE(HorseAttackBehavior, 0xa8);

} // namespace uking::behavior
