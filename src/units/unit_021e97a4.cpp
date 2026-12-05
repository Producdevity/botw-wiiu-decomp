#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004c8f8[];

extern "C" void* fn_021e9608(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004c8f8;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e9678(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021e96cc(void*, void*) { return true; }

extern "C" void fn_021e972c(void*) {}

extern "C" unsigned char data_1004c8dc[];

extern "C" unsigned char data_1004c8e4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_021e9730(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004c8dc;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004c8e4;
    }
    fn_030e9b44(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104aac78;

extern "C" float data_104aac7c;

extern "C" float data_104aac80;

extern "C" unsigned data_104aac84;

extern "C" const float data_1004c8f0;

extern "C" const float data_1004c8f4;

extern "C" void fn_021e97a4() {
    data_104aac78 = 0;
    data_104aac7c = data_1004c8f0;
    data_104aac80 = data_1004c8f4;
    data_104aac84 = 0x8004efu;
}

extern "C" bool fn_021e97e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e97f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e97fc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e9808(void*) { return false; }

extern "C" bool fn_021e9810(void*) { return false; }

extern "C" bool fn_021e9818(void* p) { return true; }

extern "C" bool fn_021e9820(void* p) { return false; }

extern "C" bool fn_021e9828(void* p) { return false; }

extern "C" bool fn_021e9830(void*) { return true; }

extern "C" void fn_021e9838(void*) {}

extern "C" void* fn_021e983c(void*, void*) { return 0; }

extern "C" int fn_021e9844(const void*) { return 0; }

extern "C" bool fn_021e984c(void*, void*, void*) { return true; }

extern "C" void* fn_021e9854(const void*) { return 0; }

extern "C" bool fn_021e985c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e9870(void*) {}

extern "C" void* fn_021e9874(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e987c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488864, data_10488868, data_1004c8cc, Token,
                            data_10485ed4, data_10486d3c, data_1004c8bc, Token, data_10485ed0,
                            data_10486d38, data_1004c8ac);

extern "C" bool fn_021e9884(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
