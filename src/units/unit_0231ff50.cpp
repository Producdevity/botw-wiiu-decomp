#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10085900[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0231f9bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10085900;
    void* member = (char*)storage + 16;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned char*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231fa5c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0231fab0(void* p) { return true; }

extern "C" bool fn_02320178(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02320184(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02320190(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0232019c(void* p) { return false; }

extern "C" bool fn_023201a4(void* p) { return false; }

extern "C" bool fn_023201ac(void* p) { return true; }

extern "C" bool fn_023201b4(void* p) { return false; }

extern "C" bool fn_023201bc(void* p) { return false; }

extern "C" bool fn_023201c4(void* p) { return true; }

extern "C" void* fn_023201d0(void*, void*) { return 0; }

extern "C" int fn_023201d8(const void*) { return 0; }

extern "C" bool fn_023201e0(void* p) { return true; }

extern "C" void* fn_023201e8(const void*) { return 0; }

extern "C" bool fn_023201f0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02320204(void*) {}

extern "C" void* fn_02320208(const void*, unsigned int) { return 0; }

extern "C" bool fn_023203c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489de8, data_10489dec, data_100858a0, Token,
                            data_10485ed4, data_10486d3c, data_10085890, Token, data_10485ed0,
                            data_10486d38, data_10085880);

extern "C" bool fn_023203c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
