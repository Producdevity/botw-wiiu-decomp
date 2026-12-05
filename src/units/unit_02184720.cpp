#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021838e0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02183934(void* p) { return true; }

extern "C" unsigned char data_10038c64[];

extern "C" unsigned char data_10038c78[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_021846ac(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10038c64;
        fn_030ea164(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10038c78;
    }
    fn_030ea284(self, (char*)self + 20, &key);
}

extern "C" bool fn_02184948(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02184954(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02184960(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0218496c(void* p) { return false; }

extern "C" bool fn_02184974(void* p) { return false; }

extern "C" bool fn_0218497c(void* p) { return true; }

extern "C" bool fn_02184984(void* p) { return false; }

extern "C" bool fn_0218498c(void* p) { return false; }

extern "C" bool fn_02184994(void* p) { return true; }

extern "C" void* fn_021849a0(void*, void*) { return 0; }

extern "C" int fn_021849a8(const void*) { return 0; }

extern "C" bool fn_021849b0(void* p) { return true; }

extern "C" void* fn_021849b8(const void*) { return 0; }

extern "C" bool fn_021849c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021849d4(void*) {}

extern "C" void* fn_021849d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021849e0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488160, data_10488164, data_10038c04, Token,
                            data_10485ed4, data_10486d3c, data_10038bf4, Token, data_10485ed0,
                            data_10486d38, data_10038be4);

extern "C" bool fn_021849e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
