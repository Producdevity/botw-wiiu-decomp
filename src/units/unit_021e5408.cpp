#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021e6fd0(void* storage, const void* arg);

extern "C" void fn_02b614e0(void*);

extern "C" unsigned char data_1004b770[];

extern "C" void* fn_021e527c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(136);
        if (!storage)
            return storage;
    }
    fn_021e6fd0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1004b770;
    fn_02b614e0((char*)storage + 128);
    return storage;
}

extern "C" void fn_02b61568(void* object, unsigned flags);

extern "C" void fn_021e703c(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_021e52e8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_02b61568(static_cast<unsigned char*>(object) + 128, 2);
        fn_021e703c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_021e709c(void*);

extern "C" void fn_02b616bc(void*, void*);

extern "C" void fn_02b616f0(void*, void*);

extern "C" int fn_02b61950(void*, void*);

namespace {
struct Holder {
    void* target;
    unsigned char padding_4[0x7C];
    unsigned char member[1];
};
} // namespace

extern "C" void fn_021e53a0(void** handle) {
    Holder* self = (Holder*)handle;
    void* target;

    fn_021e709c(handle);
    target = self->target;
    fn_02b616f0(self->member, target);
    fn_02b616bc(self->member, (void*)(fn_02b61950(self->member, target)));
}

extern "C" bool fn_021e545c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e5468(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e5474(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e5480(void* p) { return false; }

extern "C" bool fn_021e5488(void* p) { return false; }

extern "C" bool fn_021e5490(void* p) { return true; }

extern "C" bool fn_021e5498(void* p) { return false; }

extern "C" bool fn_021e54a0(void* p) { return false; }

extern "C" bool fn_021e54a8(void* p) { return true; }

extern "C" void* fn_021e54b4(void*, void*) { return 0; }

extern "C" int fn_021e54bc(const void*) { return 0; }

extern "C" bool fn_021e54c4(void* p) { return true; }

extern "C" void* fn_021e54cc(const void*) { return 0; }

extern "C" bool fn_021e54d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e54e8(void*) {}

extern "C" void* fn_021e54ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e54f4(void*, const void*) { return true; }

extern "C" bool fn_021e54fc(void* p) { return true; }

extern "C" void fn_021e5508(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 124);
    out[0] = *(const float*)(q + 0);
    out[1] = *(const float*)(q + 4);
    out[2] = *(const float*)(q + 8);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048880c, data_10488810, data_1004b758, Pointer,
                            data_10488804, data_10488808, data_1004b748, Pointer, data_10487e58,
                            data_10487e5c, data_1004b738, Token, data_10485ed4, data_10486d3c,
                            data_1004b728, Token, data_10485ed0, data_10486d38, data_1004b718);

extern "C" bool fn_021e5528(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
