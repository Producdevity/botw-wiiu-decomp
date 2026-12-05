#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022e92c4(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1007a7c0[];

extern "C" void* fn_022e92cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1007a7c0;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022e9338(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022e944c(void*, void*) { return true; }

extern "C" unsigned data_104b566c;

extern "C" float data_104b5670;

extern "C" float data_104b5674;

extern "C" unsigned data_104b5678;

extern "C" const float data_1007a7b8;

extern "C" const float data_1007a7bc;

extern "C" void fn_022e95bc() {
    data_104b566c = 0;
    data_104b5670 = data_1007a7b8;
    data_104b5674 = data_1007a7bc;
    data_104b5678 = 0x8004efu;
}

extern "C" bool fn_022e95fc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_022e9640(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e964c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e9658(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e9664(void*) { return false; }

extern "C" bool fn_022e966c(void*) { return false; }

extern "C" void fn_022e9678(void*) {}

extern "C" bool fn_022e967c(void* p) { return false; }

extern "C" bool fn_022e9684(void* p) { return false; }

extern "C" bool fn_022e968c(void*) { return true; }

extern "C" void fn_022e9694(void*) {}

extern "C" void* fn_022e9698(void*, void*) { return 0; }

extern "C" int fn_022e96a0(const void*) { return 0; }

extern "C" bool fn_022e96a8(void*, void*, void*) { return true; }

extern "C" void* fn_022e96b0(const void*) { return 0; }

extern "C" bool fn_022e96b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e96cc(void*) {}

extern "C" void* fn_022e96d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e986c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104899c4, data_104899c8, data_1007a770, Token,
                            data_10485ed4, data_10486d3c, data_1007a760, Token, data_10485ed0,
                            data_10486d38, data_1007a750);

extern "C" bool fn_022e9874(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
