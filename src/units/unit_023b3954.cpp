#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009e1cc[];

extern "C" void* fn_023b36f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1009e1cc;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023b375c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023b37e4(void*, void*) { return true; }

extern "C" bool fn_023b3b68(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_023b3bac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b3bb8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b3bc4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023b3bd0(void*) { return false; }

extern "C" bool fn_023b3bd8(void*) { return false; }

extern "C" void fn_023b3be4(void*) {}

extern "C" bool fn_023b3be8(void* p) { return false; }

extern "C" bool fn_023b3bf0(void* p) { return false; }

extern "C" bool fn_023b3bf8(void*) { return true; }

extern "C" void fn_023b3c00(void*) {}

extern "C" void* fn_023b3c04(void*, void*) { return 0; }

extern "C" int fn_023b3c0c(const void*) { return 0; }

extern "C" bool fn_023b3c14(void*, void*, void*) { return true; }

extern "C" void* fn_023b3c1c(const void*) { return 0; }

extern "C" bool fn_023b3c24(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b3c38(void*) {}

extern "C" void* fn_023b3c3c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b3dd8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a5fc, data_1048a600, data_1009e1a0, Token,
                            data_10485ed4, data_10486d3c, data_1009e190, Token, data_10485ed0,
                            data_10486d38, data_1009e180);

extern "C" bool fn_023b3de0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
