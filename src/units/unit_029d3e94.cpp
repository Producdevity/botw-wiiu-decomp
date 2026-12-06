#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029d3c04(void* p) { return false; }

extern "C" bool fn_029d3c0c(void* p) { return false; }

extern "C" bool fn_029d3c18(void* p) { return true; }

extern "C" unsigned char data_101806b4[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_029d3c24(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_101806b4;
    void* member = (char*)storage + 20;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned char*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_029d3cc0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d3cd4(void* p) { return true; }

namespace {
struct OwnerFlagContext {
    void* owner;
    char unknown_4[0x18];
    signed char flag;
};
} // namespace

extern "C" bool fn_029534d8(void*, int, int, int, int);

extern "C" void fn_029d3cdc(void*);

extern "C" void fn_029d3cf4(void* object) {
    OwnerFlagContext* view = static_cast<OwnerFlagContext*>(object);
    view->flag = 0;
    if (fn_029534d8(view->owner, 0, 0, 0, 0) != 0) {
        fn_029d3cdc(object);
    }
}

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" unsigned char data_101806a4[];

extern "C" void fn_029d3e54(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101806a4;
    }
    fn_030ff740(self, (char*)self + 20, &key);
}
