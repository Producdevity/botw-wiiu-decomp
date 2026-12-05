#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100316a0[];

extern "C" void* fn_0215f064(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100316a0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0215f0c8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0215f11c(void*, void*) { return true; }

extern "C" void fn_0215f138(void*) {}

extern "C" unsigned data_104a3138;

extern "C" float data_104a313c;

extern "C" float data_104a3140;

extern "C" unsigned data_104a3144;

extern "C" const float data_10031698;

extern "C" const float data_1003169c;

extern "C" void fn_0215f140() {
    data_104a3138 = 0;
    data_104a313c = data_10031698;
    data_104a3140 = data_1003169c;
    data_104a3144 = 0x8004efu;
}

extern "C" bool fn_0215f180(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0215f18c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0215f198(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0215f1a4(void*) { return false; }

extern "C" bool fn_0215f1ac(void*) { return false; }

extern "C" bool fn_0215f1b4(void* p) { return true; }

extern "C" bool fn_0215f1bc(void* p) { return false; }

extern "C" bool fn_0215f1c4(void* p) { return false; }

extern "C" bool fn_0215f1cc(void*) { return true; }

extern "C" void fn_0215f1d4(void*) {}

extern "C" void* fn_0215f1d8(void*, void*) { return 0; }

extern "C" int fn_0215f1e0(const void*) { return 0; }

extern "C" bool fn_0215f1e8(void*, void*, void*) { return true; }

extern "C" void* fn_0215f1f0(const void*) { return 0; }

extern "C" bool fn_0215f1f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0215f20c(void*) {}

extern "C" void* fn_0215f210(const void*, unsigned int) { return 0; }

extern "C" bool fn_0215f218(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487eb0, data_10487eb4, data_10031688, Token,
                            data_10485ed4, data_10486d3c, data_10031678, Token, data_10485ed0,
                            data_10486d38, data_10031668);

extern "C" bool fn_0215f220(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
