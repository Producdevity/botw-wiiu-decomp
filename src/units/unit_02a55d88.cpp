#include "botw/teardown.h"
#include "botw/descriptor_predicate.h"

extern "C" bool fn_02a55a68(void* p) { return false; }

extern "C" bool fn_02a55a70(void* p) { return false; }

extern "C" bool fn_02a55a78(void* p) { return true; }

extern "C" bool fn_02a55a80(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a55a8c(void* storage) {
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

extern "C" void fn_02a55b68(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" const int data_1018da40;

extern "C" const int data_10263910;

extern "C" void fn_0314b3a8(void* receiver, void* object, const void* descriptor);

extern "C" void fn_02a55cd0(void* receiver, char* base) {
    char* object = base + 20;
    if (object) {
        descriptor_predicate::Descriptor descriptor;
        descriptor.dispatch = &data_10263910;
        descriptor.payload = &data_1018da40;
        fn_0314b3a8(receiver, object, &descriptor);
    }
}
