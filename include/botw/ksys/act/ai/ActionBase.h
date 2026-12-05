#ifndef BOTW_KSYS_ACT_AI_ACTION_BASE_H
#define BOTW_KSYS_ACT_AI_ACTION_BASE_H

#include "botw/check_size.h"
#include "botw/ksys/act/ai/ParamPack.h"
#include "botw/runtime_tag_query.h"
#include "botw/safe_string.h"

struct BufferedSafeString;

namespace sead {
class Heap;
}

namespace ksys {

class Message;
class MessageAck;
struct AIDefSet;

namespace act {

class Actor;

namespace ai {

class InlineParamPack;
class ParamNameTypePairs;

enum ActionType {
    ActionType_AI = 0,
    ActionType_Action = 1,
};

// Base of actions and AIs. GHS places the vtable pointer after the fields, at 0xc.
class ActionBase {
  public:
    struct InitArg {
        Actor* actor;
        int def_idx;
        int root_idx;
    };

    enum Flag {
        Flag_Finished = 0x1,
        Flag_Failed = 0x2,
        Flag_Changeable = 0x4,
        Flag_TriggerAction = 0x8,
        Flag_DynamicParamChild = 0x10,
        Flag_20 = 0x20,
        Flag_40 = 0x40,
        Flag_80 = 0x80,
    };

    explicit ActionBase(const InitArg& arg);

    virtual bool checkDerivedRuntimeTypeInfo(const RuntimeTag* type) const;
    virtual const RuntimeTag* getRuntimeTypeInfo() const;
    virtual ~ActionBase() {}

    virtual bool isFailed() const { return (mFlags & Flag_Failed) != 0; }
    virtual bool isFinished() const { return (mFlags & Flag_Finished) != 0; }
    virtual bool isChangeable() const { return (mFlags & Flag_Changeable) != 0; }

    virtual bool hasPreDeleteCb() { return false; }
    virtual bool hasUpdateForPreDeleteCb() { return false; }

    virtual void applyParams() {}

    virtual bool oneShot_() { return true; }
    virtual bool init_(sead::Heap* heap) { return true; }
    virtual void enter_(InlineParamPack* params) {}
    virtual bool reenter_(ActionBase* other, bool x);
    virtual void leave_() {}
    virtual void loadParams_() {}
    virtual bool handleMessage_(const Message& message) { return false; }
    virtual bool handleAck_(const MessageAck& ack) { return false; }

    virtual bool updateForPreDelete() { return true; }
    virtual void onPreDelete() {}
    virtual void calc() {}
    virtual void getCurrentName(BufferedSafeString* name, ActionBase* last) const;

    virtual ActionBase* changeChildLater(const SafeString& name) { return 0; }
    virtual void getParams(ParamNameTypePairs* pairs, bool update_use_count) const;
    virtual int getNumChildren() const { return 0; }
    virtual bool initChildren(const AIDefSet& set, sead::Heap* heap) { return true; }
    virtual ActionBase* getCurrentChild() const { return 0; }

    virtual ActionType getType() const = 0;

    virtual bool reenter(ActionBase* other, const SafeString& context) {
        return reenter_(other, false);
    }

    virtual void postLeave() {}

    virtual ActionBase* getChild(int index) const { return 0; }

    Actor* mActor;
    ParamPack mParams;
    short mDefinitionIdx;
    signed char mRootIdx;
    unsigned char mFlags;
};
BOTW_CHECK_SIZE(ActionBase, 0x10);

} // namespace ai
} // namespace act
} // namespace ksys

// Guard and slot of ActionBase's static runtime type info; each translation unit stores its own
// copy of the type info vtable.
extern "C" unsigned data_10485ed0;
extern "C" RuntimeTag data_10486d38;

#endif
