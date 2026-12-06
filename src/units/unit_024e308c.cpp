#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_024df708(void*, const void*);

extern "C" unsigned char data_100cbf08[];

extern "C" void* fn_024e2a90(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    fn_024df708(storage, arg);
    *(const void**)((char*)storage + 12) = data_100cbf08;
    return storage;
}

extern "C" void fn_024df7dc(void* object, unsigned flags);

extern "C" void fn_024e2af4(void* object, unsigned flags) {
    teardown::destroy<fn_024df7dc, 0, 0>(object, flags);
}

extern "C" bool fn_024e2b5c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_024e2b68(void*) { return false; }

extern "C" bool fn_024e2b70(void*) { return false; }

extern "C" bool fn_024e2b78(void* p) { return true; }

extern "C" bool fn_024e2b80(void* p) { return false; }

extern "C" bool fn_024e2b88(void* p) { return false; }

extern "C" bool fn_024e2b90(void*) { return true; }

extern "C" void fn_024e2b98(void*) {}

extern "C" int fn_024e2ba8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024e2bb0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024e2bd0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024e2bd8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024e2be4(void* p) { return true; }

extern "C" bool fn_024e2bec(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b380, data_1048b384, data_100cbef8, Pointer,
                            data_1048b36c, data_1048b368, data_100cbee8, Pointer, data_10485ed8,
                            data_10486e88, data_100cbed8, Pointer, data_10485ed0, data_10486d38,
                            data_100cbec8);

extern "C" bool fn_024e2bf4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned char data_100cc098[];

extern "C" void* fn_024e2cf0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    fn_024df708(storage, arg);
    *(const void**)((char*)storage + 12) = data_100cc098;
    return storage;
}

extern "C" void fn_024e2d54(void* object, unsigned flags) {
    teardown::destroy<fn_024df7dc, 0, 0>(object, flags);
}

extern "C" bool fn_024e2f00(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_024e2f0c(void*) { return false; }

extern "C" bool fn_024e2f14(void*) { return false; }

extern "C" bool fn_024e2f1c(void* p) { return true; }

extern "C" bool fn_024e2f24(void* p) { return false; }

extern "C" bool fn_024e2f2c(void* p) { return false; }

extern "C" bool fn_024e2f34(void*) { return true; }

extern "C" void fn_024e2f3c(void*) {}

extern "C" int fn_024e2f4c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024e2f54(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024e2f74(void*, const void*) { return false; }

extern "C" void fn_024e2f7c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024e2f88(void* p) { return false; }
