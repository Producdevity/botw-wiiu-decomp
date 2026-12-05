#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" float fn_02254af4(void* p) { return *(float*)(*(char**)((char*)p + 240) + 0); }

extern "C" unsigned char data_10062d9c[];

extern "C" unsigned char data_10062db4[];

extern "C" unsigned char data_10062da4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_02255ebc(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10062db4;
            key.string = (const char*)data_10062d9c;
            key_ref = &key;
            fn_030e9aa8(self, (char*)self + 24, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9c7c(self, (char*)self + 32, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10062da4;
    }
    last_ref = key_ref;
    fn_030ea284(self, (char*)self + 236, last_ref);
}

extern "C" bool fn_022561dc(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_022561e8(void* p) { return false; }

extern "C" bool fn_022561f0(void* p) { return false; }

extern "C" bool fn_022561f8(void* p) { return true; }

extern "C" bool fn_02256200(void* p) { return false; }

extern "C" bool fn_02256208(void* p) { return false; }

extern "C" bool fn_02256210(void* p) { return true; }

extern "C" void* fn_0225621c(void*, void*) { return 0; }

extern "C" int fn_02256224(const void*) { return 0; }

extern "C" bool fn_0225622c(void* p) { return true; }

extern "C" void* fn_02256234(const void*) { return 0; }

extern "C" bool fn_0225623c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02256250(void*) {}

extern "C" void* fn_02256254(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225625c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_10487b54, data_10488774, data_10062d50, Pointer,
                               data_10487b50, data_10488778, data_10062d20, Pointer, data_10485ecc,
                               data_10487120, data_10062cb0);

extern "C" bool fn_022562dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
