#ifndef BOTW_UKING_ACTION_FORK_WEAPON_SHOCK_WAVE_H
#define BOTW_UKING_ACTION_FORK_WEAPON_SHOCK_WAVE_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Action.h"

namespace uking {
namespace action {

class ForkWeaponShockWave : public ksys::act::ai::Action {
  public:
    explicit ForkWeaponShockWave(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~ForkWeaponShockWave();

    virtual void enter_(ksys::act::ai::InlineParamPack* params);

    unsigned char unknown_10[0x14];
    bool mFlag_24;
    unsigned char unknown_25[3];
};
BOTW_CHECK_SIZE(ForkWeaponShockWave, 0x28);

} // namespace action
} // namespace uking

#endif
