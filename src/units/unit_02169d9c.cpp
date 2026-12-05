#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_021690f4(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021691f8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02169fe4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02169ff0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02169ffc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0216a008(void* p) { return false; }

extern "C" bool fn_0216a010(void* p) { return false; }

extern "C" bool fn_0216a018(void* p) { return true; }

extern "C" bool fn_0216a020(void* p) { return false; }

extern "C" bool fn_0216a028(void* p) { return false; }

extern "C" bool fn_0216a030(void* p) { return true; }

extern "C" void* fn_0216a03c(void*, void*) { return 0; }

extern "C" int fn_0216a044(const void*) { return 0; }

extern "C" bool fn_0216a04c(void* p) { return true; }

extern "C" void* fn_0216a054(const void*) { return 0; }

extern "C" bool fn_0216a05c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0216a070(void*) {}

extern "C" void* fn_0216a074(const void*, unsigned int) { return 0; }

extern "C" bool fn_0216a07c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487f94, data_10487f98, data_10033e08, Pointer,
                            data_10487f8c, data_10487f90, data_10033df8, Pointer, data_10485ed4,
                            data_10486d3c, data_10033de8, Pointer, data_10485ed0, data_10486d38,
                            data_10033dd8);

extern "C" bool fn_0216a084(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
