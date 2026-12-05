#ifndef BOTW_UKING_ACTION_AIR_OCTA_MOVE_BASE_H
#define BOTW_UKING_ACTION_AIR_OCTA_MOVE_BASE_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Action.h"

namespace uking {
namespace action {

class AirOctaMoveBase : public ksys::act::ai::Action {
  public:
    explicit AirOctaMoveBase(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~AirOctaMoveBase();

    virtual void leave_();

    unsigned char unknown_10[0x14];
    float mValue_24;
    unsigned char unknown_28[0x24];
    unsigned char mRegionA_4c[0x74];
    unsigned char mRegionB_c0[0x74];
    int mFlags_134;
};
BOTW_CHECK_SIZE(AirOctaMoveBase, 0x138);

} // namespace action
} // namespace uking

#endif
