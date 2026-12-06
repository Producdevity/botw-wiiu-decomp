#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0277e850(void* object, unsigned flags);

extern "C" void fn_0294a9b4(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 0x8c;
        fn_0378da14(handle);
        fn_0378da14(bytes + 0x74);
        fn_0277e850(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025e95d4(void*, const void*);

extern "C" unsigned char data_1016ce9c[];

extern "C" void* fn_0294aa18(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(1480);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025e95d4(storage, a);
    *(const void**)((char*)storage + 12) = data_1016ce9c;
    *(unsigned char*)((char*)storage + 1476) = 0;
    return storage;
}

extern "C" void fn_025e9764(void* object, unsigned flags);

extern "C" void fn_0294aa84(void* object, unsigned flags) {
    teardown::destroy<fn_025e9764, 0, 0>(object, flags);
}

extern "C" bool fn_0294addc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0294ade8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0294adf4(void*) { return false; }

extern "C" bool fn_0294adfc(void*) { return false; }

extern "C" bool fn_0294ae04(void* p) { return true; }

extern "C" bool fn_0294ae0c(void* p) { return false; }

extern "C" bool fn_0294ae14(void* p) { return false; }

extern "C" bool fn_0294ae1c(void*) { return true; }

extern "C" void fn_0294ae24(void*) {}

extern "C" int fn_0294ae34(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0294ae3c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0294ae5c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0294ae64(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0294ae74(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048e114, data_1048e110, data_1016ce58, Pointer,
                            data_1048be28, data_1048be24, data_1016ce48, Pointer, data_1048bc40,
                            data_1048bc44, data_1016ce38, Token, data_10485ed8, data_10486e88,
                            data_1016ce28, Token, data_10485ed0, data_10486d38, data_1016ce18);

extern "C" bool fn_0294ae7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
