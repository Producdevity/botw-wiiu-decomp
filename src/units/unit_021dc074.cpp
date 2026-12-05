#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10048f8c[];

extern "C" void* fn_021dbe44(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10048f8c;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021dbeb4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021dbf08(void* p) { return true; }

extern "C" unsigned char data_10048f60[];

extern "C" unsigned char data_10048f74[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_021dbfb0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10048f60;
        fn_030e9d18(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10048f74;
    }
    fn_030e9d18(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104aa380;

extern "C" float data_104aa384;

extern "C" float data_104aa388;

extern "C" unsigned data_104aa38c;

extern "C" const float data_10048f84;

extern "C" const float data_10048f88;

extern "C" void fn_021dc074() {
    data_104aa380 = 0;
    data_104aa384 = data_10048f84;
    data_104aa388 = data_10048f88;
    data_104aa38c = 0x8004efu;
}

extern "C" bool fn_021dc0b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021dc0c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021dc0cc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021dc0d8(void*) { return false; }

extern "C" bool fn_021dc0e0(void*) { return false; }

extern "C" bool fn_021dc0e8(void* p) { return true; }

extern "C" bool fn_021dc0f0(void* p) { return false; }

extern "C" bool fn_021dc0f8(void* p) { return false; }

extern "C" bool fn_021dc100(void*) { return true; }

extern "C" void fn_021dc108(void*) {}

extern "C" void* fn_021dc10c(void*, void*) { return 0; }

extern "C" int fn_021dc114(const void*) { return 0; }

extern "C" bool fn_021dc11c(void*, void*, void*) { return true; }

extern "C" void* fn_021dc124(const void*) { return 0; }

extern "C" bool fn_021dc12c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021dc140(void*) {}

extern "C" void* fn_021dc144(const void*, unsigned int) { return 0; }

extern "C" bool fn_021dc14c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104886fc, data_10488700, data_10048f50, Token,
                            data_10485ed4, data_10486d3c, data_10048f40, Token, data_10485ed0,
                            data_10486d38, data_10048f30);

extern "C" bool fn_021dc154(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
