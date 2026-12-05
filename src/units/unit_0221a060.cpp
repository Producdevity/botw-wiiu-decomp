#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10057d4c[];

extern "C" void* fn_02219e70(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10057d4c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02219edc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02219f30(void*, void*) { return true; }

extern "C" void fn_02219f38(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_10057d2c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0221a020(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10057d2c;
    }
    fn_030ea284(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104ad3c8;

extern "C" float data_104ad3cc;

extern "C" float data_104ad3d0;

extern "C" unsigned data_104ad3d4;

extern "C" const float data_10057d44;

extern "C" const float data_10057d48;

extern "C" void fn_0221a060() {
    data_104ad3c8 = 0;
    data_104ad3cc = data_10057d44;
    data_104ad3d0 = data_10057d48;
    data_104ad3d4 = 0x8004efu;
}

extern "C" bool fn_0221a0a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221a0ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221a0b8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221a0c4(void*) { return false; }

extern "C" bool fn_0221a0cc(void*) { return false; }

extern "C" bool fn_0221a0d4(void* p) { return true; }

extern "C" bool fn_0221a0dc(void* p) { return false; }

extern "C" bool fn_0221a0e4(void* p) { return false; }

extern "C" bool fn_0221a0ec(void*) { return true; }

extern "C" void fn_0221a0f4(void*) {}

extern "C" void* fn_0221a0f8(void*, void*) { return 0; }

extern "C" int fn_0221a100(const void*) { return 0; }

extern "C" bool fn_0221a108(void*, void*, void*) { return true; }

extern "C" void* fn_0221a110(const void*) { return 0; }

extern "C" bool fn_0221a118(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221a12c(void*) {}

extern "C" void* fn_0221a130(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221a138(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488d08, data_10488d0c, data_10057d0c, Token,
                            data_10485ed4, data_10486d3c, data_10057cfc, Token, data_10485ed0,
                            data_10486d38, data_10057cec);

extern "C" bool fn_0221a140(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
