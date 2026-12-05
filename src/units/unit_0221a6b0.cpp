#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10058048[];

extern "C" void* fn_0221a4ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10058048;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0221a558(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0221a5ac(void*, void*) { return true; }

extern "C" void fn_0221a66c(void*) {}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_1005802c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0221a670(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005802c;
    }
    fn_030e9be0(self, (char*)self + 16, &key);
}

extern "C" bool fn_0221a8d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221a8e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221a8f0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221a8fc(void*) { return false; }

extern "C" bool fn_0221a904(void*) { return false; }

extern "C" bool fn_0221a90c(void* p) { return true; }

extern "C" bool fn_0221a914(void* p) { return false; }

extern "C" bool fn_0221a91c(void* p) { return false; }

extern "C" bool fn_0221a924(void*) { return true; }

extern "C" void fn_0221a92c(void*) {}

extern "C" void* fn_0221a930(void*, void*) { return 0; }

extern "C" int fn_0221a938(const void*) { return 0; }

extern "C" bool fn_0221a940(void*, void*, void*) { return true; }

extern "C" void* fn_0221a948(const void*) { return 0; }

extern "C" bool fn_0221a950(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221a964(void*) {}

extern "C" void* fn_0221a968(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221a970(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488d28, data_10488d2c, data_10057fdc, Token,
                            data_10485ed4, data_10486d3c, data_10057fcc, Token, data_10485ed0,
                            data_10486d38, data_10057fbc);

extern "C" bool fn_0221a978(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
