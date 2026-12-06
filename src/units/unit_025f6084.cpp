#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_0252e858(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100f2a2c;

namespace {
struct SubobjectOwner {
    char unknown_0[0x60];
    char member;
};
} // namespace

extern "C" void fn_025f5b7c(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_0252e858(object);
    registration.second = &data_10263910;
    registration.first = &data_100f2a2c;
    fn_030e9b44(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_025f6408(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025f6414(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025f6420(void* p) { return false; }

extern "C" bool fn_025f6428(void* p) { return false; }

extern "C" bool fn_025f6430(void* p) { return true; }

extern "C" bool fn_025f6438(void* p) { return false; }

extern "C" bool fn_025f6440(void* p) { return false; }

extern "C" bool fn_025f6448(void* p) { return true; }

extern "C" int fn_025f6460(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025f6468(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025f6488(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025f6490(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_025f649c(void* p) { return (char*)p + 68; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048be5c, data_1048be60, data_100f29cc, Pointer,
                            data_1048b6fc, data_1048b700, data_100f29bc, Pointer, data_10485ed8,
                            data_10486e88, data_100f29ac, Pointer, data_10485ed0, data_10486d38,
                            data_100f299c);

extern "C" bool fn_025f64a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
