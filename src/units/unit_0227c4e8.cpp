#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0227c158(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0227c1ac(const unsigned char*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0230afec(void*, const void*);

extern "C" unsigned char data_1006b214[];

extern "C" void* fn_0227c1b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(140);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0230afec(storage, a);
    *(const void**)((char*)storage + 12) = data_1006b214;
    *(unsigned*)((char*)storage + 136) = 0;
    return storage;
}

typedef int s32;

extern "C" void fn_0230b268(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1006b1fc;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x88];
    unsigned char member_88[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0227c494(void* object) {
    TypeRecord record;

    fn_0230b268(object);
    record.base = &data_10263910;
    record.type = &data_1006b1fc;
    fn_030e9b44(object, static_cast<MemberPairBinder*>(object)->member_88, &record.type);
}

extern "C" bool fn_0227c53c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0227c548(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0227c554(void*) { return false; }

extern "C" bool fn_0227c55c(void*) { return false; }

extern "C" bool fn_0227c564(void* p) { return true; }

extern "C" bool fn_0227c56c(void* p) { return false; }

extern "C" bool fn_0227c574(void* p) { return false; }

extern "C" bool fn_0227c57c(void*) { return true; }

extern "C" void fn_0227c584(void*) {}

extern "C" void* fn_0227c588(void*, void*) { return 0; }

extern "C" int fn_0227c590(const void*) { return 0; }

extern "C" bool fn_0227c598(void*, void*, void*) { return true; }

extern "C" void* fn_0227c5a0(const void*) { return 0; }

extern "C" bool fn_0227c5a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0227c5bc(void*) {}

extern "C" void* fn_0227c5c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0227c5c8(void*, const void*) { return true; }

extern "C" bool fn_0227c5d0(const unsigned char*) { return true; }
