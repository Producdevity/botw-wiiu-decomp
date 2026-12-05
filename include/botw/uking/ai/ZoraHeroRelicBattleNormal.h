#ifndef BOTW_UKING_AI_ZORA_HERO_RELIC_BATTLE_NORMAL_H
#define BOTW_UKING_AI_ZORA_HERO_RELIC_BATTLE_NORMAL_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Ai.h"

namespace uking {
namespace ai {

class ZoraHeroRelicBattleNormal : public ksys::act::ai::Ai {
  public:
    explicit ZoraHeroRelicBattleNormal(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~ZoraHeroRelicBattleNormal();

    virtual bool init_(sead::Heap* heap);

    unsigned char unknown_20[0x5c];
    int mIndex_7c;
    unsigned char unknown_80[0xc];
};
BOTW_CHECK_SIZE(ZoraHeroRelicBattleNormal, 0x8c);

} // namespace ai
} // namespace uking

#endif
