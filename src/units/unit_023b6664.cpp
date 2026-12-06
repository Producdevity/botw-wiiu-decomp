#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022f88cc(void*, const void*);

extern "C" unsigned char data_1009eb94[];

extern "C" void* fn_023b6480(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(148);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022f88cc(storage, a);
    *(const void**)((char*)storage + 12) = data_1009eb94;
    *(unsigned*)((char*)storage + 144) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023b64ec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_023b6548(void* p) { return true; }

extern "C" void fn_022f89fc(void*, void*);

extern "C" void fn_023b6550(void* self, void* params) { fn_022f89fc(self, params); }

typedef int s32;

extern "C" void fn_022f9758(void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1009eb70;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x90];
    unsigned char member_90[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_023b655c(void* object) {
    TypeRecord record;

    fn_022f9758(object);
    record.base = &data_10263910;
    record.type = &data_1009eb70;
    fn_030e9d18(object, static_cast<SubobjectOwner*>(object)->member_90, &record.type);
}

extern "C" bool fn_023b66b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b66c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b66d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023b66dc(void* p) { return false; }

extern "C" bool fn_023b66e4(void* p) { return false; }

extern "C" bool fn_023b66ec(void* p) { return true; }

extern "C" bool fn_023b66f4(void* p) { return false; }

extern "C" bool fn_023b66fc(void* p) { return false; }

extern "C" bool fn_023b6704(void* p) { return true; }

extern "C" void* fn_023b6710(void*, void*) { return 0; }

extern "C" int fn_023b6718(const void*) { return 0; }

extern "C" bool fn_023b6720(void* p) { return true; }

extern "C" void* fn_023b6728(const void*) { return 0; }

extern "C" bool fn_023b6730(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b6744(void*) {}

extern "C" void* fn_023b6748(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b6750(void*, const void*) { return true; }

extern "C" const float data_1009eb90;

extern "C" float fn_023b6758(void* p) { return data_1009eb90; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a650, data_1048a64c, data_1009eb60, Pointer,
                            data_10487160, data_1048715c, data_1009eb50, Pointer, data_10487130,
                            data_10487158, data_1009eb40, Token, data_10485ed4, data_10486d3c,
                            data_1009eb30, Token, data_10485ed0, data_10486d38, data_1009eb20);

extern "C" bool fn_023b6764(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
