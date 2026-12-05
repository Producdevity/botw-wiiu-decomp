#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100be520[];

extern "C" void* fn_0246e360(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100be520;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0246e3cc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0246e458(void*, void*) { return true; }

extern "C" unsigned data_104c94c4;

extern "C" float data_104c94c8;

extern "C" float data_104c94cc;

extern "C" unsigned data_104c94d0;

extern "C" const float data_100be518;

extern "C" const float data_100be51c;

extern "C" void fn_0246e5c8() {
    data_104c94c4 = 0;
    data_104c94c8 = data_100be518;
    data_104c94cc = data_100be51c;
    data_104c94d0 = 0x8004efu;
}

extern "C" bool fn_0246e608(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0246e64c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0246e658(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0246e664(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0246e670(void*) { return false; }

extern "C" bool fn_0246e678(void*) { return false; }

extern "C" void fn_0246e684(void*) {}

extern "C" bool fn_0246e688(void* p) { return false; }

extern "C" bool fn_0246e690(void* p) { return false; }

extern "C" bool fn_0246e698(void*) { return true; }

extern "C" void fn_0246e6a0(void*) {}

extern "C" void* fn_0246e6a4(void*, void*) { return 0; }

extern "C" int fn_0246e6ac(const void*) { return 0; }

extern "C" bool fn_0246e6b4(void*, void*, void*) { return true; }

extern "C" void* fn_0246e6bc(const void*) { return 0; }

extern "C" bool fn_0246e6c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0246e6d8(void*) {}

extern "C" void* fn_0246e6dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0246e878(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b060, data_1048b064, data_100be4fc, Token,
                            data_10485ed4, data_10486d3c, data_100be4ec, Token, data_10485ed0,
                            data_10486d38, data_100be4dc);

extern "C" bool fn_0246e880(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
