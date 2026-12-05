#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" float data_10067480;

extern "C" int data_100674cc;

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0226a5a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_100674cc;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(float*)((char*)storage + 28) = data_10067480;
    *(unsigned*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0226a628(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0226a67c(void* p) { return true; }

extern "C" unsigned char data_100674a4[];

extern "C" unsigned char data_100674b8[];

extern "C" unsigned char data_100674ac[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_0226a99c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100674b8;
            key.string = (const char*)data_100674a4;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9b44(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100674ac;
    }
    last_ref = key_ref;
    fn_030e9ff4(self, (char*)self + 16, last_ref);
}

extern "C" unsigned data_104b13b8;

extern "C" float data_104b13bc;

extern "C" float data_104b13c0;

extern "C" unsigned data_104b13c4;

extern "C" const float data_100674c4;

extern "C" const float data_100674c8;

extern "C" void fn_0226aa30() {
    data_104b13b8 = 0;
    data_104b13bc = data_100674c4;
    data_104b13c0 = data_100674c8;
    data_104b13c4 = 0x8004efu;
}

extern "C" bool fn_0226aa70(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226aa7c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0226aa88(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0226aa94(void* p) { return false; }

extern "C" bool fn_0226aa9c(void* p) { return false; }

extern "C" bool fn_0226aaa4(void* p) { return true; }

extern "C" bool fn_0226aaac(void* p) { return false; }

extern "C" bool fn_0226aab4(void* p) { return false; }

extern "C" bool fn_0226aabc(void* p) { return true; }

extern "C" void* fn_0226aac8(void*, void*) { return 0; }

extern "C" int fn_0226aad0(const void*) { return 0; }

extern "C" bool fn_0226aad8(void* p) { return true; }

extern "C" void* fn_0226aae0(const void*) { return 0; }

extern "C" bool fn_0226aae8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0226aafc(void*) {}

extern "C" void* fn_0226ab00(const void*, unsigned int) { return 0; }

extern "C" bool fn_0226ab08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489244, data_10489248, data_10067470, Token,
                            data_10485ed4, data_10486d3c, data_10067460, Token, data_10485ed0,
                            data_10486d38, data_10067450);

extern "C" bool fn_0226ab10(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
