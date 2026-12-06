#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c85c54(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c85ca8(const unsigned char*) { return false; }

extern "C" void fn_02c85cb0(void*) {}

extern "C" void* fn_02c6430c(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_101cd8c0;

namespace {
struct Triple {
    int first;
    int second;
    int third;
};

struct TripleListInitTarget {
    char unknown_0[0xC];
    int* vtable;
    char unknown_10[0x4];
    Triple list;
    int flag;
};
} // namespace

extern "C" void* fn_02c85cb4(void* self, const void* source) {
    if (self != 0 || (self = fn_0308e578(0x24)) != 0) {
        fn_02c6430c(self, source);
        Triple* list = &static_cast<TripleListInitTarget*>(self)->list;
        static_cast<TripleListInitTarget*>(self)->vtable = &data_101cd8c0;
        if (list != 0 || (list = (Triple*)fn_0308e578(sizeof(Triple))) != 0) {
            list->first = 0;
            list->second = 0;
            list->third = 0;
        }
        static_cast<TripleListInitTarget*>(self)->flag = 0;
    }
    return self;
}

extern "C" bool fn_02c86830(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02c86874(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c86880(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c8688c(void* p) { return false; }

extern "C" bool fn_02c86894(void* p) { return false; }

extern "C" bool fn_02c8689c(void* p) { return true; }

extern "C" bool fn_02c868a4(void* p) { return true; }

extern "C" bool fn_02c868ac(void* p) { return false; }

extern "C" bool fn_02c868b4(void* p) { return false; }

extern "C" bool fn_02c868bc(void* p) { return true; }

extern "C" void* fn_02c868c8(void*, void*) { return 0; }

extern "C" int fn_02c868d0(const void*) { return 0; }

extern "C" bool fn_02c868d8(void* p) { return true; }

extern "C" void* fn_02c868e0(const void*) { return 0; }

extern "C" bool fn_02c868e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c868fc(void*) {}

extern "C" void* fn_02c86900(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c86a98(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fee0, data_10490f84, data_101cd854, Pointer,
                            data_1048999c, data_104899a0, data_101cd844, Pointer, data_10487130,
                            data_10487158, data_101cd834, Token, data_10485ed4, data_10486d3c,
                            data_101cd824, Token, data_10485ed0, data_10486d38, data_101cd814);

extern "C" bool fn_02c86aa0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
