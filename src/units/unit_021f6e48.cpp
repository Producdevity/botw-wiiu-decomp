#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004f380[];

extern "C" void* fn_021f68bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004f380;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021f692c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021f6980(void*, void*) { return true; }

extern "C" void fn_021f6988(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" unsigned char data_1004f350[];

extern "C" unsigned char data_1004f340[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_021f6dd4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004f350;
        fn_030e9d18(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004f340;
    }
    fn_030e9c7c(self, (char*)self + 20, &key);
}

extern "C" bool fn_021f6f40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f6f4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f6f58(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f6f64(void*) { return false; }

extern "C" bool fn_021f6f6c(void*) { return false; }

extern "C" bool fn_021f6f74(void* p) { return true; }

extern "C" bool fn_021f6f7c(void* p) { return false; }

extern "C" bool fn_021f6f84(void* p) { return false; }

extern "C" bool fn_021f6f8c(void*) { return true; }

extern "C" void fn_021f6f94(void*) {}

extern "C" void* fn_021f6f98(void*, void*) { return 0; }

extern "C" int fn_021f6fa0(const void*) { return 0; }

extern "C" bool fn_021f6fa8(void*, void*, void*) { return true; }

extern "C" void* fn_021f6fb0(const void*) { return 0; }

extern "C" bool fn_021f6fb8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f6fcc(void*) {}

extern "C" void* fn_021f6fd0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f6fd8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048899c, data_10488998, data_1004f320, Token,
                            data_10485ed4, data_10486d3c, data_1004f310, Token, data_10485ed0,
                            data_10486d38, data_1004f300);

extern "C" bool fn_021f6fe0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
