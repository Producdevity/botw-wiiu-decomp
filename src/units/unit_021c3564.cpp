#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10043848[];

extern "C" void* fn_021c327c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10043848;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021c32e8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021c333c(void*, void*) { return true; }

extern "C" void fn_021c33f8(void*) {}

extern "C" unsigned data_104a9894;

extern "C" float data_104a9898;

extern "C" float data_104a989c;

extern "C" unsigned data_104a98a0;

extern "C" const float data_10043840;

extern "C" const float data_10043844;

extern "C" void fn_021c3564() {
    data_104a9894 = 0;
    data_104a9898 = data_10043840;
    data_104a989c = data_10043844;
    data_104a98a0 = 0x8004efu;
}

extern "C" bool fn_021c35a4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021c35e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c35f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c3600(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c360c(void*) { return false; }

extern "C" bool fn_021c3614(void*) { return false; }

extern "C" bool fn_021c361c(void* p) { return true; }

extern "C" bool fn_021c3624(void* p) { return false; }

extern "C" bool fn_021c362c(void* p) { return false; }

extern "C" bool fn_021c3634(void*) { return true; }

extern "C" void fn_021c363c(void*) {}

extern "C" void* fn_021c3640(void*, void*) { return 0; }

extern "C" int fn_021c3648(const void*) { return 0; }

extern "C" bool fn_021c3650(void*, void*, void*) { return true; }

extern "C" void* fn_021c3658(const void*) { return 0; }

extern "C" bool fn_021c3660(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c3674(void*) {}

extern "C" void* fn_021c3678(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c3810(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488588, data_1048858c, data_10043824, Token,
                            data_10485ed4, data_10486d3c, data_10043814, Token, data_10485ed0,
                            data_10486d38, data_10043804);

extern "C" bool fn_021c3818(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
