#include "botw/teardown.h"

extern "C" void fn_03b56288(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03b562ac(void* self, void** outItem, int* outCount) {
    void* context = *(void**)((char*)*(void**)((char*)self + 8) + 0x10C);
    void* item;
    if (*(unsigned char*)((char*)context + 0x752) != 0 ||
        *(int*)((char*)*(void**)((char*)*(void**)((char*)self + 8) + 0x188) + 0x1A0) != 3 ||
        (item = *(void**)((char*)self + 4)) == 0) {
        *outItem = 0;
        *outCount = 0;
        return;
    }
    *outItem = item;
    *outCount = *(int*)((char*)item + 0x4054);
}

extern "C" void fn_03b56314(int);

extern "C" void fn_03b56340(int value) { fn_03b56314(value); }

extern "C" void fn_03b5b6b8(void*, void*);

extern "C" void fn_03b65500(void*);

namespace {
struct ChildBlocksReleaseTarget {
    char unknown_0[0x174];
    void* child;
    char unknown_178[0x2C0 - 0x178];
    char first[0x5C];
    char second[1];
};
} // namespace

extern "C" void fn_03b56a0c(void* object) {
    void* child = static_cast<ChildBlocksReleaseTarget*>(object)->child;

    if (child != 0) {
        fn_03b5b6b8(child, 0);
        static_cast<ChildBlocksReleaseTarget*>(object)->child = 0;
    }
    fn_03b65500(static_cast<ChildBlocksReleaseTarget*>(object)->first);
    fn_03b65500(static_cast<ChildBlocksReleaseTarget*>(object)->second);
}

namespace {
struct InferredInner {
    unsigned char unknown_0[22];
    unsigned char value;
};

struct InferredObject {
    unsigned char unknown_0[392];
    InferredInner* inner;
};
} // namespace

extern "C" unsigned char fn_03b59e20(const InferredObject* object) { return object->inner->value; }

extern "C" void fn_03b59e2c(void* p) { *((unsigned char*)p + 1) = 1; }

extern "C" int data_1047ee80;

extern "C" void fn_03b5b534(int value) { data_1047ee80 = value; }

extern "C" int data_1047ee84;

extern "C" void fn_03b5b5a0(int value) { data_1047ee84 = value; }

extern "C" unsigned char data_1047ee94;

extern "C" void fn_03b5b888(int value) { data_1047ee94 = value; }

extern "C" void fn_03b5b8e8(void*, int) {}

extern "C" int data_1047ee7c;

extern "C" int fn_03b5b8ec() { return data_1047ee7c; }
