#include "botw/ksys/act/ai/ActionBase.h"
#include "botw/safe_string.h"

using ksys::act::ai::ActionBase;
using ksys::act::ai::ParamPack;

extern "C" bool fn_030e9e50(void* object, const void* key);

typedef bool (ParamPack::*StringGetter)(SafeString* value, const SafeString& key) const;

struct SafeStringAssignEntry {
    int offset;
    SafeString* (*function)(SafeString* string, const SafeString* other);
};

// ActionBase::getDynamicParamImpl<sead::SafeString>.
extern "C" bool fn_03503d74(const ActionBase* self, SafeString* value, const SafeString& key,
                            StringGetter getter, const SafeString* defaultValue) {
    const ActionBase* action = self;
    for (;;) {
        if ((action->mFlags >> 7) & 1) {
            for (int i = 0, n = action->getNumChildren(); i < n; ++i) {
                if (fn_03503d74(action->getChild(i), value, key, getter, defaultValue))
                    return true;
            }
            fn_030e9e50(const_cast<ActionBase*>(self), &key);
            static_cast<const SafeStringAssignEntry*>(value->vtable)[2].function(value,
                                                                                 defaultValue);
            return false;
        }
        if ((action->mParams.*getter)(value, key))
            return true;
        if (!((action->mFlags >> 4) & 1))
            break;
        action = action->getCurrentChild();
        if (!action)
            break;
    }
    fn_030e9e50(const_cast<ActionBase*>(self), &key);
    static_cast<const SafeStringAssignEntry*>(value->vtable)[2].function(value, defaultValue);
    return false;
}
