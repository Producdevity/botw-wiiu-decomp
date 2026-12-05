#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10034f5c[];

extern "C" const float data_10034f20;

extern "C" void* fn_02170264(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10034f5c;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(float*)((char*)storage + 24) = data_10034f20;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021702e4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02170338(void* p) { return true; }

extern "C" unsigned char data_10034f48[];

extern "C" unsigned char data_10034f3c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0217050c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10034f48;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10034f3c;
    }
    fn_030e9b44(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104a4d94;

extern "C" float data_104a4d98;

extern "C" float data_104a4d9c;

extern "C" unsigned data_104a4da0;

extern "C" const float data_10034f54;

extern "C" const float data_10034f58;

extern "C" void fn_02170580() {
    data_104a4d94 = 0;
    data_104a4d98 = data_10034f54;
    data_104a4d9c = data_10034f58;
    data_104a4da0 = 0x8004efu;
}

extern "C" bool fn_021705c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021705cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021705d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021705e4(void* p) { return false; }

extern "C" bool fn_021705ec(void* p) { return false; }

extern "C" bool fn_021705f4(void* p) { return true; }

extern "C" bool fn_021705fc(void* p) { return false; }

extern "C" bool fn_02170604(void* p) { return false; }

extern "C" bool fn_0217060c(void* p) { return true; }

extern "C" void* fn_02170618(void*, void*) { return 0; }

extern "C" int fn_02170620(const void*) { return 0; }

extern "C" bool fn_02170628(void* p) { return true; }

extern "C" void* fn_02170630(const void*) { return 0; }

extern "C" bool fn_02170638(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0217064c(void*) {}

extern "C" void* fn_02170650(const void*, unsigned int) { return 0; }

extern "C" bool fn_02170658(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488038, data_1048803c, data_10034f10, Token,
                            data_10485ed4, data_10486d3c, data_10034f00, Token, data_10485ed0,
                            data_10486d38, data_10034ef0);

extern "C" bool fn_02170660(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
