#include "botw/ghs_intrinsics.h"
#include "botw/ksys/snd/ListenerFixPositionAction.h"
#include "botw/runtime_tag_query.h"
#include "botw/safe_string.h"

using ksys::Message;
using ksys::MessageAck;
using ksys::act::ai::Action;
using ksys::act::ai::ActionBase;
using ksys::act::ai::ActionType;
using ksys::act::ai::ParamPack;
using ksys::snd::ListenerFixPositionAction;

extern "C" void* fn_0308e578(unsigned size);
extern "C" void fn_0308e6d0(void* memory);
extern "C" void* fn_0379468c(void*, const void*);
extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" const unsigned char data_102d215c[];
extern "C" const unsigned char data_10263910;
extern "C" const unsigned char data_10263a00[];

extern "C" unsigned data_1048fe10;
extern "C" RuntimeTag data_10494054;
extern "C" const RuntimeVTable data_102d2138;
extern "C" const RuntimeVTable data_102d2128;
extern "C" const RuntimeVTable data_102d2118;

typedef runtime_tag_query::Token<&data_1048fe10, &data_10494054, &data_102d2138>
    ListenerFixPositionActionTypeInfo;
typedef runtime_tag_query::Token<&data_10485ed4, &data_10486d3c, &data_102d2128> ActionTypeInfo;
typedef runtime_tag_query::Token<&data_10485ed0, &data_10486d38, &data_102d2118> ActionBaseTypeInfo;

// ListenerFixPositionAction::ListenerFixPositionAction(const InitArg&). The checker cannot bind
// GHS __vtbl symbols yet, so the constructor is written out as GHS emits it: allocate when this is
// null, construct the base, store the vtable pointer (after ActionBase's fields), then default
// construct mFixType_d.
extern "C" void* fn_035038f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ListenerFixPositionAction));
        if (!storage)
            return storage;
    }
    const void* initArg = arg;
    fn_0379468c(storage, initArg);
    ListenerFixPositionAction* action = static_cast<ListenerFixPositionAction*>(storage);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(action) + 0xc) = data_102d215c;
    SafeString* fixType = &action->mFixType_d;
    if (!fixType) {
        fixType = static_cast<SafeString*>(fn_0308e578(sizeof(SafeString)));
        if (!fixType)
            return storage;
    }
    {
        fixType->vtable = &data_10263910;
        fixType->string = reinterpret_cast<const char*>(data_10263a00);
    }
    return storage;
}

// ListenerFixPositionAction::~ListenerFixPositionAction, deleting form.
extern "C" void fn_03503984(ListenerFixPositionAction* action, unsigned flags) {
    const unsigned deleteFlags = flags;
    __schedule_barrier();
    if (action) {
        fn_030eb73c(&action->mParams, 2);
        if (deleteFlags & 1)
            fn_0308e6d0(action);
    }
}

inline bool ListenerFixPositionAction::init_(sead::Heap* heap) { return Action::init_(heap); }

extern "C" bool fn_03503ae4(ListenerFixPositionAction* action, sead::Heap* heap) {
    return action->ListenerFixPositionAction::init_(heap);
}

extern "C" bool fn_03503cdc(const ActionBase* action) { return action->ActionBase::isFailed(); }

extern "C" bool fn_03503ce8(const ActionBase* action) { return action->ActionBase::isFinished(); }

extern "C" bool fn_03503cf4(const ActionBase* action) { return action->ActionBase::isChangeable(); }

extern "C" bool fn_03503d00(ActionBase* action) { return action->ActionBase::hasPreDeleteCb(); }

extern "C" bool fn_03503d08(ActionBase* action) {
    return action->ActionBase::hasUpdateForPreDeleteCb();
}

extern "C" bool fn_03503d18(ActionBase* action, const Message& message) {
    return action->ActionBase::handleMessage_(message);
}

extern "C" bool fn_03503d20(ActionBase* action, const MessageAck& ack) {
    return action->ActionBase::handleAck_(ack);
}

extern "C" bool fn_03503d28(ActionBase* action) { return action->ActionBase::updateForPreDelete(); }

extern "C" ActionBase* fn_03503d34(ActionBase* action, const SafeString& name) {
    return action->ActionBase::changeChildLater(name);
}

extern "C" int fn_03503d3c(const ActionBase* action) {
    return action->ActionBase::getNumChildren();
}

extern "C" bool fn_03503d44(ActionBase* action, const ksys::AIDefSet& set, sead::Heap* heap) {
    return action->ActionBase::initChildren(set, heap);
}

extern "C" ActionBase* fn_03503d4c(const ActionBase* action) {
    return action->ActionBase::getCurrentChild();
}

extern "C" bool fn_03503d54(ActionBase* action, ActionBase* other, const SafeString& context) {
    return action->ActionBase::reenter(other, context);
}

extern "C" void fn_03503d68(ActionBase* action) { action->ActionBase::postLeave(); }

extern "C" ActionBase* fn_03503d6c(const ActionBase* action, int index) {
    return action->ActionBase::getChild(index);
}

extern "C" ActionType fn_03503f28(const Action* action) { return action->Action::getType(); }

// ListenerFixPositionAction::checkDerivedRuntimeTypeInfo, with the Action and ActionBase checks
// inlined.
extern "C" bool fn_03503f30(const ListenerFixPositionAction* action, const RuntimeTag* type) {
    if (type == &ListenerFixPositionActionTypeInfo::get())
        return true;
    return type == &ActionTypeInfo::get() ? 1u : (type == &ActionBaseTypeInfo::get()) & 0xffu;
}
