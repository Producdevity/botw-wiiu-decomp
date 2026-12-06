#include "botw/pointer_array_accessors.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02605b90(void* p) { return true; }

extern "C" void fn_02606248(void* object) { *(int*)(*(char**)((char*)object + 100)) = 0; }

extern "C" unsigned char data_100f5388[];

extern "C" unsigned char data_100f5398[];

extern "C" unsigned char data_100f53bc[];

extern "C" unsigned char data_100f53a8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea284(void*, void*, void*);

struct EquipStand {
    unsigned char base[80];
    SafeString strings[2];
    void* params[2];
};

extern "C" void fn_02606258(EquipStand* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100f5388;
    if (true) {
        fn_030e9aa8(self, &self->strings[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f5398;
    }
    if (true) {
        fn_030e9aa8(self, &self->strings[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f53bc;
    }
    if (true) {
        fn_030e9ff4(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f53a8;
    }
    fn_030ea284(self, &self->params[1], &key);
}

extern "C" bool fn_0260678c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02606798(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026067a4(void* p) { return false; }

extern "C" bool fn_026067ac(void* p) { return false; }

extern "C" bool fn_026067b4(void* p) { return true; }

extern "C" bool fn_026067bc(void* p) { return false; }

extern "C" bool fn_026067c4(void* p) { return true; }

extern "C" int fn_026067dc(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026067e4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02606804(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0260680c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_0260681c(void* object) {
    *((char*)object + 40) = 0;
    char* base = (char*)object;
    char* flag = base + 44;
    *flag = 0;
    *(base + 45) = 0;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bf0c, data_1048bf10, data_100f5278, Token,
                            data_10485ed8, data_10486e88, data_100f5268, Token, data_10485ed0,
                            data_10486d38, data_100f5258);

extern "C" bool fn_02606830(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
