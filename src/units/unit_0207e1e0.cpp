#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000e6bc[];

extern "C" void* fn_0207dee4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1000e6bc;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0207df50(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned char data_1000e6a0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0207e1a0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000e6a0;
    }
    fn_030e9b44(self, (char*)self + 16, &key);
}

extern "C" bool fn_0207e408(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207e414(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207e420(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0207e42c(void*) { return false; }

extern "C" bool fn_0207e434(void*) { return false; }

extern "C" bool fn_0207e43c(void* p) { return true; }

extern "C" bool fn_0207e444(void*, void*) { return true; }

extern "C" void fn_0207e44c(void*) {}

extern "C" bool fn_0207e450(void* p) { return false; }

extern "C" bool fn_0207e458(void* p) { return false; }

extern "C" bool fn_0207e460(void*) { return true; }

extern "C" void fn_0207e468(void*) {}

extern "C" void* fn_0207e46c(void*, void*) { return 0; }

extern "C" int fn_0207e474(const void*) { return 0; }

extern "C" bool fn_0207e47c(void*, void*, void*) { return true; }

extern "C" void* fn_0207e484(const void*) { return 0; }

extern "C" bool fn_0207e48c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207e4a0(void*) {}

extern "C" void* fn_0207e4a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207e4b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486fc0, data_10486fc4, data_1000e650, Token,
                            data_10485ed4, data_10486d3c, data_1000e640, Token, data_10485ed0,
                            data_10486d38, data_1000e630);

extern "C" bool fn_0207e4b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
