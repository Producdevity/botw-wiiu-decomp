#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022f88cc(void*, const void*);

extern "C" unsigned char data_1006464c[];

extern "C" void* fn_0225d1ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(148);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022f88cc(storage, a);
    *(const void**)((char*)storage + 12) = data_1006464c;
    *(unsigned*)((char*)storage + 144) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0225d218(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0225d274(void* p) { return true; }

typedef int s32;

extern "C" void fn_022f9758(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10064630;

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

extern "C" void fn_0225d288(void* object) {
    TypeRecord record;

    fn_022f9758(object);
    record.base = &data_10263910;
    record.type = &data_10064630;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_90, &record.type);
}

extern "C" unsigned data_104b0aac;

extern "C" float data_104b0ab0;

extern "C" float data_104b0ab4;

extern "C" unsigned data_104b0ab8;

extern "C" const float data_10064640;

extern "C" const float data_10064644;

extern "C" void fn_0225d2dc() {
    data_104b0aac = 0;
    data_104b0ab0 = data_10064640;
    data_104b0ab4 = data_10064644;
    data_104b0ab8 = 0x8004efu;
}

extern "C" bool fn_0225d31c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0225d328(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0225d334(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0225d340(void* p) { return false; }

extern "C" bool fn_0225d348(void* p) { return false; }

extern "C" bool fn_0225d350(void* p) { return true; }

extern "C" bool fn_0225d358(void* p) { return false; }

extern "C" bool fn_0225d360(void* p) { return false; }

extern "C" bool fn_0225d368(void* p) { return true; }

extern "C" void* fn_0225d374(void*, void*) { return 0; }

extern "C" int fn_0225d37c(const void*) { return 0; }

extern "C" bool fn_0225d384(void* p) { return true; }

extern "C" void* fn_0225d38c(const void*) { return 0; }

extern "C" bool fn_0225d394(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225d3a8(void*) {}

extern "C" void* fn_0225d3ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225d3b4(void*, const void*) { return true; }

extern "C" const float data_10064648;

extern "C" float fn_0225d3bc(void* p) { return data_10064648; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489108, data_1048910c, data_10064620, Pointer,
                            data_10487160, data_1048715c, data_10064610, Pointer, data_10487130,
                            data_10487158, data_10064600, Token, data_10485ed4, data_10486d3c,
                            data_100645f0, Token, data_10485ed0, data_10486d38, data_100645e0);

extern "C" bool fn_0225d3c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
