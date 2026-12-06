#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029ca97c(void* p) { return false; }

extern "C" bool fn_029ca984(void* p) { return false; }

extern "C" bool fn_029ca990(void* p) { return true; }

extern "C" int data_1017ea4c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_029ca99c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = &data_1017ea4c;
    *(int*)((char*)storage + 20) = 0;
    void* field = (char*)storage + 20;
    void* member = (char*)field + 4;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_029caa3c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_029caa50() { return 1; }

extern "C" unsigned char data_1017ea30[];

extern "C" unsigned char data_1017ea34[];

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_029caa70(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017ea30;
        fn_030ff740(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017ea34;
    }
    fn_030ff810(self, (char*)self + 20, &key);
}

namespace {
struct VTable {
    char unknown_0[0x1C];
    void (*method_1c)(void*);
};

struct OwnerVtableValueContext {
    void* owner;
    char unknown_4[0x14];
    int value;
    VTable* vtable;
};
} // namespace

extern "C" void fn_0383e968(void* owner, int value, int a, int b);

extern "C" void fn_029cab04(void* object) {
    OwnerVtableValueContext* self = static_cast<OwnerVtableValueContext*>(object);
    self->vtable->method_1c(&self->value);
    fn_0383e968(self->owner, self->value, 2, 0);
}
