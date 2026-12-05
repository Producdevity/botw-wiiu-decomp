#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000e3e8[];

extern "C" void* fn_0207d728(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1000e3e8;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0207d798(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0207d7ec(void*, void*) { return true; }

extern "C" unsigned char data_1000e3c0[];

extern "C" unsigned char data_1000e3cc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0207d9bc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000e3c0;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000e3cc;
    }
    fn_030e9b44(self, (char*)self + 20, &key);
}

extern "C" bool fn_0207da90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207da9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207daa8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0207dab4(void*) { return false; }

extern "C" bool fn_0207dabc(void*) { return false; }

extern "C" bool fn_0207dac4(void* p) { return true; }

extern "C" bool fn_0207dacc(void* p) { return false; }

extern "C" bool fn_0207dad4(void* p) { return false; }

extern "C" bool fn_0207dadc(void*) { return true; }

extern "C" void fn_0207dae4(void*) {}

extern "C" void* fn_0207dae8(void*, void*) { return 0; }

extern "C" int fn_0207daf0(const void*) { return 0; }

extern "C" bool fn_0207daf8(void*, void*, void*) { return true; }

extern "C" void* fn_0207db00(const void*) { return 0; }

extern "C" bool fn_0207db08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207db1c(void*) {}

extern "C" void* fn_0207db20(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207db28(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486fa0, data_10486fa4, data_1000e3a8, Token,
                            data_10485ed4, data_10486d3c, data_1000e398, Token, data_10485ed0,
                            data_10486d38, data_1000e388);

extern "C" bool fn_0207db30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
