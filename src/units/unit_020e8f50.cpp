#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" float fn_020e8cec(void* p) { return *(float*)(*(char**)((char*)p + 244) + 0); }

extern "C" const float data_1001cebc;

extern "C" float fn_020e8cf8(char* self) { return **(float**)(self + 244) * data_1001cebc; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020e26fc(void*, const void*);

extern "C" unsigned char data_1001d080[];

extern "C" void* fn_020e8d10(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(248);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_020e26fc(storage, a);
    *(const void**)((char*)storage + 12) = data_1001d080;
    *(unsigned*)((char*)storage + 244) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020e8d7c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_020e8dd8(void*, void*) { return true; }

typedef int s32;

extern "C" void fn_020e29ac(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1001d058;

extern "C" void fn_020e8dec(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_020e29ac(object);
    pair.shared = &data_10263910;
    pair.data = &data_1001d058;
    fn_030e9be0(object, (char*)object + 0xF4, &pair.data);
}

extern "C" void fn_020e8f44(int value, void* object) { *(unsigned char*)object = 0; }

extern "C" unsigned data_1049ea4c;

extern "C" float data_1049ea50;

extern "C" float data_1049ea54;

extern "C" unsigned data_1049ea58;

extern "C" const float data_1001d074;

extern "C" const float data_1001d078;

extern "C" void fn_020e8f50() {
    data_1049ea4c = 0;
    data_1049ea50 = data_1001d074;
    data_1049ea54 = data_1001d078;
    data_1049ea58 = 0x8004efu;
}

extern "C" bool fn_020e8f90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020e8f9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020e8fa8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020e8fb4(void*) { return false; }

extern "C" bool fn_020e8fbc(void*) { return false; }

extern "C" bool fn_020e8fc4(void* p) { return true; }

extern "C" bool fn_020e8fcc(void* p) { return false; }

extern "C" bool fn_020e8fd4(void* p) { return false; }

extern "C" bool fn_020e8fdc(void*) { return true; }

extern "C" void fn_020e8fe4(void*) {}

extern "C" void* fn_020e8fe8(void*, void*) { return 0; }

extern "C" int fn_020e8ff0(const void*) { return 0; }

extern "C" bool fn_020e8ff8(void*, void*, void*) { return true; }

extern "C" void* fn_020e9000(const void*) { return 0; }

extern "C" bool fn_020e9008(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020e901c(void*) {}

extern "C" void* fn_020e9020(const void*, unsigned int) { return 0; }

extern "C" bool fn_020e9028(void*, const void*) { return true; }

extern "C" void fn_020e9030(void* p, float* out) {
    const char* q = (const char*)p;
    out[0] = *(const float*)(q + 148);
    out[1] = *(const float*)(q + 152);
    out[2] = *(const float*)(q + 156);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104876bc, data_104876c0, data_1001d048, Pointer,
                            data_104876a4, data_104876a0, data_1001d038, Pointer, data_10485ed4,
                            data_10486d3c, data_1001d028, Pointer, data_10485ed0, data_10486d38,
                            data_1001d018);

extern "C" bool fn_020e9050(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
