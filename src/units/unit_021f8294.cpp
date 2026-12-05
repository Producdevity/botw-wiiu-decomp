#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004f7f4[];

extern "C" void* fn_021f7ff8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004f7f4;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021f8064(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021f80b8(void*, void*) { return true; }

extern "C" void fn_021f80c0(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" void fn_021f8250(void*) {}

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" unsigned char data_1004f7dc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021f8254(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004f7dc;
    }
    fn_030e9c7c(self, (char*)self + 16, &key);
}

extern "C" bool fn_021f82e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f82f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f8300(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f830c(void*) { return false; }

extern "C" bool fn_021f8314(void*) { return false; }

extern "C" bool fn_021f831c(void* p) { return true; }

extern "C" bool fn_021f8324(void* p) { return false; }

extern "C" bool fn_021f832c(void* p) { return false; }

extern "C" bool fn_021f8334(void*) { return true; }

extern "C" void fn_021f833c(void*) {}

extern "C" void* fn_021f8340(void*, void*) { return 0; }

extern "C" int fn_021f8348(const void*) { return 0; }

extern "C" bool fn_021f8350(void*, void*, void*) { return true; }

extern "C" void* fn_021f8358(const void*) { return 0; }

extern "C" bool fn_021f8360(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f8374(void*) {}

extern "C" void* fn_021f8378(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f8380(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104889b0, data_104889b4, data_1004f7c0, Token,
                            data_10485ed4, data_10486d3c, data_1004f7b0, Token, data_10485ed0,
                            data_10486d38, data_1004f7a0);

extern "C" bool fn_021f8388(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
