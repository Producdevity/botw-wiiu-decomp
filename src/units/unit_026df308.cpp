#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025642f0(void*, const void*);

extern "C" unsigned char data_10115f30[];

extern "C" void* fn_026defa4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_025642f0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10115f30;
    return storage;
}

extern "C" void fn_02564354(void* object, unsigned flags);

extern "C" void fn_026df008(void* object, unsigned flags) {
    teardown::destroy<fn_02564354, 0, 0>(object, flags);
}

extern "C" bool fn_026df35c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026df368(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026df374(void*) { return false; }

extern "C" bool fn_026df37c(void*) { return false; }

extern "C" bool fn_026df384(void* p) { return true; }

extern "C" bool fn_026df38c(void* p) { return false; }

extern "C" bool fn_026df394(void* p) { return false; }

extern "C" bool fn_026df39c(void*) { return true; }

extern "C" void fn_026df3a4(void*) {}

extern "C" int fn_026df3b4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026df3bc(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026df3dc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026df3e4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026df3f0(const unsigned char*) { return false; }
