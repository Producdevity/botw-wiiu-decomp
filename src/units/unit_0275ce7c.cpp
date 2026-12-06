#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" void* fn_0312534c(void*);

extern "C" const unsigned char data_1012602c;

namespace {
struct VtableSubobjectOwner {
    char unknown_0[0xC];
    const void* vtable;
    char unknown_10[0x10];
    char member_20[1];
};
} // namespace

extern "C" void* fn_0275c9fc(void* storage, const void* source) {
    if (storage == 0) {
        storage = fn_0308e578(0x90);
        if (storage == 0) {
            return storage;
        }
    }
    fn_037b7cf0(storage, source);
    static_cast<VtableSubobjectOwner*>(storage)->vtable = &data_1012602c;
    fn_0312534c(static_cast<VtableSubobjectOwner*>(storage)->member_20);
    return storage;
}

extern "C" bool fn_0275ca68(void* p) { return true; }

extern "C" bool fn_0275d0a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0275d0b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0275d0bc(void* p) { return false; }

extern "C" bool fn_0275d0c4(void* p) { return false; }

extern "C" bool fn_0275d0cc(void* p) { return true; }

extern "C" bool fn_0275d0d4(void* p) { return false; }

extern "C" bool fn_0275d0dc(void* p) { return false; }

extern "C" bool fn_0275d0e4(void* p) { return true; }

extern "C" int fn_0275d0fc(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0275d104(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0275d124(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0275d12c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cbe8, data_1048cbec, data_10125f6c, Token,
                            data_10485ed8, data_10486e88, data_10125f5c, Token, data_10485ed0,
                            data_10486d38, data_10125f4c);

extern "C" bool fn_0275d138(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
