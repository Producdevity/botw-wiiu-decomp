#ifndef BOTW_UKING_AI_EVENT_TAG_ROOT_AI_H
#define BOTW_UKING_AI_EVENT_TAG_ROOT_AI_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Ai.h"

namespace uking {
namespace ai {

class EventTagRootAI : public ksys::act::ai::Ai {
  public:
    explicit EventTagRootAI(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~EventTagRootAI();

    unsigned char unknown_20[0x28];
    signed char mFlag_48;
    unsigned char unknown_49[3];
};
BOTW_CHECK_SIZE(EventTagRootAI, 0x4c);

} // namespace ai
} // namespace uking

#endif
