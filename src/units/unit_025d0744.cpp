#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"

extern "C" void fn_025cffdc(void* object, unsigned flags);

extern "C" void fn_025d05d0(void* object, unsigned flags) {
    teardown::destroy<fn_025cffdc, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_025d02a0(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100eec54;

namespace {
struct SubobjectOwner {
    char unknown_0[0x44];
    char member;
};
} // namespace

extern "C" void fn_025d06f0(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_025d02a0(object);
    registration.second = &data_10263910;
    registration.first = &data_100eec54;
    fn_030e9b44(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" unsigned data_104d46e4;

extern "C" float data_104d46e8;

extern "C" float data_104d46ec;

extern "C" unsigned data_104d46f0;

extern "C" const float data_100eec5c;

extern "C" const float data_100eec60;

extern "C" void fn_025d0744() {
    data_104d46e4 = 0;
    data_104d46e8 = data_100eec5c;
    data_104d46ec = data_100eec60;
    data_104d46f0 = 0x8004efu;
}

extern "C" bool fn_025d0784(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_025d0790(void*) { return false; }

extern "C" bool fn_025d0798(void*) { return false; }

extern "C" bool fn_025d07a0(void* p) { return true; }

extern "C" bool fn_025d07a8(void* p) { return false; }

extern "C" bool fn_025d07b0(void* p) { return false; }

extern "C" bool fn_025d07b8(void*) { return true; }

extern "C" void fn_025d07c0(void*) {}

extern "C" int fn_025d07d0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025d07d8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025d07f8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025d0800(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
