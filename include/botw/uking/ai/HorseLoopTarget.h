#ifndef BOTW_UKING_AI_HORSE_LOOP_TARGET_H
#define BOTW_UKING_AI_HORSE_LOOP_TARGET_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Ai.h"

namespace uking {
namespace ai {

class HorseLoopTarget : public ksys::act::ai::Ai {
  public:
    explicit HorseLoopTarget(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~HorseLoopTarget();
};

} // namespace ai
} // namespace uking

#endif
