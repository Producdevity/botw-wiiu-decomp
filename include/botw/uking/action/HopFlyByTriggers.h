#ifndef BOTW_UKING_ACTION_HOP_FLY_BY_TRIGGERS_H
#define BOTW_UKING_ACTION_HOP_FLY_BY_TRIGGERS_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Action.h"

namespace uking {
namespace action {

class HopFlyByTriggers : public ksys::act::ai::Action {
  public:
    explicit HopFlyByTriggers(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~HopFlyByTriggers();

    virtual void leave_();

    unsigned char unknown_10[0x10];
    unsigned char mRegion_20[8];
};
BOTW_CHECK_SIZE(HopFlyByTriggers, 0x28);

} // namespace action
} // namespace uking

#endif
