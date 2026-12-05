#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023b9aec(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023b9b40(void* p) { return true; }

extern "C" unsigned char data_1009f8e4[];

extern "C" unsigned char data_1009f8c4[];

extern "C" unsigned char data_1009f8d0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_023ba02c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1009f8c4;
            key.string = (const char*)data_1009f8e4;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009f8d0;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_023ba114(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023ba120(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023ba12c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023ba138(void* p) { return false; }

extern "C" bool fn_023ba140(void* p) { return false; }

extern "C" bool fn_023ba148(void* p) { return true; }

extern "C" bool fn_023ba150(void* p) { return false; }

extern "C" bool fn_023ba158(void* p) { return false; }

extern "C" bool fn_023ba160(void* p) { return true; }

extern "C" void* fn_023ba16c(void*, void*) { return 0; }

extern "C" int fn_023ba174(const void*) { return 0; }

extern "C" bool fn_023ba17c(void* p) { return true; }

extern "C" void* fn_023ba184(const void*) { return 0; }

extern "C" bool fn_023ba18c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ba1a0(void*) {}

extern "C" void* fn_023ba1a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ba1ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489824, data_10489828, data_1009f884, Token,
                            data_10485ed4, data_10486d3c, data_1009f874, Token, data_10485ed0,
                            data_10486d38, data_1009f864);

extern "C" bool fn_023ba1b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
