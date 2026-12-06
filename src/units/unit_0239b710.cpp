#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0239b508(void* p) { return true; }

typedef int s32;

extern "C" void fn_02344994(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10098fd8;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x24];
    unsigned char member_24[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0239b594(void* object) {
    TypeRecord record;

    fn_02344994(object);
    record.base = &data_10263910;
    record.type = &data_10098fd8;
    fn_030e9aa8(object, static_cast<SubobjectOwner*>(object)->member_24, &record.type);
}

extern "C" bool fn_0239b764(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239b770(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0239b77c(void* p) { return false; }

extern "C" bool fn_0239b784(void* p) { return false; }

extern "C" bool fn_0239b78c(void* p) { return true; }

extern "C" bool fn_0239b794(void* p) { return false; }

extern "C" bool fn_0239b79c(void* p) { return false; }

extern "C" bool fn_0239b7a4(void* p) { return true; }

extern "C" void* fn_0239b7b0(void*, void*) { return 0; }

extern "C" int fn_0239b7b8(const void*) { return 0; }

extern "C" bool fn_0239b7c0(void* p) { return true; }

extern "C" void* fn_0239b7c8(const void*) { return 0; }

extern "C" bool fn_0239b7d0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0239b7e4(void*) {}

extern "C" void* fn_0239b7e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239b7f0(void*, const void*) { return true; }

extern "C" void* fn_0239b7f8(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_0239b850, Token, data_1048a43c, data_1048a440,
                            data_10098fc8, Token, data_104877bc, data_104877c0, data_10098f88,
                            Pointer, data_1048739c, data_104873a0, data_10098f78, Token,
                            data_10487388, data_10487384, data_10098f68, Token, data_10487130,
                            data_10487158, data_10098f58, Pointer, data_10485ed4, data_10486d3c,
                            data_10098f48, Token, data_10485ed0, data_10486d38, data_10098f38);

extern "C" bool fn_0239b850(const void*, const RuntimeTag* other) {
    return RuntimeType_0239b850::isDerivedFrom(other);
}
