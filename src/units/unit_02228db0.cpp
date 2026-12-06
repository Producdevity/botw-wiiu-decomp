#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_022288f8(void* p) { return *(unsigned*)(*(char**)((char*)p + 56) + 0); }

extern "C" void fn_021f5de0(void*, const void*);

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_1005ba50;

namespace {
struct Triple {
    int first;
    int second;
    int third;
};

struct TripleListOwner {
    char unknown_0[0xC];
    int* vtable;
    char unknown_10[0x18];
    Triple list;
    unsigned char flag;
};
} // namespace

extern "C" void* fn_02228904(void* self, const void* source) {
    if (self != 0 || (self = fn_0308e578(0x38)) != 0) {
        fn_021f5de0(self, source);
        Triple* list = &static_cast<TripleListOwner*>(self)->list;
        static_cast<TripleListOwner*>(self)->vtable = &data_1005ba50;
        if (list != 0 || (list = (Triple*)fn_0308e578(sizeof(Triple))) != 0) {
            list->first = 0;
            list->second = 0;
            list->third = 0;
        }
        static_cast<TripleListOwner*>(self)->flag = 0;
    }
    return self;
}

extern "C" void fn_021f5e78(void* object, unsigned flags);

extern "C" void fn_02228994(void* object, unsigned flags) {
    teardown::destroy<fn_021f5e78, 0, 0>(object, flags);
}

extern "C" bool fn_022289e8(void* p) { return true; }

extern "C" bool fn_02228e04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02228e10(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02228e1c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02228e28(void* p) { return false; }

extern "C" bool fn_02228e30(void* p) { return false; }

extern "C" bool fn_02228e38(void* p) { return true; }

extern "C" bool fn_02228e40(void* p) { return false; }

extern "C" bool fn_02228e48(void* p) { return false; }

extern "C" bool fn_02228e50(void* p) { return true; }

extern "C" void* fn_02228e5c(void*, void*) { return 0; }

extern "C" int fn_02228e64(const void*) { return 0; }

extern "C" bool fn_02228e6c(void* p) { return true; }

extern "C" void* fn_02228e74(const void*) { return 0; }

extern "C" bool fn_02228e7c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02228e90(void*) {}

extern "C" void* fn_02228e94(const void*, unsigned int) { return 0; }

extern "C" bool fn_02228e9c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488e7c, data_10488e80, data_1005ba18, Pointer,
                            data_10488978, data_1048897c, data_1005ba08, Pointer, data_10485ed4,
                            data_10486d3c, data_1005b9f8, Pointer, data_10485ed0, data_10486d38,
                            data_1005b9e8);

extern "C" bool fn_02228ea4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
