#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_102d1ec0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03502f88(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102d1ec0;
    void* member = (char*)storage + 16;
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

extern "C" void fn_0350301c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_035030f0(void* p) { return true; }

extern "C" unsigned data_10555948;

extern "C" float data_1055594c;

extern "C" float data_10555950;

extern "C" unsigned data_10555954;

extern "C" const float data_102d1eb8;

extern "C" const float data_102d1ebc;

extern "C" void fn_03503268() {
    data_10555948 = 0;
    data_1055594c = data_102d1eb8;
    data_10555950 = data_102d1ebc;
    data_10555954 = 0x8004efu;
}

extern "C" bool fn_035032a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_035032b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_035032c0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_035032cc(void* p) { return false; }

extern "C" bool fn_035032d4(void* p) { return false; }

extern "C" bool fn_035032e4(void* p) { return false; }

extern "C" bool fn_035032ec(void* p) { return false; }

extern "C" bool fn_035032f4(void* p) { return true; }

extern "C" void* fn_03503300(void*, void*) { return 0; }

extern "C" int fn_03503308(const void*) { return 0; }

extern "C" bool fn_03503310(void* p) { return true; }

extern "C" void* fn_03503318(const void*) { return 0; }

extern "C" bool fn_03503320(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03503334(void*) {}

extern "C" void* fn_03503338(const void*, unsigned int) { return 0; }

extern "C" bool fn_035034f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fdc4, data_1049404c, data_102d1e9c, Token,
                            data_10485ed4, data_10486d3c, data_102d1e8c, Token, data_10485ed0,
                            data_10486d38, data_102d1e7c);

extern "C" bool fn_035034fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
