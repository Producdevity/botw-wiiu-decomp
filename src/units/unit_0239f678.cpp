#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0327ee50(void*, const void*);

extern "C" unsigned char data_10099f04[];

extern "C" unsigned char data_1009a00c[];

extern "C" void* fn_0239f5ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0327ee50(storage, a);
    *(const void**)((char*)storage + 12) = data_10099f04;
    *(const void**)((char*)storage + 24) = data_1009a00c;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" bool fn_0239f624(void*, void*) { return true; }

extern "C" void fn_0239f634(void*) {}

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" unsigned char data_10099ee8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0239f638(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10099ee8;
    }
    fn_030ea03c(self, (char*)self + 28, &key);
}

extern "C" bool fn_0239f8a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239f8ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0239f8b8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0239f8c4(void*) { return false; }

extern "C" bool fn_0239f8cc(void*) { return false; }

extern "C" bool fn_0239f8d4(void* p) { return true; }

extern "C" bool fn_0239f8dc(void* p) { return false; }

extern "C" bool fn_0239f8e4(void*) { return true; }

extern "C" void fn_0239f8ec(void*) {}

extern "C" void* fn_0239f8f0(void*, void*) { return 0; }

extern "C" int fn_0239f8f8(const void*) { return 0; }

extern "C" bool fn_0239f900(void*, void*, void*) { return true; }

extern "C" void* fn_0239f908(const void*) { return 0; }

extern "C" bool fn_0239f910(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0239f924(void*) {}

extern "C" void* fn_0239f928(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239f930(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a484, data_1048a488, data_10099ed8, Pointer,
                            data_10486d78, data_10486e2c, data_10099ec8, Pointer, data_10485ed4,
                            data_10486d3c, data_10099eb8, Pointer, data_10485ed0, data_10486d38,
                            data_10099ea8);

extern "C" bool fn_0239f948(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
