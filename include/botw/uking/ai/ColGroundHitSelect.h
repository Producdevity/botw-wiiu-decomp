#ifndef BOTW_UKING_AI_COL_GROUND_HIT_SELECT_H
#define BOTW_UKING_AI_COL_GROUND_HIT_SELECT_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Ai.h"

namespace uking {
namespace ai {

class ColGroundHitSelect : public ksys::act::ai::Ai {
  public:
    explicit ColGroundHitSelect(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~ColGroundHitSelect();

    virtual bool isFailed() const;
    virtual bool isFinished() const;

    virtual bool init_(sead::Heap* heap);
    virtual void enter_(ksys::act::ai::InlineParamPack* params);
    virtual void leave_();
    virtual void loadParams_();
    virtual void calc_();

    const bool* mIsCheckEachFrame_s;
};
BOTW_CHECK_SIZE(ColGroundHitSelect, 0x24);

} // namespace ai
} // namespace uking

#endif
