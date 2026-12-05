#ifndef BOTW_UKING_AI_PLAYER_BARRIER_BLOW_H
#define BOTW_UKING_AI_PLAYER_BARRIER_BLOW_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Ai.h"

namespace uking {
namespace ai {

class PlayerBarrierBlow : public ksys::act::ai::Ai {
  public:
    explicit PlayerBarrierBlow(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~PlayerBarrierBlow();
};

} // namespace ai
} // namespace uking

#endif
