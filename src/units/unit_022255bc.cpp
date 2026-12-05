#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022258c0(void*, const void*);

extern "C" unsigned char data_1005aa10[];

extern "C" void* fn_0222547c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022258c0(storage, a);
    *(const void**)((char*)storage + 12) = data_1005aa10;
    *(unsigned*)((char*)storage + 28) = 0;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_02225930(void* object, unsigned flags);

extern "C" void fn_022254ec(void* object, unsigned flags) {
    teardown::destroy<fn_02225930, 0, 0>(object, flags);
}

extern "C" unsigned char data_1005a9e0[];

extern "C" unsigned char data_1005a9ec[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02225ab0(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_02225540(void* self) {
    SafeString key;
    if (true) {
        fn_02225ab0(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005a9e0;
        fn_030e9b44(self, (char*)self + 28, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005a9ec;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104adf48;

extern "C" float data_104adf4c;

extern "C" float data_104adf50;

extern "C" unsigned data_104adf54;

extern "C" const float data_1005a9fc;

extern "C" const float data_1005aa00;

extern "C" void fn_022255bc() {
    data_104adf48 = 0;
    data_104adf4c = data_1005a9fc;
    data_104adf50 = data_1005aa00;
    data_104adf54 = 0x8004efu;
}

extern "C" bool fn_022255fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02225608(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02225614(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02225620(void*) { return false; }

extern "C" bool fn_02225628(void*) { return false; }

extern "C" bool fn_02225630(void* p) { return true; }

extern "C" bool fn_02225638(void* p) { return false; }

extern "C" bool fn_02225640(void* p) { return false; }

extern "C" bool fn_02225648(void*) { return true; }

extern "C" void fn_02225650(void*) {}

extern "C" void* fn_02225654(void*, void*) { return 0; }

extern "C" int fn_0222565c(const void*) { return 0; }

extern "C" bool fn_02225664(void*, void*, void*) { return true; }

extern "C" void* fn_0222566c(const void*) { return 0; }

extern "C" bool fn_02225674(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02225688(void*) {}

extern "C" void* fn_0222568c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02225694(void*, const void*) { return true; }

extern "C" const float data_1005aa04;

extern "C" float fn_0222569c(void* p) { return data_1005aa04; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104881a0, data_104881a4, data_1005a9d0, Pointer,
                            data_10488198, data_1048819c, data_1005a9c0, Pointer, data_10487c80,
                            data_10487c84, data_1005a9b0, Token, data_10485ed4, data_10486d3c,
                            data_1005a9a0, Token, data_10485ed0, data_10486d38, data_1005a990);

extern "C" bool fn_022256a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
