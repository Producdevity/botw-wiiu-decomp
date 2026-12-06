#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0227cd90(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022f88cc(void*, const void*);

extern "C" unsigned char data_1006b554[];

extern "C" void* fn_0227cdec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(148);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022f88cc(storage, a);
    *(const void**)((char*)storage + 12) = data_1006b554;
    *(unsigned*)((char*)storage + 144) = 0;
    return storage;
}

extern "C" void fn_0227ce58(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

typedef int s32;

extern "C" void fn_022f9758(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1006b538;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x90];
    unsigned char member_90[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0227d124(void* object) {
    TypeRecord record;

    fn_022f9758(object);
    record.base = &data_10263910;
    record.type = &data_1006b538;
    fn_030e9b44(object, static_cast<MemberPairBinder*>(object)->member_90, &record.type);
}

extern "C" bool fn_0227d1cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0227d1d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0227d1e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0227d1f0(void*) { return false; }

extern "C" bool fn_0227d1f8(void*) { return false; }

extern "C" bool fn_0227d200(void* p) { return true; }

extern "C" bool fn_0227d208(void*, void*) { return true; }

extern "C" bool fn_0227d210(void* p) { return false; }

extern "C" bool fn_0227d218(void* p) { return false; }

extern "C" bool fn_0227d220(void*) { return true; }

extern "C" void fn_0227d228(void*) {}

extern "C" void* fn_0227d22c(void*, void*) { return 0; }

extern "C" int fn_0227d234(const void*) { return 0; }

extern "C" bool fn_0227d23c(void*, void*, void*) { return true; }

extern "C" void* fn_0227d244(const void*) { return 0; }

extern "C" bool fn_0227d24c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0227d260(void*) {}

extern "C" void* fn_0227d264(const void*, unsigned int) { return 0; }

extern "C" bool fn_0227d26c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489400, data_10489404, data_1006b50c, Pointer,
                            data_10487160, data_1048715c, data_1006b4fc, Pointer, data_10487130,
                            data_10487158, data_1006b4ec, Token, data_10485ed4, data_10486d3c,
                            data_1006b4dc, Token, data_10485ed0, data_10486d38, data_1006b4cc);

extern "C" bool fn_0227d274(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
