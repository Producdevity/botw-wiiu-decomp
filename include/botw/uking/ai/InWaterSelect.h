#ifndef BOTW_UKING_AI_IN_WATER_SELECT_H
#define BOTW_UKING_AI_IN_WATER_SELECT_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Ai.h"

namespace uking {
namespace ai {

class InWaterSelect : public ksys::act::ai::Ai {
  public:
    explicit InWaterSelect(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~InWaterSelect();

    virtual void enter_(ksys::act::ai::InlineParamPack* params);

    unsigned char unknown_20[0x10];
};
BOTW_CHECK_SIZE(InWaterSelect, 0x30);

} // namespace ai
} // namespace uking

#endif
