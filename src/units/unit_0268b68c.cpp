#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0268b510(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026f70fc(void*, const void*);

extern "C" unsigned char data_10109e50[];

extern "C" void* fn_0268b518(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(284);
        if (!storage)
            return storage;
    }
    fn_026f70fc(storage, arg);
    *(const void**)((char*)storage + 12) = data_10109e50;
    return storage;
}

extern "C" void fn_026f7208(void* object, unsigned flags);

extern "C" void fn_0268b57c(void* object, unsigned flags) {
    teardown::destroy<fn_026f7208, 0, 0>(object, flags);
}

extern "C" bool fn_0268b6e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0268b6ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0268b6f8(void*) { return false; }

extern "C" bool fn_0268b700(void*) { return false; }

extern "C" bool fn_0268b708(void* p) { return true; }

extern "C" bool fn_0268b710(void* p) { return false; }

extern "C" bool fn_0268b718(void* p) { return false; }

extern "C" bool fn_0268b720(void*) { return true; }

extern "C" void fn_0268b728(void*) {}

extern "C" int fn_0268b738(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0268b740(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0268b760(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0268b768(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c4ac, data_1048c4b0, data_10109e38, Pointer,
                            data_1048b788, data_1048b78c, data_10109e28, Pointer, data_1048b5e0,
                            data_1048b5e4, data_10109e18, Token, data_10485ed8, data_10486e88,
                            data_10109e08, Token, data_10485ed0, data_10486d38, data_10109df8);

extern "C" bool fn_0268b7c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
