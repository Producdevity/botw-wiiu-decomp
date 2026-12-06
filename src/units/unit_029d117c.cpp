#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_02b27110(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b27110((char*)object + 0x24, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_029d08d4(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_029d0928(void* p) { return true; }

extern "C" void fn_02b271d4(void*, void*, void*, void*);

extern "C" void fn_02b273a4(void*, void*);

extern "C" void fn_02b27414(void*);

namespace {
struct Holder {
    void* target;
    unsigned char unknown_4[0x10];
    unsigned char first[8];
    unsigned char second[8];
    unsigned char member[1];
};
} // namespace

extern "C" void fn_029d0930(void** object) {
    Holder* self = (Holder*)object;
    void* target = self->target;
    fn_02b271d4(self->member, target, self->first, self->second);
    fn_02b27414(self->member);
    fn_02b273a4(self->member, target);
}

extern "C" unsigned char data_1017fb34[];

extern "C" unsigned char data_1017fb40[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_029d0998(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017fb34;
        fn_030ff740(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017fb40;
    }
    fn_030ff740(self, (char*)self + 28, &key);
}

extern "C" bool fn_029d0a0c(void* p) { return false; }

extern "C" bool fn_029d0a14(void* p) { return false; }

extern "C" bool fn_029d0a20(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017fc28[];

extern "C" void* fn_029d0a2c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017fc28;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029d0a98(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d0aac(void* p) { return true; }

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" unsigned char data_1017fc14[];

extern "C" void fn_029d113c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017fc14;
    }
    fn_030ff7a8(self, (char*)self + 20, &key);
}
