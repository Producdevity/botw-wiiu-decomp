#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02975574(void*, const void*);

extern "C" unsigned char data_10172668[];

extern "C" void* fn_02976924(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(88);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02975574(storage, a);
    *(const void**)((char*)storage + 12) = data_10172668;
    *(unsigned*)((char*)storage + 84) = 0;
    return storage;
}

extern "C" void fn_02975660(void* object, unsigned flags);

extern "C" void fn_02976990(void* object, unsigned flags) {
    teardown::destroy<fn_02975660, 0, 0>(object, flags);
}

extern "C" unsigned data_104f4298;

extern "C" float data_104f429c;

extern "C" float data_104f42a0;

extern "C" unsigned data_104f42a4;

extern "C" const float data_10172660;

extern "C" const float data_10172664;

extern "C" void fn_02976bac() {
    data_104f4298 = 0;
    data_104f429c = data_10172660;
    data_104f42a0 = data_10172664;
    data_104f42a4 = 0x8004efu;
}

extern "C" bool fn_02976bec(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02976c30(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02976c3c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02976c48(void*) { return false; }

extern "C" bool fn_02976c50(void*) { return false; }

extern "C" bool fn_02976c58(void* p) { return true; }

extern "C" bool fn_02976c60(void* p) { return false; }

extern "C" bool fn_02976c68(void* p) { return false; }

extern "C" bool fn_02976c70(void*) { return true; }

extern "C" void fn_02976c78(void*) {}

extern "C" int fn_02976e18(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02976e20(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02976e40(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02976e48(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e2ac, data_1048e2b0, data_10172640, Pointer,
                            data_1048e2a8, data_1048e2a4, data_10172630, Pointer, data_10485ed8,
                            data_10486e88, data_10172620, Pointer, data_10485ed0, data_10486d38,
                            data_10172610);

extern "C" bool fn_02976e54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
