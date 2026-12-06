#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03c49164(void*, int, int, int);

extern "C" unsigned char data_1035e5a8[];

namespace {
struct VtableAssignTarget {
    unsigned char unknown_0[8];
    unsigned char* vtable;
};
} // namespace

extern "C" void* fn_03a49a68(void* memory, int first, int second, int third) {
    VtableAssignTarget* self = static_cast<VtableAssignTarget*>(memory);
    if (self == 0) {
        self = static_cast<VtableAssignTarget*>(fn_0308e578(0xA4));
    }
    if (self != 0) {
        fn_03c49164(self, first, second, third);
        self->vtable = data_1035e5a8;
    }
    return self;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03c491d8(void*, const void*);

extern "C" void* fn_03a49aec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(164);
        if (!storage)
            return storage;
    }
    fn_03c491d8(storage, arg);
    *(const void**)((char*)storage + 8) = data_1035e5a8;
    return storage;
}

extern "C" void fn_03c4923c(void* object, unsigned flags);

extern "C" void fn_03a49bcc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03c4923c, 0, 0>(object, release_flags);
}
