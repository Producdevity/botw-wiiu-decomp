#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_032ca7cc(void*, const void*);

extern "C" unsigned char data_102a8260[];

extern "C" void* fn_032c9fa4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_032ca7cc(storage, a);
    *(const void**)((char*)storage + 12) = data_102a8260;
    *(unsigned*)((char*)storage + 64) = 0;
    *(unsigned*)((char*)storage + 68) = 0;
    return storage;
}

extern "C" bool fn_032ca408(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_032ca44c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032ca458(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032ca464(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032ca470(void*) { return false; }

extern "C" bool fn_032ca478(void*) { return false; }

extern "C" bool fn_032ca480(void* p) { return true; }

extern "C" bool fn_032ca488(void* p) { return false; }

extern "C" bool fn_032ca490(void* p) { return false; }

extern "C" bool fn_032ca498(void*) { return true; }

extern "C" void fn_032ca4a0(void*) {}

extern "C" void* fn_032ca4a4(void*, void*) { return 0; }

extern "C" int fn_032ca4ac(const void*) { return 0; }

extern "C" bool fn_032ca4b4(void*, void*, void*) { return true; }

extern "C" void* fn_032ca4bc(const void*) { return 0; }

extern "C" bool fn_032ca4c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032ca4d8(void*) {}

extern "C" void* fn_032ca4dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_032ca674(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fdd8, data_10492cec, data_102a821c, Pointer,
                            data_104874b0, data_104874bc, data_102a820c, Pointer, data_10485ed4,
                            data_10486d3c, data_102a81fc, Pointer, data_10485ed0, data_10486d38,
                            data_102a81ec);

extern "C" bool fn_032ca67c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
