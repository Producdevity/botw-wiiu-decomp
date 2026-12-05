#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0326a074(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int data_1029afe8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0326a0c8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1029afe8;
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

extern "C" void fn_0326a15c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0326a240(void* p) { return true; }

extern "C" unsigned data_1054c96c;

extern "C" float data_1054c970;

extern "C" float data_1054c974;

extern "C" unsigned data_1054c978;

extern "C" const float data_1029afe0;

extern "C" const float data_1029afe4;

extern "C" void fn_0326a3b8() {
    data_1054c96c = 0;
    data_1054c970 = data_1029afe0;
    data_1054c974 = data_1029afe4;
    data_1054c978 = 0x8004efu;
}

extern "C" bool fn_0326a3f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0326a404(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0326a410(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0326a41c(void* p) { return false; }

extern "C" bool fn_0326a424(void* p) { return false; }

extern "C" bool fn_0326a434(void* p) { return false; }

extern "C" bool fn_0326a43c(void* p) { return false; }

extern "C" bool fn_0326a444(void* p) { return true; }

extern "C" void* fn_0326a450(void*, void*) { return 0; }

extern "C" int fn_0326a458(const void*) { return 0; }

extern "C" bool fn_0326a460(void* p) { return true; }

extern "C" void* fn_0326a468(const void*) { return 0; }

extern "C" bool fn_0326a470(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0326a484(void*) {}

extern "C" void* fn_0326a488(const void*, unsigned int) { return 0; }

extern "C" bool fn_0326a644(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fe0c, data_10492924, data_1029afc4, Token,
                            data_10485ed4, data_10486d3c, data_1029afb4, Token, data_10485ed0,
                            data_10486d38, data_1029afa4);

extern "C" bool fn_0326a64c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
