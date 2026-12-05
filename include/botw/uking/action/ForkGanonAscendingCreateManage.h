#ifndef BOTW_UKING_ACTION_FORK_GANON_ASCENDING_CREATE_MANAGE_H
#define BOTW_UKING_ACTION_FORK_GANON_ASCENDING_CREATE_MANAGE_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Action.h"

namespace uking {
namespace action {

class ForkGanonAscendingCreateManage : public ksys::act::ai::Action {
  public:
    explicit ForkGanonAscendingCreateManage(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~ForkGanonAscendingCreateManage();

    virtual bool updateForPreDelete();

    unsigned char unknown_10[0xc];
    unsigned char mRegion_1c[0x64];
};
BOTW_CHECK_SIZE(ForkGanonAscendingCreateManage, 0x80);

} // namespace action
} // namespace uking

#endif
