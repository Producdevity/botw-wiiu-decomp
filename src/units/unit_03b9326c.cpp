#include "botw/teardown.h"
#include "botw/object_handle_pair.h"

extern "C" void fn_03b91080(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b91094(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_03b910b0(void* p) { return 8; }

extern "C" int data_1047f02c;

extern "C" int fn_03b910b8() { return data_1047f02c; }

extern "C" int fn_03b910c4(void* p) { return 28; }

extern "C" void fn_030bc668(void* object, unsigned flags);

extern "C" void fn_03b910dc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030bc668, 4, 2>(object, release_flags);
}

extern "C" ObjectHandlePair fn_03b91130(void* owner, void* key) {
    ObjectHandlePair result;
    result.object = 0;
    result.token = 0;
    fn_03ba0660(owner, key, &result);
    return result;
}

extern "C" void fn_03ba03d8(void* owner, void* key, ObjectHandlePair* result);

extern "C" ObjectHandlePair fn_03b9117c(void* owner, void* key) {
    ObjectHandlePair result;
    result.object = 0;
    result.token = 0;
    fn_03ba03d8(owner, key, &result);
    return result;
}

extern "C" void fn_03b911c8(void* owner, void* key, ObjectHandlePair* result);

extern "C" ObjectHandlePair fn_03b91224(void* owner, void* key) {
    ObjectHandlePair result;
    result.object = 0;
    result.token = 0;
    fn_03b911c8(owner, key, &result);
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

extern "C" char* fn_03b9140c(void* context) {
    const InferredObject* object = static_cast<const InferredObject*>(context);
    return object->inner->value;
}

extern "C" char* fn_03b9140c(void* context);

extern "C" char* fn_03b91418(void* context) { return fn_03b9140c(context) + 20; }

extern "C" void fn_03b92430(void*, void*);

namespace {
struct ChildReleaseTarget {
    char unknown_0[0x6C];
    void* child;
};
} // namespace

extern "C" void fn_03b92464(void* object) {
    void* child;

    child = static_cast<ChildReleaseTarget*>(object)->child;
    if (child != 0) {
        fn_03b92430(object, child);
        static_cast<ChildReleaseTarget*>(object)->child = 0;
    }
}
