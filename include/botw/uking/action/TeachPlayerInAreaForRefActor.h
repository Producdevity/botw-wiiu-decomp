#ifndef BOTW_UKING_ACTION_TEACH_PLAYER_IN_AREA_FOR_REF_ACTOR_H
#define BOTW_UKING_ACTION_TEACH_PLAYER_IN_AREA_FOR_REF_ACTOR_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Action.h"

namespace uking {
namespace action {

class TeachPlayerInAreaForRefActor : public ksys::act::ai::Action {
  public:
    explicit TeachPlayerInAreaForRefActor(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~TeachPlayerInAreaForRefActor();

    virtual void enter_(ksys::act::ai::InlineParamPack* params);

    unsigned char unknown_10[4];
    signed char mFlag_14;
    unsigned char unknown_15[0x33];
};
BOTW_CHECK_SIZE(TeachPlayerInAreaForRefActor, 0x48);

} // namespace action
} // namespace uking

#endif
