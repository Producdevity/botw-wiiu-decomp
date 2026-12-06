#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025c19fc(void*, const void*);

extern "C" unsigned char data_1011190c[];

extern "C" void* fn_026c592c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(680);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025c19fc(storage, a);
    *(const void**)((char*)storage + 12) = data_1011190c;
    *(unsigned*)((char*)storage + 676) = 0;
    return storage;
}

extern "C" void fn_025c21d0(void* object, unsigned flags);

extern "C" void fn_026c5998(void* object, unsigned flags) {
    teardown::destroy<fn_025c21d0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_025c6c6c(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101118ec;

namespace {
struct SubobjectOwner {
    char unknown_0[0x2A4];
    char member;
};
} // namespace

extern "C" void fn_026c5bd0(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_025c6c6c(object);
    registration.second = &data_10263910;
    registration.first = &data_101118ec;
    fn_030e9be0(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_026c5e70(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026c5ed8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026c5ee4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026c5ef0(void*) { return false; }

extern "C" bool fn_026c5ef8(void*) { return false; }

extern "C" bool fn_026c5f00(void* p) { return true; }

extern "C" bool fn_026c5f08(void* p) { return false; }

extern "C" bool fn_026c5f10(void*) { return true; }

extern "C" void fn_026c5f18(void*) {}

extern "C" int fn_026c6074(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026c607c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026c609c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026c60a4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026c60b0(void* p) { return true; }

extern "C" int fn_026c60b8(void* p) { return 9; }

extern "C" bool fn_026c60c0(void* p) { return false; }

extern "C" bool fn_026c60cc(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c62c, data_1048c630, data_101118b8, Pointer,
                            data_1048b490, data_1048b494, data_101118a8, Pointer, data_10485ed8,
                            data_10486e88, data_10111898, Pointer, data_10485ed0, data_10486d38,
                            data_10111888);

extern "C" bool fn_026c60d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
