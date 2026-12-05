#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100564cc[];

extern "C" void* fn_022147d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100564cc;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0221483c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02214890(void*, void*) { return true; }

extern "C" void fn_02214898(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" bool fn_02214a78(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02214abc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02214ac8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02214ad4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02214ae0(void*) { return false; }

extern "C" bool fn_02214ae8(void*) { return false; }

extern "C" bool fn_02214af0(void* p) { return true; }

extern "C" bool fn_02214af8(void* p) { return false; }

extern "C" bool fn_02214b00(void* p) { return false; }

extern "C" bool fn_02214b08(void*) { return true; }

extern "C" void fn_02214b10(void*) {}

extern "C" void* fn_02214b14(void*, void*) { return 0; }

extern "C" int fn_02214b1c(const void*) { return 0; }

extern "C" bool fn_02214b24(void*, void*, void*) { return true; }

extern "C" void* fn_02214b2c(const void*) { return 0; }

extern "C" bool fn_02214b34(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02214b48(void*) {}

extern "C" void* fn_02214b4c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02214ce4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488c60, data_10488c64, data_100564a8, Token,
                            data_10485ed4, data_10486d3c, data_10056498, Token, data_10485ed0,
                            data_10486d38, data_10056488);

extern "C" bool fn_02214cec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
