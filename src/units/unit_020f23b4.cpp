#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1001e5a4[];

extern "C" void* fn_020f1fc4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1001e5a4;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" bool fn_020f2030(void* p) { return true; }

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_1001e590[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_020f2374(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001e590;
    }
    fn_030e9b44(self, (char*)self + 16, &key);
}

extern "C" bool fn_020f2408(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020f2414(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020f2420(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020f242c(void*) { return false; }

extern "C" bool fn_020f2434(void*) { return false; }

extern "C" bool fn_020f243c(void* p) { return true; }

extern "C" bool fn_020f2444(void* p) { return false; }

extern "C" bool fn_020f244c(void* p) { return false; }

extern "C" bool fn_020f2454(void*) { return true; }

extern "C" void fn_020f245c(void*) {}

extern "C" void* fn_020f2460(void*, void*) { return 0; }

extern "C" int fn_020f2468(const void*) { return 0; }

extern "C" bool fn_020f2470(void*, void*, void*) { return true; }

extern "C" void* fn_020f2478(const void*) { return 0; }

extern "C" bool fn_020f2480(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020f2494(void*) {}

extern "C" void* fn_020f2498(const void*, unsigned int) { return 0; }

extern "C" bool fn_020f24a0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486d80, data_10486d84, data_1001e568, Token,
                            data_10485ed4, data_10486d3c, data_1001e558, Token, data_10485ed0,
                            data_10486d38, data_1001e548);

extern "C" bool fn_020f24a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
