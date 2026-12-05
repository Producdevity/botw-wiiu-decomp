#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0241e4fc(void*, const void*);

extern "C" unsigned char data_100b047c[];

extern "C" void* fn_02420210(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(92);
        if (!storage)
            return storage;
    }
    fn_0241e4fc(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b047c;
    return storage;
}

typedef int s32;

typedef float f32;

extern "C" void fn_0241e5c0(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_100b046c;

extern "C" s32 data_100b0470;

extern "C" void fn_02420278(void* object) {
    fn_0241e5c0(object);
    fn_037946f0(object, (s32)&data_100b0470, 0, 0, 0, data_100b046c);
}

extern "C" bool fn_024202d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024202e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024202ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024202f8(void*) { return false; }

extern "C" bool fn_02420300(void*) { return false; }

extern "C" bool fn_02420308(void* p) { return true; }

extern "C" bool fn_02420310(void* p) { return false; }

extern "C" bool fn_02420318(void* p) { return false; }

extern "C" bool fn_02420320(void*) { return true; }

extern "C" void fn_02420328(void*) {}

extern "C" void* fn_0242032c(void*, void*) { return 0; }

extern "C" int fn_02420334(const void*) { return 0; }

extern "C" bool fn_0242033c(void*, void*, void*) { return true; }

extern "C" void* fn_02420344(const void*) { return 0; }

extern "C" bool fn_0242034c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02420360(void*) {}

extern "C" void* fn_02420364(const void*, unsigned int) { return 0; }

extern "C" bool fn_0242036c(void*, const void*) { return true; }

extern "C" float fn_02420374(void* p) { return *(float*)(*(char**)((char*)p + 24) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104892e8, data_104892ec, data_100b045c, Pointer,
                            data_104892e0, data_104892e4, data_100b044c, Pointer, data_10485ed4,
                            data_10486d3c, data_100b043c, Pointer, data_10485ed0, data_10486d38,
                            data_100b042c);

extern "C" bool fn_02420380(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0242047c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}
