#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10043160[];

extern "C" void* fn_021c0e48(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10043160;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021c0eb4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021c0f08(void*, void*) { return true; }

extern "C" void fn_021c0f44(void*) {}

extern "C" unsigned data_104a9824;

extern "C" float data_104a9828;

extern "C" float data_104a982c;

extern "C" unsigned data_104a9830;

extern "C" const float data_10043158;

extern "C" const float data_1004315c;

extern "C" void fn_021c10b0() {
    data_104a9824 = 0;
    data_104a9828 = data_10043158;
    data_104a982c = data_1004315c;
    data_104a9830 = 0x8004efu;
}

extern "C" bool fn_021c10f0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021c1134(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c1140(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c114c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c1158(void*) { return false; }

extern "C" bool fn_021c1160(void*) { return false; }

extern "C" bool fn_021c1168(void* p) { return true; }

extern "C" bool fn_021c1170(void* p) { return false; }

extern "C" bool fn_021c1178(void* p) { return false; }

extern "C" bool fn_021c1180(void*) { return true; }

extern "C" void fn_021c1188(void*) {}

extern "C" void* fn_021c118c(void*, void*) { return 0; }

extern "C" int fn_021c1194(const void*) { return 0; }

extern "C" bool fn_021c119c(void*, void*, void*) { return true; }

extern "C" void* fn_021c11a4(const void*) { return 0; }

extern "C" bool fn_021c11ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c11c0(void*) {}

extern "C" void* fn_021c11c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c135c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488550, data_10488554, data_1004313c, Token,
                            data_10485ed4, data_10486d3c, data_1004312c, Token, data_10485ed0,
                            data_10486d38, data_1004311c);

extern "C" bool fn_021c1364(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
