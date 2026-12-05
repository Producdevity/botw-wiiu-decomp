#ifndef BOTW_UKING_ACTION_FORK_ALWAYS_ROT_DOWN_GR_H
#define BOTW_UKING_ACTION_FORK_ALWAYS_ROT_DOWN_GR_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Action.h"

namespace uking {
namespace action {

class ForkAlwaysRotDownGr : public ksys::act::ai::Action {
  public:
    explicit ForkAlwaysRotDownGr(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~ForkAlwaysRotDownGr();

    virtual void leave_();

    unsigned char unknown_10[0x20];
};
BOTW_CHECK_SIZE(ForkAlwaysRotDownGr, 0x30);

} // namespace action
} // namespace uking

#endif
