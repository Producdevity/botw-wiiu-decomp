#ifndef BOTW_KSYS_ACT_AI_ACTION_H
#define BOTW_KSYS_ACT_AI_ACTION_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/ActionBase.h"

namespace ksys {
namespace act {
namespace ai {

class Action : public ActionBase {
  public:
    explicit Action(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;

    virtual void calc();
    virtual ActionType getType() const { return ActionType_Action; }

    virtual void calc_() {}
};
BOTW_CHECK_SIZE(Action, 0x10);

} // namespace ai
} // namespace act
} // namespace ksys

// Guard and slot of Action's static runtime type info.
extern "C" unsigned data_10485ed4;
extern "C" RuntimeTag data_10486d3c;

#endif
