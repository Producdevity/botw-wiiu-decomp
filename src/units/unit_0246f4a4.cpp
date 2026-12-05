#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100be6f4[];

extern "C" void* fn_0246e990(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100be6f4;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0246e9fc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0246f45c(void*, void*) { return true; }

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_100be6c0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0246f464(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100be6c0;
    }
    fn_030ea284(self, (char*)self + 16, &key);
}

extern "C" bool fn_0246f718(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0246f724(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0246f730(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0246f73c(void*) { return false; }

extern "C" bool fn_0246f744(void*) { return false; }

extern "C" void fn_0246f750(void*) {}

extern "C" bool fn_0246f754(void* p) { return false; }

extern "C" bool fn_0246f75c(void* p) { return false; }

extern "C" bool fn_0246f764(void*) { return true; }

extern "C" void fn_0246f76c(void*) {}

extern "C" void* fn_0246f770(void*, void*) { return 0; }

extern "C" int fn_0246f778(const void*) { return 0; }

extern "C" bool fn_0246f780(void*, void*, void*) { return true; }

extern "C" void* fn_0246f788(const void*) { return 0; }

extern "C" bool fn_0246f790(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0246f7a4(void*) {}

extern "C" void* fn_0246f7a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0246f7b4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b074, data_1048b070, data_100be678, Token,
                            data_10485ed4, data_10486d3c, data_100be668, Token, data_10485ed0,
                            data_10486d38, data_100be658);

extern "C" bool fn_0246f7bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
