#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023066e4(void*, const void*);

extern "C" unsigned char data_10064af8[];

extern "C" void* fn_0225e140(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023066e4(storage, a);
    *(const void**)((char*)storage + 12) = data_10064af8;
    *(unsigned*)((char*)storage + 116) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0225e1ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0225e208(void* p) { return true; }

typedef int s32;

extern "C" void fn_02306df8(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10064ae8;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x74];
    unsigned char member_74[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0225e21c(void* object) {
    TypeRecord record;

    fn_02306df8(object);
    record.base = &data_10263910;
    record.type = &data_10064ae8;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_74, &record.type);
}

extern "C" bool fn_0225e270(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0225e27c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0225e288(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0225e294(void* p) { return false; }

extern "C" bool fn_0225e29c(void* p) { return false; }

extern "C" bool fn_0225e2a4(void* p) { return true; }

extern "C" bool fn_0225e2ac(void* p) { return false; }

extern "C" bool fn_0225e2b4(void* p) { return false; }

extern "C" bool fn_0225e2bc(void* p) { return true; }

extern "C" void* fn_0225e2c8(void*, void*) { return 0; }

extern "C" int fn_0225e2d0(const void*) { return 0; }

extern "C" bool fn_0225e2d8(void* p) { return true; }

extern "C" void* fn_0225e2e0(const void*) { return 0; }

extern "C" bool fn_0225e2e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225e2fc(void*) {}

extern "C" void* fn_0225e300(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225e308(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489130, data_10489134, data_10064ad8, Pointer,
                            data_10489128, data_1048912c, data_10064ac8, Pointer, data_10487130,
                            data_10487158, data_10064ab8, Token, data_10485ed4, data_10486d3c,
                            data_10064aa8, Token, data_10485ed0, data_10486d38, data_10064a98);

extern "C" bool fn_0225e310(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void* fn_0225e140(void*, const void*);

extern "C" unsigned char data_10064c94[];

extern "C" void* fn_0225e450(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_0225e140(storage, arg);
    *(const void**)((char*)storage + 12) = data_10064c94;
    return storage;
}

extern "C" void fn_0225e1ac(void* object, unsigned flags);

extern "C" void fn_0225e4b4(void* object, unsigned flags) {
    teardown::destroy<fn_0225e1ac, 0, 0>(object, flags);
}

extern "C" bool fn_0225e53c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0225e548(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0225e554(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0225e560(void*) { return false; }

extern "C" bool fn_0225e568(void*) { return false; }

extern "C" bool fn_0225e570(void* p) { return true; }

extern "C" bool fn_0225e578(void* p) { return false; }

extern "C" bool fn_0225e580(void* p) { return false; }

extern "C" bool fn_0225e588(void*) { return true; }

extern "C" void fn_0225e590(void*) {}

extern "C" void* fn_0225e594(void*, void*) { return 0; }

extern "C" int fn_0225e59c(const void*) { return 0; }

extern "C" bool fn_0225e5a4(void*, void*, void*) { return true; }

extern "C" void* fn_0225e5ac(const void*) { return 0; }

extern "C" bool fn_0225e5b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225e5c8(void*) {}

extern "C" void* fn_0225e5cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225e5d4(void*, const void*) { return true; }

extern "C" void fn_02b2d1bc(void* object, unsigned flags);

extern "C" void fn_02341de0(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0225e7cc(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_02b2d1bc(static_cast<unsigned char*>(object) + 432, 2);
        fn_02341de0(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_104b0ad0;

extern "C" float data_104b0ad4;

extern "C" float data_104b0ad8;

extern "C" unsigned data_104b0adc;

extern "C" const float data_10064e24;

extern "C" const float data_10064e28;

extern "C" void fn_0225e874() {
    data_104b0ad0 = 0;
    data_104b0ad4 = data_10064e24;
    data_104b0ad8 = data_10064e28;
    data_104b0adc = 0x8004efu;
}

extern "C" bool fn_0225e8b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0225e8c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0225e8cc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0225e8d8(void* p) { return false; }

extern "C" bool fn_0225e8e0(void* p) { return false; }

extern "C" bool fn_0225e8e8(void* p) { return true; }

extern "C" bool fn_0225e8f0(void* p) { return false; }

extern "C" bool fn_0225e8f8(void* p) { return false; }

extern "C" bool fn_0225e900(void* p) { return true; }

extern "C" void* fn_0225e90c(void*, void*) { return 0; }

extern "C" int fn_0225e914(const void*) { return 0; }

extern "C" bool fn_0225e91c(void* p) { return true; }

extern "C" void* fn_0225e924(const void*) { return 0; }

extern "C" bool fn_0225e92c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225e940(void*) {}

extern "C" void* fn_0225e944(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225e94c(void*, const void*) { return true; }
