#include "botw/ghs_intrinsics.h"
#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10162170;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0290ba30(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0378c550(void*);

extern "C" void* fn_0290e898(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(88);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0290ba30(storage, a);
    *(const void**)((char*)storage + 12) = &data_10162170;
    void* member = (char*)storage + 72;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    fn_0378c550((char*)storage + 80);
    return storage;
}

extern "C" void fn_0290bafc(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378c734((ProcLink*)((char*)object + 0x50));
        fn_0290bafc(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0290e934(void* object, unsigned flags) { destroy(object, flags); }

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_0290c184(void*);

extern "C" void fn_0290e9d0(void*);

struct StateRecordRef;

extern "C" bool fn_0378c788(const StateRecordRef*);

extern "C" int fn_0378c7b0(void*);

extern "C" void fn_0378c840(void*);

namespace {
struct RecordValidOwner {
    char unknown_0[0x50];
    s32 record;
    u8 valid;
};
} // namespace

extern "C" void fn_0290ed40(void* object) {
    fn_0290c184(object);
    if (static_cast<RecordValidOwner*>(object)->record != 0 ||
        static_cast<RecordValidOwner*>(object)->valid != 0) {
        if (fn_0378c788(reinterpret_cast<const StateRecordRef*>(
                &static_cast<RecordValidOwner*>(object)->record)) != 0) {
            fn_0290e9d0(object);
            return;
        }
        if (fn_0378c7b0(&static_cast<RecordValidOwner*>(object)->record) != 0) {
            fn_0378c840(&static_cast<RecordValidOwner*>(object)->record);
        }
    }
}

struct SwarmEscapeDie;

extern "C" void fn_0290c344(SwarmEscapeDie*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10162150;

extern "C" void fn_0290ee18(void* object) {
    struct {
        const void* string;
        const void* vtable;
    } name;

    fn_0290c344((SwarmEscapeDie*)object);
    name.vtable = &data_10263910;
    name.string = &data_10162150;
    fn_030e9aa8(object, (char*)object + 0x48, &name.string);
}

extern "C" bool fn_0290f094(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0290f0a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0290f0ac(void* p) { return false; }

extern "C" bool fn_0290f0b4(void* p) { return false; }

extern "C" bool fn_0290f0bc(void* p) { return true; }

extern "C" bool fn_0290f0c4(void* p) { return false; }

extern "C" bool fn_0290f0cc(void* p) { return false; }

extern "C" bool fn_0290f0d4(void* p) { return true; }

extern "C" int fn_0290f0ec(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0290f0f4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0290f114(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0290f11c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dd54, data_1048dd58, data_101620c8, Pointer,
                            data_1048dd40, data_1048dd3c, data_101620b8, Pointer, data_10485ed8,
                            data_10486e88, data_101620a8, Pointer, data_10485ed0, data_10486d38,
                            data_10162098);

extern "C" bool fn_0290f128(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
