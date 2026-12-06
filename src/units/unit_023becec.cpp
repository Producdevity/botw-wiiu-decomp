#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023beb34(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_023beb90(void* p) { return true; }

extern "C" void fn_024384e0(void*);

extern "C" void fn_02950aa0(void*, int, float);

extern "C" void fn_02950ad8(void*, int, float);

namespace {
struct OwnerFloatPairContext {
    void* owner;
    char unknown_4[0x5C];
    float* first;
    float* second;
};
} // namespace

extern "C" void fn_023bebf8(void* object) {
    fn_024384e0(object);
    fn_02950aa0(static_cast<OwnerFloatPairContext*>(object)->owner, 1,
                *static_cast<OwnerFloatPairContext*>(object)->first);
    fn_02950ad8(static_cast<OwnerFloatPairContext*>(object)->owner, 1,
                *static_cast<OwnerFloatPairContext*>(object)->second);
}

extern "C" bool fn_023bed40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023bed4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023bed58(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023bed64(void* p) { return false; }

extern "C" bool fn_023bed6c(void* p) { return false; }

extern "C" bool fn_023bed74(void* p) { return true; }

extern "C" bool fn_023bed7c(void* p) { return false; }

extern "C" bool fn_023bed84(void* p) { return false; }

extern "C" bool fn_023bed8c(void* p) { return true; }

extern "C" void* fn_023bed98(void*, void*) { return 0; }

extern "C" int fn_023beda0(const void*) { return 0; }

extern "C" bool fn_023beda8(void* p) { return true; }

extern "C" void* fn_023bedb0(const void*) { return 0; }

extern "C" bool fn_023bedb8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023bedcc(void*) {}

extern "C" void* fn_023bedd0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023bedd8(void*, const void*) { return true; }

extern "C" bool fn_023bee44(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a6c8, data_1048a6c4, data_100a0678, Pointer,
                            data_10489210, data_1048920c, data_100a0668, Pointer, data_10487130,
                            data_10487158, data_100a0658, Token, data_10485ed4, data_10486d3c,
                            data_100a0648, Token, data_10485ed0, data_10486d38, data_100a0638);

extern "C" bool fn_023bee4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
