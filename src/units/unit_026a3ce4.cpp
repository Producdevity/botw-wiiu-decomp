#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026a4018(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026a4024(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026a4030(void* p) { return false; }

extern "C" bool fn_026a4038(void* p) { return false; }

extern "C" bool fn_026a4040(void* p) { return true; }

extern "C" bool fn_026a4048(void* p) { return false; }

extern "C" bool fn_026a4050(void* p) { return false; }

extern "C" bool fn_026a4058(void* p) { return true; }

extern "C" int fn_026a4070(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026a4078(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026a4098(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026a40a0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c534, data_1048c538, data_1010cd40, Pointer,
                            data_1048c33c, data_1048c340, data_1010cd30, Pointer, data_10485ed8,
                            data_10486e88, data_1010cd20, Pointer, data_10485ed0, data_10486d38,
                            data_1010cd10);

extern "C" bool fn_026a40ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
