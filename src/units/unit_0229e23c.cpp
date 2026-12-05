#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_032d173c(void*, const void*);

extern "C" unsigned char data_1006fa98[];

extern "C" void* fn_0229de48(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_032d173c(storage, a);
    *(const void**)((char*)storage + 12) = data_1006fa98;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_032d17a0(void* object, unsigned flags);

extern "C" void fn_0229deb4(void* object, unsigned flags) {
    teardown::destroy<fn_032d17a0, 0, 0>(object, flags);
}

extern "C" bool fn_0229e290(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0229e2d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229e2e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0229e2ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229e2f8(void*) { return false; }

extern "C" bool fn_0229e300(void*) { return false; }

extern "C" bool fn_0229e308(void* p) { return true; }

extern "C" bool fn_0229e310(void* p) { return false; }

extern "C" bool fn_0229e318(void* p) { return false; }

extern "C" bool fn_0229e320(void*) { return true; }

extern "C" void fn_0229e328(void*) {}

extern "C" void* fn_0229e32c(void*, void*) { return 0; }

extern "C" int fn_0229e334(const void*) { return 0; }

extern "C" bool fn_0229e33c(void*, void*, void*) { return true; }

extern "C" void* fn_0229e344(const void*) { return 0; }

extern "C" bool fn_0229e34c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229e360(void*) {}

extern "C" void* fn_0229e364(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229e4fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104895a8, data_104895ac, data_1006fa64, Pointer,
                            data_104895a0, data_104895a4, data_1006fa54, Pointer, data_10485ed4,
                            data_10486d3c, data_1006fa44, Pointer, data_10485ed0, data_10486d38,
                            data_1006fa34);

extern "C" bool fn_0229e504(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
