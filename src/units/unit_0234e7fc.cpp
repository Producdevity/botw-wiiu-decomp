#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008c53c[];

extern "C" void* fn_0234e598(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1008c53c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0234e604(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0234e68c(void*, void*) { return true; }

extern "C" bool fn_0234ea10(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0234ea54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0234ea60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0234ea6c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0234ea78(void*) { return false; }

extern "C" bool fn_0234ea80(void*) { return false; }

extern "C" void fn_0234ea8c(void*) {}

extern "C" bool fn_0234ea90(void* p) { return false; }

extern "C" bool fn_0234ea98(void* p) { return false; }

extern "C" bool fn_0234eaa0(void*) { return true; }

extern "C" void fn_0234eaa8(void*) {}

extern "C" void* fn_0234eaac(void*, void*) { return 0; }

extern "C" int fn_0234eab4(const void*) { return 0; }

extern "C" bool fn_0234eabc(void*, void*, void*) { return true; }

extern "C" void* fn_0234eac4(const void*) { return 0; }

extern "C" bool fn_0234eacc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0234eae0(void*) {}

extern "C" void* fn_0234eae4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0234ec80(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a00c, data_1048a010, data_1008c50c, Token,
                            data_10485ed4, data_10486d3c, data_1008c4fc, Token, data_10485ed0,
                            data_10486d38, data_1008c4ec);

extern "C" bool fn_0234ec88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
