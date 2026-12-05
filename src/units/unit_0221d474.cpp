#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10058c88[];

extern "C" void* fn_0221d324(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10058c88;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0221d390(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0221d3e4(void*, void*) { return true; }

extern "C" void fn_0221d430(void*) {}

extern "C" unsigned char data_10058c74[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0221d434(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10058c74;
    }
    fn_030e9b44(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104ad8ac;

extern "C" float data_104ad8b0;

extern "C" float data_104ad8b4;

extern "C" unsigned data_104ad8b8;

extern "C" const float data_10058c80;

extern "C" const float data_10058c84;

extern "C" void fn_0221d474() {
    data_104ad8ac = 0;
    data_104ad8b0 = data_10058c80;
    data_104ad8b4 = data_10058c84;
    data_104ad8b8 = 0x8004efu;
}

extern "C" bool fn_0221d4b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221d4c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221d4cc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221d4d8(void*) { return false; }

extern "C" bool fn_0221d4e0(void*) { return false; }

extern "C" bool fn_0221d4e8(void* p) { return true; }

extern "C" bool fn_0221d4f0(void* p) { return false; }

extern "C" bool fn_0221d4f8(void* p) { return false; }

extern "C" bool fn_0221d500(void*) { return true; }

extern "C" void fn_0221d508(void*) {}

extern "C" void* fn_0221d50c(void*, void*) { return 0; }

extern "C" int fn_0221d514(const void*) { return 0; }

extern "C" bool fn_0221d51c(void*, void*, void*) { return true; }

extern "C" void* fn_0221d524(const void*) { return 0; }

extern "C" bool fn_0221d52c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221d540(void*) {}

extern "C" void* fn_0221d544(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221d54c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488d94, data_10488d98, data_10058c64, Token,
                            data_10485ed4, data_10486d3c, data_10058c54, Token, data_10485ed0,
                            data_10486d38, data_10058c44);

extern "C" bool fn_0221d554(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
