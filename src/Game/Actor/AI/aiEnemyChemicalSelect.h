// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class EnemyChemicalSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

    bool isFinished() const;

    bool isFailed() const;

  protected:
    gptr<const be<bool>> mIsCheckActive_s{};
    sead::SafeString mChmObjName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyChemicalSelect, mIsCheckActive_s, 0x20);
        BOTW_CHECK_OFFSET(EnemyChemicalSelect, mChmObjName_s, 0x24);
    }
};
BOTW_CHECK_SIZE(EnemyChemicalSelect, 0x2c);

} // namespace uking::ai
