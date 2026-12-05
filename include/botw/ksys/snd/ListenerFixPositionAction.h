#ifndef BOTW_KSYS_SND_LISTENER_FIX_POSITION_ACTION_H
#define BOTW_KSYS_SND_LISTENER_FIX_POSITION_ACTION_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/Action.h"
#include "botw/safe_string.h"

namespace ksys {
namespace snd {

class ListenerFixPositionAction : public act::ai::Action {
  public:
    explicit ListenerFixPositionAction(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~ListenerFixPositionAction();

    virtual bool oneShot_();
    virtual bool init_(sead::Heap* heap);
    virtual void loadParams_();

    SafeString mFixType_d;
};
BOTW_CHECK_SIZE(ListenerFixPositionAction, 0x18);

} // namespace snd
} // namespace ksys

#endif
