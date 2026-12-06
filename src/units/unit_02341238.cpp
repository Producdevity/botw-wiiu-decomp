#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_100899ac[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02437f54(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02340f5c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(108);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02437f54(storage, a);
    *(const void**)((char*)storage + 12) = data_100899ac;
    void* member = (char*)storage + 96;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned*)((char*)storage + 104) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02340ff8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02341054(void* p) { return true; }

typedef int s32;

extern "C" void fn_0243800c(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10089990;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x60];
    unsigned char member_60[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_02341154(void* object) {
    TypeRecord record;

    fn_0243800c(object);
    record.base = &data_10263910;
    record.type = &data_10089990;
    fn_030e9aa8(object, static_cast<SubobjectOwner*>(object)->member_60, &record.type);
}

extern "C" void fn_023411a8(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 0);
    out[0] = *(const float*)(q + 508);
    out[1] = *(const float*)(q + 524);
    out[2] = *(const float*)(q + 540);
}

extern "C" void fn_023411c8(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 0);
    out[0] = *(const float*)(q + 512);
    out[1] = *(const float*)(q + 528);
    out[2] = *(const float*)(q + 544);
}

extern "C" bool fn_0234128c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02341298(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023412a4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023412b0(void* p) { return false; }

extern "C" bool fn_023412b8(void* p) { return false; }

extern "C" bool fn_023412c0(void* p) { return true; }

extern "C" bool fn_023412c8(void* p) { return false; }

extern "C" bool fn_023412d0(void* p) { return false; }

extern "C" bool fn_023412d8(void* p) { return true; }

extern "C" void* fn_023412e4(void*, void*) { return 0; }

extern "C" int fn_023412ec(const void*) { return 0; }

extern "C" bool fn_023412f4(void* p) { return true; }

extern "C" void* fn_023412fc(const void*) { return 0; }

extern "C" bool fn_02341304(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02341318(void*) {}

extern "C" void* fn_0234131c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02341324(void*, const void*) { return true; }

extern "C" bool fn_0234132c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489f48, data_10489f44, data_1008997c, Pointer,
                            data_10489210, data_1048920c, data_1008996c, Pointer, data_10487130,
                            data_10487158, data_1008995c, Token, data_10485ed4, data_10486d3c,
                            data_1008994c, Token, data_10485ed0, data_10486d38, data_1008993c);

extern "C" bool fn_02341334(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
