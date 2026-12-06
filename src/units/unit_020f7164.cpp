#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_020f6cf4(void* p) { return false; }

extern "C" bool fn_020f6cfc(void* p) { return false; }

extern "C" float fn_020f6d04(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" bool fn_020f6d10(void* p) { return true; }

extern "C" bool fn_020f6f4c(void* p) { return true; }

typedef int s32;

extern "C" void fn_02344994(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1001f694;

namespace {
struct MemberPairBinder {
    char unknown_0[0x24];
    char member_24[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_020f7110(void* object) {
    Pair pair;

    fn_02344994(object);
    pair.second = &data_10263910;
    pair.first = &data_1001f694;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_24, &pair.first);
}

extern "C" bool fn_020f738c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020f7398(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020f73a4(void* p) { return false; }

extern "C" bool fn_020f73ac(void* p) { return false; }

extern "C" bool fn_020f73b4(void* p) { return true; }

extern "C" bool fn_020f73bc(void* p) { return false; }

extern "C" bool fn_020f73c4(void* p) { return false; }

extern "C" bool fn_020f73cc(void* p) { return true; }

extern "C" void* fn_020f73d8(void*, void*) { return 0; }

extern "C" int fn_020f73e0(const void*) { return 0; }

extern "C" bool fn_020f73e8(void* p) { return true; }

extern "C" void* fn_020f73f0(const void*) { return 0; }

extern "C" bool fn_020f73f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020f740c(void*) {}

extern "C" void* fn_020f7410(const void*, unsigned int) { return 0; }

extern "C" bool fn_020f7418(void*, const void*) { return true; }

extern "C" void* fn_020f7420(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_020f7478, Token, data_104877c4, data_104877c8,
                            data_1001f654, Token, data_104877bc, data_104877c0, data_1001f604,
                            Pointer, data_1048739c, data_104873a0, data_1001f5f4, Token,
                            data_10487388, data_10487384, data_1001f5e4, Token, data_10487130,
                            data_10487158, data_1001f5d4, Pointer, data_10485ed4, data_10486d3c,
                            data_1001f5c4, Token, data_10485ed0, data_10486d38, data_1001f5b4);

extern "C" bool fn_020f7478(const void*, const RuntimeTag* other) {
    return RuntimeType_020f7478::isDerivedFrom(other);
}
