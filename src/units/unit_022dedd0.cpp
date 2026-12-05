#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022de18c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022de1e0(void* p) { return true; }

extern "C" unsigned char data_10078838[];

extern "C" unsigned char data_10078818[];

extern "C" unsigned char data_10078824[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_022ded3c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10078818;
            key.string = (const char*)data_10078838;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10078824;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_022df070(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022df07c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022df088(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022df094(void* p) { return false; }

extern "C" bool fn_022df09c(void* p) { return false; }

extern "C" bool fn_022df0a4(void* p) { return true; }

extern "C" bool fn_022df0ac(void* p) { return false; }

extern "C" bool fn_022df0b4(void* p) { return false; }

extern "C" bool fn_022df0bc(void* p) { return true; }

extern "C" void* fn_022df0c8(void*, void*) { return 0; }

extern "C" int fn_022df0d0(const void*) { return 0; }

extern "C" bool fn_022df0d8(void* p) { return true; }

extern "C" void* fn_022df0e0(const void*) { return 0; }

extern "C" bool fn_022df0e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022df0fc(void*) {}

extern "C" void* fn_022df100(const void*, unsigned int) { return 0; }

extern "C" bool fn_022df108(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489928, data_10489924, data_1007871c, Token,
                            data_10485ed4, data_10486d3c, data_1007870c, Token, data_10485ed0,
                            data_10486d38, data_100786fc);

extern "C" bool fn_022df110(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
