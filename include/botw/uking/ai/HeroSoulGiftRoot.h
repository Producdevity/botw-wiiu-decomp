#ifndef BOTW_UKING_AI_HERO_SOUL_GIFT_ROOT_H
#define BOTW_UKING_AI_HERO_SOUL_GIFT_ROOT_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Ai.h"

namespace uking {
namespace ai {

class HeroSoulGiftRoot : public ksys::act::ai::Ai {
  public:
    explicit HeroSoulGiftRoot(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~HeroSoulGiftRoot();

    virtual void leave_();

    unsigned char unknown_20[0x44];
};
BOTW_CHECK_SIZE(HeroSoulGiftRoot, 0x64);

} // namespace ai
} // namespace uking

#endif
