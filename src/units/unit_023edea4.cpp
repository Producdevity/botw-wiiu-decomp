#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023ede3c(void* p) { return true; }

typedef int s32;

extern "C" void fn_02344994(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100a7edc;

namespace {
struct SubobjectOwner {
    char unknown_0[0x24];
    char member;
};
} // namespace

extern "C" void fn_023ede50(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_02344994(object);
    registration.second = &data_10263910;
    registration.first = &data_100a7edc;
    fn_030e9be0(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_023edef8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023edf04(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023edf10(void* p) { return false; }

extern "C" bool fn_023edf18(void* p) { return false; }

extern "C" bool fn_023edf20(void* p) { return true; }

extern "C" bool fn_023edf28(void* p) { return false; }

extern "C" bool fn_023edf30(void* p) { return false; }

extern "C" bool fn_023edf38(void* p) { return true; }

extern "C" void* fn_023edf44(void*, void*) { return 0; }

extern "C" int fn_023edf4c(const void*) { return 0; }

extern "C" bool fn_023edf54(void* p) { return true; }

extern "C" void* fn_023edf5c(const void*) { return 0; }

extern "C" bool fn_023edf64(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023edf78(void*) {}

extern "C" void* fn_023edf7c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023edf84(void*, const void*) { return true; }

extern "C" void* fn_023edf8c(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_023edfe4, Token, data_1048a900, data_1048a904,
                            data_100a7ecc, Token, data_104877bc, data_104877c0, data_100a7e7c,
                            Pointer, data_1048739c, data_104873a0, data_100a7e6c, Token,
                            data_10487388, data_10487384, data_100a7e5c, Token, data_10487130,
                            data_10487158, data_100a7e4c, Pointer, data_10485ed4, data_10486d3c,
                            data_100a7e3c, Token, data_10485ed0, data_10486d38, data_100a7e2c);

extern "C" bool fn_023edfe4(const void*, const RuntimeTag* other) {
    return RuntimeType_023edfe4::isDerivedFrom(other);
}
