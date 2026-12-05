#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1009bc7c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023a748c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1009bc7c;
    *(int*)((char*)storage + 16) = 0;
    void* field = (char*)storage + 16;
    void* member = (char*)field + 4;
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

extern "C" void fn_023a752c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023a7650(void* p) { return true; }

extern "C" unsigned data_104bf8f8;

extern "C" float data_104bf8fc;

extern "C" float data_104bf900;

extern "C" unsigned data_104bf904;

extern "C" const float data_1009bc74;

extern "C" const float data_1009bc78;

extern "C" void fn_023a77e4() {
    data_104bf8f8 = 0;
    data_104bf8fc = data_1009bc74;
    data_104bf900 = data_1009bc78;
    data_104bf904 = 0x8004efu;
}

extern "C" bool fn_023a7824(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a7830(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a783c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a7848(void* p) { return false; }

extern "C" bool fn_023a7850(void* p) { return false; }

extern "C" bool fn_023a7860(void* p) { return false; }

extern "C" bool fn_023a7868(void* p) { return false; }

extern "C" bool fn_023a7870(void* p) { return true; }

extern "C" void* fn_023a787c(void*, void*) { return 0; }

extern "C" int fn_023a7884(const void*) { return 0; }

extern "C" bool fn_023a788c(void* p) { return true; }

extern "C" void* fn_023a7894(const void*) { return 0; }

extern "C" bool fn_023a789c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a78b0(void*) {}

extern "C" void* fn_023a78b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a7a70(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a524, data_1048a528, data_1009bc48, Token,
                            data_10485ed4, data_10486d3c, data_1009bc38, Token, data_10485ed0,
                            data_10486d38, data_1009bc28);

extern "C" bool fn_023a7a78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
