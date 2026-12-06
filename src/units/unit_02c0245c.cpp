#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_02c021a8(void* object) {
    *(unsigned char*)((char*)object + 11) = (*(unsigned char*)((char*)object + 11)) | 4;
    return 1;
}

extern "C" bool fn_02c02700(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c0270c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c02718(void* p) { return false; }

extern "C" bool fn_02c02720(void* p) { return false; }

extern "C" bool fn_02c02728(void* p) { return true; }

extern "C" bool fn_02c02730(void* p) { return false; }

extern "C" bool fn_02c02738(void* p) { return false; }

extern "C" bool fn_02c02740(void* p) { return true; }

extern "C" int fn_02c02758(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02c02760(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02c02780(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02c02788(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10490190, data_10490b00, data_101bed04, Pointer,
                            data_10490160, data_10490638, data_101becf4, Pointer, data_10485ed8,
                            data_10486e88, data_101bece4, Pointer, data_10485ed0, data_10486d38,
                            data_101becd4);

extern "C" bool fn_02c0279c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
