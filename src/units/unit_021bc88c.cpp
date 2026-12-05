#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004244c[];

extern "C" void* fn_021bc618(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004244c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021bc684(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021bc6d8(void*, void*) { return true; }

extern "C" void fn_021bc720(void*) {}

extern "C" unsigned data_104a9674;

extern "C" float data_104a9678;

extern "C" float data_104a967c;

extern "C" unsigned data_104a9680;

extern "C" const float data_10042444;

extern "C" const float data_10042448;

extern "C" void fn_021bc88c() {
    data_104a9674 = 0;
    data_104a9678 = data_10042444;
    data_104a967c = data_10042448;
    data_104a9680 = 0x8004efu;
}

extern "C" bool fn_021bc8cc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021bc910(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021bc91c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021bc928(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021bc934(void*) { return false; }

extern "C" bool fn_021bc93c(void*) { return false; }

extern "C" bool fn_021bc944(void* p) { return true; }

extern "C" bool fn_021bc94c(void* p) { return false; }

extern "C" bool fn_021bc954(void* p) { return false; }

extern "C" bool fn_021bc95c(void*) { return true; }

extern "C" void fn_021bc964(void*) {}

extern "C" void* fn_021bc968(void*, void*) { return 0; }

extern "C" int fn_021bc970(const void*) { return 0; }

extern "C" bool fn_021bc978(void*, void*, void*) { return true; }

extern "C" void* fn_021bc980(const void*) { return 0; }

extern "C" bool fn_021bc988(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021bc99c(void*) {}

extern "C" void* fn_021bc9a0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021bcb38(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488500, data_10488504, data_10042428, Token,
                            data_10485ed4, data_10486d3c, data_10042418, Token, data_10485ed0,
                            data_10486d38, data_10042408);

extern "C" bool fn_021bcb40(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
