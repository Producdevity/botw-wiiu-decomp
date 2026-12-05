#ifndef BOTW_UKING_AI_STONE_BALL_B_ROOT_H
#define BOTW_UKING_AI_STONE_BALL_B_ROOT_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Ai.h"

namespace uking {
namespace ai {

class StoneBall_BRoot : public ksys::act::ai::Ai {
  public:
    explicit StoneBall_BRoot(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~StoneBall_BRoot();

    virtual void calc_();

    unsigned char unknown_20[0x1c];
    float mValue_3c;
};
BOTW_CHECK_SIZE(StoneBall_BRoot, 0x40);

} // namespace ai
} // namespace uking

#endif
