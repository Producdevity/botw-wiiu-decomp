#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0x74, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_022e4408(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022e4748(void*, const void*);

extern "C" unsigned char data_10079744[];

extern "C" void* fn_022e4468(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_022e4748(storage, arg);
    *(const void**)((char*)storage + 12) = data_10079744;
    return storage;
}

extern "C" void fn_022e48b4(void* object, unsigned flags);

extern "C" void fn_022e44cc(void* object, unsigned flags) {
    teardown::destroy<fn_022e48b4, 0, 0>(object, flags);
}

extern "C" bool fn_022e4598(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e45a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e45b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e45bc(void*) { return false; }

extern "C" bool fn_022e45c4(void*) { return false; }

extern "C" bool fn_022e45cc(void* p) { return true; }

extern "C" bool fn_022e45d4(void* p) { return false; }

extern "C" bool fn_022e45dc(void* p) { return false; }

extern "C" bool fn_022e45e4(void*) { return true; }

extern "C" void fn_022e45ec(void*) {}

extern "C" void* fn_022e45f0(void*, void*) { return 0; }

extern "C" int fn_022e45f8(const void*) { return 0; }

extern "C" bool fn_022e4600(void*, void*, void*) { return true; }

extern "C" void* fn_022e4608(const void*) { return 0; }

extern "C" bool fn_022e4610(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e4624(void*) {}

extern "C" void* fn_022e4628(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e4630(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048995c, data_10489960, data_10079730, Pointer,
                            data_1048994c, data_10489950, data_10079720, Pointer, data_10485ed4,
                            data_10486d3c, data_10079710, Pointer, data_10485ed0, data_10486d38,
                            data_10079700);

extern "C" bool fn_022e4638(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" float fn_022e4734(void* object) {
    char** source = (char**)((char*)object + 16);
    float value = *(float*)*source;
    return *(float*)((char*)object + 96) + value;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022e48b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022e4908(void* p) { return true; }

extern "C" bool fn_022e5370(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022e53b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e53c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e53cc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e53d8(void* p) { return false; }

extern "C" bool fn_022e53e0(void* p) { return false; }

extern "C" bool fn_022e53e8(void* p) { return true; }

extern "C" bool fn_022e53f0(void* p) { return false; }

extern "C" bool fn_022e53f8(void* p) { return false; }

extern "C" bool fn_022e5400(void* p) { return true; }

extern "C" void* fn_022e540c(void*, void*) { return 0; }

extern "C" int fn_022e5414(const void*) { return 0; }

extern "C" bool fn_022e541c(void* p) { return true; }

extern "C" void* fn_022e5424(const void*) { return 0; }

extern "C" bool fn_022e542c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e5440(void*) {}

extern "C" void* fn_022e5444(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e55dc(void*, const void*) { return true; }
