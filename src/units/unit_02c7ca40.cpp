#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_101cc6a4;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02c7c3a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_101cc6a4;
    *(int*)((char*)storage + 16) = 0;
    void* field = (char*)storage + 16;
    void* member = (char*)field + 4;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c7c448(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c7c49c(void* p) { return true; }

extern "C" unsigned char data_101cc684[];

extern "C" unsigned char data_101cc67c[];

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02c7c9cc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101cc684;
        fn_030e9be0(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101cc67c;
    }
    fn_030e9aa8(self, (char*)self + 20, &key);
}

extern "C" unsigned data_105169d4;

extern "C" float data_105169d8;

extern "C" float data_105169dc;

extern "C" unsigned data_105169e0;

extern "C" const float data_101cc69c;

extern "C" const float data_101cc6a0;

extern "C" void fn_02c7ca40() {
    data_105169d4 = 0;
    data_105169d8 = data_101cc69c;
    data_105169dc = data_101cc6a0;
    data_105169e0 = 0x8004efu;
}

extern "C" bool fn_02c7ca80(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c7ca8c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c7ca98(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02c7caa4(void* p) { return false; }

extern "C" bool fn_02c7caac(void* p) { return false; }

extern "C" bool fn_02c7cab4(void* p) { return true; }

extern "C" bool fn_02c7cabc(void* p) { return false; }

extern "C" bool fn_02c7cac4(void* p) { return false; }

extern "C" bool fn_02c7cacc(void* p) { return true; }

extern "C" void* fn_02c7cad8(void*, void*) { return 0; }

extern "C" int fn_02c7cae0(const void*) { return 0; }

extern "C" bool fn_02c7cae8(void* p) { return true; }

extern "C" void* fn_02c7caf0(const void*) { return 0; }

extern "C" bool fn_02c7caf8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c7cb0c(void*) {}

extern "C" void* fn_02c7cb10(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c7cb18(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048febc, data_10490f60, data_101cc668, Token,
                            data_10485ed4, data_10486d3c, data_101cc658, Token, data_10485ed0,
                            data_10486d38, data_101cc648);

extern "C" bool fn_02c7cb20(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
