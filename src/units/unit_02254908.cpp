#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02253254(void*, const void*);

extern "C" unsigned char data_100628d4[];

extern "C" void* fn_02253f34(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_02253254(storage, arg);
    *(const void**)((char*)storage + 12) = data_100628d4;
    return storage;
}

extern "C" bool fn_02253fb0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02253fbc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02253fc8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02253fd4(void*) { return false; }

extern "C" bool fn_02253fdc(void*) { return false; }

extern "C" bool fn_02253fe4(void* p) { return true; }

extern "C" bool fn_02253fec(void* p) { return false; }

extern "C" bool fn_02253ff4(void* p) { return false; }

extern "C" bool fn_02253ffc(void*) { return true; }

extern "C" void fn_02254004(void*) {}

extern "C" void* fn_02254008(void*, void*) { return 0; }

extern "C" int fn_02254010(const void*) { return 0; }

extern "C" bool fn_02254018(void*, void*, void*) { return true; }

extern "C" void* fn_02254020(const void*) { return 0; }

extern "C" bool fn_02254028(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225403c(void*) {}

extern "C" void* fn_02254040(const void*, unsigned int) { return 0; }

extern "C" bool fn_02254048(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489078, data_1048907c, data_100628c4, Pointer,
                            data_10489048, data_1048904c, data_100628b4, Pointer, data_10485ed4,
                            data_10486d3c, data_100628a4, Pointer, data_10485ed0, data_10486d38,
                            data_10062894);

extern "C" bool fn_02254050(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0225414c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_10062a1c[];

extern "C" void* fn_022541a0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_02253254(storage, arg);
    *(const void**)((char*)storage + 12) = data_10062a1c;
    return storage;
}

extern "C" bool fn_02254214(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02254220(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0225422c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02254238(void*) { return false; }

extern "C" bool fn_02254240(void*) { return false; }

extern "C" bool fn_02254248(void* p) { return true; }

extern "C" bool fn_02254250(void* p) { return false; }

extern "C" bool fn_02254258(void* p) { return false; }

extern "C" bool fn_02254260(void*) { return true; }

extern "C" void fn_02254268(void*) {}

extern "C" void* fn_0225426c(void*, void*) { return 0; }

extern "C" int fn_02254274(const void*) { return 0; }

extern "C" bool fn_0225427c(void*, void*, void*) { return true; }

extern "C" void* fn_02254284(const void*) { return 0; }

extern "C" bool fn_0225428c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022542a0(void*) {}

extern "C" void* fn_022542a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022542ac(void*, const void*) { return true; }

extern "C" void fn_022543b0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_02254c50(void* object, unsigned flags);

extern "C" void fn_02254478(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02254c50, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_02255ebc(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10062b68;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0xF0];
    unsigned char member_f0[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_02254514(void* object) {
    TypeRecord record;

    fn_02255ebc(object);
    record.base = &data_10263910;
    record.type = &data_10062b68;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_f0, &record.type);
}

extern "C" bool fn_0225495c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02254968(void* p) { return false; }

extern "C" bool fn_02254970(void* p) { return false; }

extern "C" bool fn_02254978(void* p) { return true; }

extern "C" bool fn_02254980(void* p) { return false; }

extern "C" bool fn_02254988(void* p) { return false; }

extern "C" bool fn_02254990(void* p) { return true; }

extern "C" void* fn_0225499c(void*, void*) { return 0; }

extern "C" int fn_022549a4(const void*) { return 0; }

extern "C" bool fn_022549ac(void* p) { return true; }

extern "C" void* fn_022549b4(const void*) { return 0; }

extern "C" bool fn_022549bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022549d0(void*) {}

extern "C" void* fn_022549d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022549dc(void*, const void*) { return true; }

extern "C" bool fn_022549e4(void* p) { return false; }
