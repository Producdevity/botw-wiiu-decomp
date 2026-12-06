#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0239a158(void* object, unsigned flags);

extern "C" void fn_0239abd8(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x34);
        fn_0378da14(static_cast<unsigned char*>(object) + 0x18);
        fn_0239a158(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

typedef int s32;

extern "C" void fn_0239a238(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10098dd8;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x14];
    unsigned char member_14[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0239ad6c(void* object) {
    TypeRecord record;

    fn_0239a238(object);
    record.base = &data_10263910;
    record.type = &data_10098dd8;
    fn_030e9b44(object, static_cast<SubobjectOwner*>(object)->member_14, &record.type);
}

extern "C" bool fn_0239b08c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239b098(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0239b0a4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0239b0b0(void* p) { return false; }

extern "C" bool fn_0239b0b8(void* p) { return false; }

extern "C" bool fn_0239b0c0(void* p) { return true; }

extern "C" bool fn_0239b0c8(void* p) { return false; }

extern "C" bool fn_0239b0d0(void* p) { return false; }

extern "C" bool fn_0239b0d8(void* p) { return true; }

extern "C" void* fn_0239b0e4(void*, void*) { return 0; }

extern "C" int fn_0239b0ec(const void*) { return 0; }

extern "C" bool fn_0239b0f4(void* p) { return true; }

extern "C" void* fn_0239b0fc(const void*) { return 0; }

extern "C" bool fn_0239b104(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0239b118(void*) {}

extern "C" void* fn_0239b11c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239b124(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a42c, data_1048a430, data_10098dc8, Pointer,
                            data_1048a41c, data_1048a420, data_10098d88, Pointer, data_10485ed4,
                            data_10486d3c, data_10098d68, Pointer, data_10485ed0, data_10486d38,
                            data_10098d58);

extern "C" bool fn_0239b12c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
