#ifndef BOTW_KSYS_ACT_AI_PARAM_PACK_H
#define BOTW_KSYS_ACT_AI_PARAM_PACK_H

#include "botw/check_size.h"
#include "botw/safe_string.h"

namespace ksys {
namespace act {
namespace ai {

class ParamPack {
  public:
    ParamPack();
    ~ParamPack();

    bool getString(SafeString* value, const SafeString& key) const;

    struct Param* mParams;
};
BOTW_CHECK_SIZE(ParamPack, 0x4);

} // namespace ai
} // namespace act
} // namespace ksys

#endif
