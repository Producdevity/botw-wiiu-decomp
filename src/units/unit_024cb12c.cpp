#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0255a404(void*, const void*);

extern "C" unsigned char data_100c8c1c[];

extern "C" void* fn_024cb008(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(348);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0255a404(storage, a);
    *(const void**)((char*)storage + 12) = data_100c8c1c;
    *(unsigned*)((char*)storage + 344) = 0;
    return storage;
}

extern "C" void fn_0255a49c(void* object, unsigned flags);

extern "C" void fn_024cb074(void* object, unsigned flags) {
    teardown::destroy<fn_0255a49c, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0255a650(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100c8c00;

namespace {
struct SubobjectOwner {
    char unknown_0[0x158];
    char member;
};
} // namespace

extern "C" void fn_024cb0d8(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_0255a650(object);
    registration.second = &data_10263910;
    registration.first = &data_100c8c00;
    fn_030e9b44(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" unsigned data_104cba34;

extern "C" float data_104cba38;

extern "C" float data_104cba3c;

extern "C" unsigned data_104cba40;

extern "C" const float data_100c8c14;

extern "C" const float data_100c8c18;

extern "C" void fn_024cb12c() {
    data_104cba34 = 0;
    data_104cba38 = data_100c8c14;
    data_104cba3c = data_100c8c18;
    data_104cba40 = 0x8004efu;
}

extern "C" bool fn_024cb16c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024cb178(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024cb184(void*) { return false; }

extern "C" bool fn_024cb18c(void*) { return false; }

extern "C" bool fn_024cb194(void* p) { return true; }

extern "C" bool fn_024cb19c(void* p) { return false; }

extern "C" bool fn_024cb1a4(void*) { return true; }

extern "C" void fn_024cb1ac(void*) {}

extern "C" int fn_024cb1bc(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024cb1c4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024cb1e4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024cb1ec(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
