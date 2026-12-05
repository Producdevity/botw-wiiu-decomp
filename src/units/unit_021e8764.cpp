#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1004c4f4[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021e83d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004c4f4;
    void* member = (char*)storage + 16;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned char*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e846c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021e84c0(void* p) { return true; }

extern "C" unsigned data_104aac34;

extern "C" float data_104aac38;

extern "C" float data_104aac3c;

extern "C" unsigned data_104aac40;

extern "C" const float data_1004c4ec;

extern "C" const float data_1004c4f0;

extern "C" void fn_021e8764() {
    data_104aac34 = 0;
    data_104aac38 = data_1004c4ec;
    data_104aac3c = data_1004c4f0;
    data_104aac40 = 0x8004efu;
}

extern "C" bool fn_021e87a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e87b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e87bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e87c8(void* p) { return false; }

extern "C" bool fn_021e87d0(void* p) { return false; }

extern "C" bool fn_021e87d8(void* p) { return true; }

extern "C" bool fn_021e87e0(void* p) { return false; }

extern "C" bool fn_021e87e8(void* p) { return false; }

extern "C" bool fn_021e87f0(void* p) { return true; }

extern "C" void* fn_021e87fc(void*, void*) { return 0; }

extern "C" int fn_021e8804(const void*) { return 0; }

extern "C" bool fn_021e880c(void* p) { return true; }

extern "C" void* fn_021e8814(const void*) { return 0; }

extern "C" bool fn_021e881c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e8830(void*) {}

extern "C" void* fn_021e8834(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e883c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048884c, data_10488850, data_1004c4d4, Token,
                            data_10485ed4, data_10486d3c, data_1004c4c4, Token, data_10485ed0,
                            data_10486d38, data_1004c4b4);

extern "C" bool fn_021e8854(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
