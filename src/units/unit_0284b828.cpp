#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02848830(void*, const void*);

extern "C" unsigned char data_10144e7c[];

extern "C" void* fn_0284b528(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(124);
        if (!storage)
            return storage;
    }
    fn_02848830(storage, arg);
    *(const void**)((char*)storage + 12) = data_10144e7c;
    return storage;
}

extern "C" void fn_0284889c(void* object, unsigned flags);

extern "C" void fn_0284b58c(void* object, unsigned flags) {
    teardown::destroy<fn_0284889c, 0, 0>(object, flags);
}

extern "C" bool fn_0284b974(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0284b980(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0284b98c(void*) { return false; }

extern "C" bool fn_0284b994(void*) { return false; }

extern "C" bool fn_0284b99c(void* p) { return true; }

extern "C" bool fn_0284b9a4(void* p) { return false; }

extern "C" bool fn_0284b9ac(void* p) { return false; }

extern "C" bool fn_0284b9b4(void*) { return true; }

extern "C" void fn_0284b9bc(void*) {}

extern "C" int fn_0284b9cc(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0284b9d4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0284b9f4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0284b9fc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
