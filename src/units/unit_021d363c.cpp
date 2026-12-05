#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef void (*Action)(void*);

extern "C" bool fn_021d24a8(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    ((Action)vtable[65])(p);
    return true;
}

extern "C" void fn_0339a0c4(void*);

extern "C" void fn_03458474(void*);

extern "C" void fn_03489294(void*, int);

namespace {
struct Target {
    char padding_0[0xF4];
    void* extra;
};
struct Owner {
    Target* target;
    char padding_4[0x18];
    void* resource;
};
} // namespace

extern "C" void fn_021d2674(void* object) {
    fn_0339a0c4(((Owner*)object)->target);
    void* resource = ((Owner*)object)->resource;
    if (resource != 0) {
        fn_03458474(resource);
    }
    Target* target = ((Owner*)object)->target;
    if (target != 0) {
        void* extra = target->extra;
        if (extra != 0) {
            fn_03489294(extra, 0);
        }
    }
}

extern "C" unsigned char data_10046860[];

extern "C" unsigned char data_10046890[];

extern "C" unsigned char data_10046878[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_030ea1ac(void*, void*, void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_021d26d4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10046890;
            key.string = (const char*)data_10046860;
            key_ref = &key;
            fn_030ea03c(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ea1ac(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10046878;
    }
    last_ref = key_ref;
    fn_030ea23c(self, (char*)self + 24, last_ref);
}

extern "C" unsigned data_104aa078;

extern "C" float data_104aa07c;

extern "C" float data_104aa080;

extern "C" unsigned data_104aa084;

extern "C" const float data_100468d0;

extern "C" const float data_100468a8;

extern "C" void fn_021d363c() {
    data_104aa078 = 0;
    data_104aa07c = data_100468d0;
    data_104aa080 = data_100468a8;
    data_104aa084 = 0x8004efu;
}

extern "C" bool fn_021d367c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d3688(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d3694(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d36a0(void* p) { return false; }

extern "C" bool fn_021d36a8(void* p) { return false; }

extern "C" bool fn_021d36b0(void* p) { return true; }

extern "C" bool fn_021d36b8(void* p) { return false; }

extern "C" bool fn_021d36c0(void* p) { return false; }

extern "C" bool fn_021d36c8(void* p) { return true; }

extern "C" void* fn_021d36d4(void*, void*) { return 0; }

extern "C" int fn_021d36dc(const void*) { return 0; }

extern "C" bool fn_021d36e4(void* p) { return true; }

extern "C" void* fn_021d36ec(const void*) { return 0; }

extern "C" bool fn_021d36f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d3708(void*) {}

extern "C" void* fn_021d370c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d3714(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486f38, data_10486f3c, data_10046830, Token,
                            data_10485ed4, data_10486d3c, data_10046820, Token, data_10485ed0,
                            data_10486d38, data_10046810);

extern "C" bool fn_021d371c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
