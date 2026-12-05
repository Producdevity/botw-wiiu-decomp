#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10058dcc[];

extern "C" void* fn_0221d610(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10058dcc;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0221d67c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0221d6d0(void*, void*) { return true; }

extern "C" void fn_0221d708(void*) {}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_10058db8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0221d70c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10058db8;
    }
    fn_030e9b44(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104ad8bc;

extern "C" float data_104ad8c0;

extern "C" float data_104ad8c4;

extern "C" unsigned data_104ad8c8;

extern "C" const float data_10058dc4;

extern "C" const float data_10058dc8;

extern "C" void fn_0221d74c() {
    data_104ad8bc = 0;
    data_104ad8c0 = data_10058dc4;
    data_104ad8c4 = data_10058dc8;
    data_104ad8c8 = 0x8004efu;
}

extern "C" bool fn_0221d78c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221d798(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221d7a4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221d7b0(void*) { return false; }

extern "C" bool fn_0221d7b8(void*) { return false; }

extern "C" bool fn_0221d7c0(void* p) { return true; }

extern "C" bool fn_0221d7c8(void* p) { return false; }

extern "C" bool fn_0221d7d0(void* p) { return false; }

extern "C" bool fn_0221d7d8(void*) { return true; }

extern "C" void fn_0221d7e0(void*) {}

extern "C" void* fn_0221d7e4(void*, void*) { return 0; }

extern "C" int fn_0221d7ec(const void*) { return 0; }

extern "C" bool fn_0221d7f4(void*, void*, void*) { return true; }

extern "C" void* fn_0221d7fc(const void*) { return 0; }

extern "C" bool fn_0221d804(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221d818(void*) {}

extern "C" void* fn_0221d81c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221d824(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488d9c, data_10488da0, data_10058da8, Token,
                            data_10485ed4, data_10486d3c, data_10058d98, Token, data_10485ed0,
                            data_10486d38, data_10058d88);

extern "C" bool fn_0221d82c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
