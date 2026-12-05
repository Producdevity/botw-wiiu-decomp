#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009cc30[];

extern "C" void* fn_023ab244(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1009cc30;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023ab2b4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023ab3e0(void*, void*) { return true; }

extern "C" bool fn_023ab860(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_023ab8a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023ab8b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023ab8bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023ab8c8(void*) { return false; }

extern "C" bool fn_023ab8d0(void*) { return false; }

extern "C" void fn_023ab8dc(void*) {}

extern "C" bool fn_023ab8e0(void* p) { return false; }

extern "C" bool fn_023ab8e8(void* p) { return false; }

extern "C" bool fn_023ab8f0(void*) { return true; }

extern "C" void fn_023ab8f8(void*) {}

extern "C" void* fn_023ab8fc(void*, void*) { return 0; }

extern "C" int fn_023ab904(const void*) { return 0; }

extern "C" bool fn_023ab90c(void*, void*, void*) { return true; }

extern "C" void* fn_023ab914(const void*) { return 0; }

extern "C" bool fn_023ab91c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ab930(void*) {}

extern "C" void* fn_023ab934(const void*, unsigned int) { return 0; }

extern "C" bool fn_023abad0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a584, data_1048a588, data_1009cbf8, Token,
                            data_10485ed4, data_10486d3c, data_1009cbe8, Token, data_10485ed0,
                            data_10486d38, data_1009cbd8);

extern "C" bool fn_023abad8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
