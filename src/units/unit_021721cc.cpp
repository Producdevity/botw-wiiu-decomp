#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10035720;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0233c77c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02171fb8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0233c77c(storage, a);
    *(const void**)((char*)storage + 12) = &data_10035720;
    void* member = (char*)storage + 36;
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

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0217204c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

typedef int s32;

extern "C" void fn_0233c904(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10035700;

namespace {
struct MemberPairBinder {
    char unknown_0[0x24];
    char member_24[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02172178(void* object) {
    Pair pair;

    fn_0233c904(object);
    pair.second = &data_10263910;
    pair.first = &data_10035700;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_24, &pair.first);
}

extern "C" bool fn_021723e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021723ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021723f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02172404(void* p) { return false; }

extern "C" bool fn_0217240c(void* p) { return false; }

extern "C" bool fn_02172414(void* p) { return true; }

extern "C" bool fn_0217241c(void* p) { return false; }

extern "C" bool fn_02172424(void* p) { return false; }

extern "C" bool fn_0217242c(void* p) { return true; }

extern "C" void* fn_02172438(void*, void*) { return 0; }

extern "C" int fn_02172440(const void*) { return 0; }

extern "C" bool fn_02172448(void* p) { return true; }

extern "C" void* fn_02172450(const void*) { return 0; }

extern "C" bool fn_02172458(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0217246c(void*) {}

extern "C" void* fn_02172470(const void*, unsigned int) { return 0; }

extern "C" bool fn_02172478(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488060, data_10488064, data_100356ec, Pointer,
                            data_10487f8c, data_10487f90, data_100356dc, Pointer, data_10485ed4,
                            data_10486d3c, data_100356cc, Pointer, data_10485ed0, data_10486d38,
                            data_100356bc);

extern "C" bool fn_02172480(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
