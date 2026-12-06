#include "botw/teardown.h"
#include "botw/object_handle_pair.h"

extern "C" void fn_03b88260(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03b882d8(void* p) { return false; }

extern "C" int data_1047f01c;

extern "C" int fn_03b882e0() { return data_1047f01c; }

extern "C" int fn_03b882ec(void* p) { return 30; }

extern "C" void fn_030bc668(void* object, unsigned flags);

extern "C" void fn_03b88304(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030bc668, 4, 2>(object, release_flags);
}

extern "C" ObjectHandlePair fn_03b88358(void* owner, void* key) {
    ObjectHandlePair result;
    result.object = 0;
    result.token = 0;
    fn_03ba0660(owner, key, &result);
    return result;
}

extern "C" void fn_03b883a8(void* owner, void* key, ObjectHandlePair* result);

extern "C" ObjectHandlePair fn_03b88404(void* owner, void* key) {
    ObjectHandlePair result;
    result.object = 0;
    result.token = 0;
    fn_03b883a8(owner, key, &result);
    return result;
}

namespace {
struct InferredInner {
    unsigned char unknown_0[12];
    char* value;
};

struct InferredObject {
    unsigned char unknown_0[24];
    InferredInner* inner;
};
} // namespace

extern "C" char* fn_03b884e8(void* context) {
    const InferredObject* object = static_cast<const InferredObject*>(context);
    return object->inner->value;
}

extern "C" char* fn_03b884e8(void* context);

extern "C" char* fn_03b884f4(void* context) { return fn_03b884e8(context) + 24; }

typedef void (*Method)(void*, void*, int, int);

struct ReadyFlagged;

extern "C" int fn_03b9b7c0(void* source, void* value);

extern "C" ReadyFlagged* fn_03b9e7e0(void* source);

namespace {
struct Table {
    char unknown_0[0x54];
    Method method_54;
};

struct SourceMethodForwardTarget {
    char unknown_0[0x18];
    void* source_18;
    char unknown_1c[0x44];
    Table* table_60;
};
} // namespace

extern "C" void fn_03b88744(void* object, void* value, int flags) {
    SourceMethodForwardTarget* view = static_cast<SourceMethodForwardTarget*>(object);
    Method method = view->table_60->method_54;
    method(object, value, fn_03b9b7c0(fn_03b9e7e0(view->source_18), value), flags);
}
