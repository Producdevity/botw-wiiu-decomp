#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023b5bb0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023b5cc0(void* p) { return true; }

extern "C" unsigned char data_1009e8c8[];

extern "C" unsigned char data_1009e8d0[];

extern "C" unsigned char data_1009e8c0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_023b5ec0(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1009e8d0;
            key.string = (const char*)data_1009e8c8;
            key_ref = &key;
            fn_030e9aa8(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9ff4(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009e8c0;
    }
    last_ref = key_ref;
    fn_030ea03c(self, (char*)self + 28, last_ref);
}

extern "C" unsigned data_104c092c;

extern "C" float data_104c0930;

extern "C" float data_104c0934;

extern "C" unsigned data_104c0938;

extern "C" const float data_1009e8dc;

extern "C" const float data_1009e8e0;

extern "C" void fn_023b5f54() {
    data_104c092c = 0;
    data_104c0930 = data_1009e8dc;
    data_104c0934 = data_1009e8e0;
    data_104c0938 = 0x8004efu;
}

extern "C" bool fn_023b5f94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b5fa0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b5fac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023b5fb8(void* p) { return false; }

extern "C" bool fn_023b5fc0(void* p) { return false; }

extern "C" bool fn_023b5fc8(void* p) { return true; }

extern "C" bool fn_023b5fd0(void* p) { return false; }

extern "C" bool fn_023b5fd8(void* p) { return false; }

extern "C" bool fn_023b5fe0(void* p) { return true; }

extern "C" void* fn_023b5fec(void*, void*) { return 0; }

extern "C" int fn_023b5ff4(const void*) { return 0; }

extern "C" bool fn_023b5ffc(void* p) { return true; }

extern "C" void* fn_023b6004(const void*) { return 0; }

extern "C" bool fn_023b600c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b6020(void*) {}

extern "C" void* fn_023b6024(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b602c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a624, data_1048a628, data_1009e8a8, Pointer,
                            data_10487130, data_10487158, data_1009e898, Pointer, data_10485ed4,
                            data_10486d3c, data_1009e888, Pointer, data_10485ed0, data_10486d38,
                            data_1009e878);

extern "C" bool fn_023b6034(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
