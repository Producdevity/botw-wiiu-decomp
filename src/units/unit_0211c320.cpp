#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef signed char s8;

extern "C" int fn_0211bba0(void*);

extern "C" void fn_0236b44c(void*);

extern "C" void fn_0294f720(void*, int, void*);

namespace {
struct OwnerMemberRecord {
    void* owner;
    char unknown_4[0xB4];
    char member[0x14];
    int value_cc;
    s8 flag_d0;
};
} // namespace

extern "C" void fn_0211bd20(void* object) {
    fn_0236b44c(object);
    static_cast<OwnerMemberRecord*>(object)->flag_d0 = 1;
    static_cast<OwnerMemberRecord*>(object)->value_cc = fn_0211bba0(object);
    fn_0294f720(static_cast<OwnerMemberRecord*>(object)->owner, 0,
                static_cast<OwnerMemberRecord*>(object)->member);
}

extern "C" unsigned fn_0211bfb4(void* p) { return *(unsigned*)((char*)p + 204); }

extern "C" bool fn_0211c374(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0211c380(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0211c38c(void* p) { return false; }

extern "C" bool fn_0211c394(void* p) { return false; }

extern "C" bool fn_0211c39c(void* p) { return true; }

extern "C" bool fn_0211c3a4(void* p) { return false; }

extern "C" bool fn_0211c3ac(void* p) { return false; }

extern "C" bool fn_0211c3b4(void* p) { return true; }

extern "C" void* fn_0211c3c0(void*, void*) { return 0; }

extern "C" int fn_0211c3c8(const void*) { return 0; }

extern "C" bool fn_0211c3d0(void* p) { return true; }

extern "C" void* fn_0211c3d8(const void*) { return 0; }

extern "C" bool fn_0211c3e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0211c3f4(void*) {}

extern "C" void* fn_0211c3f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0211c400(void*, const void*) { return true; }

extern "C" unsigned fn_0211c408(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048710c, data_10487110, data_10026618, Pointer,
                            data_10487104, data_10487108, data_100265e0, Pointer, data_10485ed4,
                            data_10486d3c, data_100265c0, Pointer, data_10485ed0, data_10486d38,
                            data_100265b0);

extern "C" bool fn_0211c414(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
