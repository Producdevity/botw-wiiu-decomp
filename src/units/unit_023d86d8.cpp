#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_023d80cc(void* p) { return 322; }

extern "C" unsigned fn_023d80d4(void* p) { return *(unsigned*)(*(char**)((char*)p + 16) + 0); }

typedef int s32;

extern "C" void fn_023d6b38(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x90];
    unsigned char member_90[1];
};
} // namespace

extern "C" void fn_023d8154(void* object, s32 flags) {
    if (object != 0) {
        fn_0378c734(reinterpret_cast<ProcLink*>(static_cast<SubobjectOwner*>(object)->member_90));
        fn_023d6b38(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_023d8900(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023d890c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023d8918(void* p) { return false; }

extern "C" bool fn_023d8920(void* p) { return false; }

extern "C" bool fn_023d8928(void* p) { return true; }

extern "C" bool fn_023d8930(void* p) { return false; }

extern "C" bool fn_023d8938(void* p) { return false; }

extern "C" bool fn_023d8940(void* p) { return true; }

extern "C" void* fn_023d894c(void*, void*) { return 0; }

extern "C" int fn_023d8954(const void*) { return 0; }

extern "C" bool fn_023d895c(void* p) { return true; }

extern "C" void* fn_023d8964(const void*) { return 0; }

extern "C" bool fn_023d896c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023d8980(void*) {}

extern "C" void* fn_023d8984(const void*, unsigned int) { return 0; }

extern "C" bool fn_023d898c(void*, const void*) { return true; }

extern "C" unsigned fn_023d89a0(void* p) { return *(unsigned*)(*(char**)((char*)p + 16) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a798, data_1048a79c, data_100a3e5c, Pointer,
                            data_1048a794, data_1048a790, data_100a3e4c, Pointer, data_10485ed4,
                            data_10486d3c, data_100a3e3c, Pointer, data_10485ed0, data_10486d38,
                            data_100a3e2c);

extern "C" bool fn_023d89ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
