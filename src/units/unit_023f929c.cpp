#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100a928c[];

extern "C" void* fn_023f8fec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100a928c;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023f905c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023f90b0(void*, void*) { return true; }

extern "C" void fn_023f90b8(void* p) { *(int*)((char*)p + 20) = 0; }

extern "C" void fn_023f9130(void*) {}

extern "C" bool fn_023f94b0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_023f94f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023f9500(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023f950c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023f9518(void*) { return false; }

extern "C" bool fn_023f9520(void*) { return false; }

extern "C" bool fn_023f9528(void* p) { return true; }

extern "C" bool fn_023f9530(void* p) { return false; }

extern "C" bool fn_023f9538(void* p) { return false; }

extern "C" bool fn_023f9540(void*) { return true; }

extern "C" void fn_023f9548(void*) {}

extern "C" void* fn_023f954c(void*, void*) { return 0; }

extern "C" int fn_023f9554(const void*) { return 0; }

extern "C" bool fn_023f955c(void*, void*, void*) { return true; }

extern "C" void* fn_023f9564(const void*) { return 0; }

extern "C" bool fn_023f956c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023f9580(void*) {}

extern "C" void* fn_023f9584(const void*, unsigned int) { return 0; }

extern "C" bool fn_023f971c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a960, data_1048a964, data_100a925c, Token,
                            data_10485ed4, data_10486d3c, data_100a924c, Token, data_10485ed0,
                            data_10486d38, data_100a923c);

extern "C" bool fn_023f9724(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
