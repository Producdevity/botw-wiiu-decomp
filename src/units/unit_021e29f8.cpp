#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004ab84[];

extern "C" void* fn_021e2828(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004ab84;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e2898(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021e28ec(void*, void*) { return true; }

extern "C" void fn_021e2980(void*) {}

extern "C" unsigned char data_1004ab68[];

extern "C" unsigned char data_1004ab70[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_021e2984(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004ab68;
        fn_030e9be0(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004ab70;
    }
    fn_030e9c7c(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104aaafc;

extern "C" float data_104aab00;

extern "C" float data_104aab04;

extern "C" unsigned data_104aab08;

extern "C" const float data_1004ab7c;

extern "C" const float data_1004ab80;

extern "C" void fn_021e29f8() {
    data_104aaafc = 0;
    data_104aab00 = data_1004ab7c;
    data_104aab04 = data_1004ab80;
    data_104aab08 = 0x8004efu;
}

extern "C" bool fn_021e2a38(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e2a44(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e2a50(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e2a5c(void*) { return false; }

extern "C" bool fn_021e2a64(void*) { return false; }

extern "C" bool fn_021e2a6c(void* p) { return true; }

extern "C" bool fn_021e2a74(void* p) { return false; }

extern "C" bool fn_021e2a7c(void* p) { return false; }

extern "C" bool fn_021e2a84(void*) { return true; }

extern "C" void fn_021e2a8c(void*) {}

extern "C" void* fn_021e2a90(void*, void*) { return 0; }

extern "C" int fn_021e2a98(const void*) { return 0; }

extern "C" bool fn_021e2aa0(void*, void*, void*) { return true; }

extern "C" void* fn_021e2aa8(const void*) { return 0; }

extern "C" bool fn_021e2ab0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e2ac4(void*) {}

extern "C" void* fn_021e2ac8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e2ad0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104887b4, data_104887b8, data_1004ab58, Token,
                            data_10485ed4, data_10486d3c, data_1004ab48, Token, data_10485ed0,
                            data_10486d38, data_1004ab38);

extern "C" bool fn_021e2ad8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
