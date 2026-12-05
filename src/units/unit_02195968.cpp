#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0242a57c(void*, const void*);

extern "C" unsigned char data_1003b640[];

extern "C" const float data_1003b608;

extern "C" void* fn_02195564(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    fn_0242a57c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003b640;
    *(unsigned*)((char*)storage + 52) = 0;
    *(unsigned*)((char*)storage + 56) = 0;
    *(float*)((char*)storage + 60) = data_1003b608;
    *(unsigned char*)((char*)storage + 64) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021955e4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int fn_0242a610();

extern "C" int fn_02195640() { return fn_0242a610(); }

extern "C" unsigned char data_1003b61c[];

extern "C" unsigned char data_1003b628[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0242a698(void* arg0);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_021958e4(void* self) {
    SafeString key;
    if (true) {
        fn_0242a698(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1003b61c;
        fn_030e9b44(self, (char*)self + 52, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1003b628;
    }
    fn_030e9b44(self, (char*)self + 56, &key);
}

extern "C" bool fn_021959bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021959c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021959d4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021959e0(void* p) { return false; }

extern "C" bool fn_021959e8(void* p) { return true; }

extern "C" bool fn_021959f0(void* p) { return false; }

extern "C" bool fn_021959f8(void* p) { return false; }

extern "C" bool fn_02195a00(void* p) { return true; }

extern "C" void* fn_02195a08(void*, void*) { return 0; }

extern "C" int fn_02195a10(const void*) { return 0; }

extern "C" bool fn_02195a18(void* p) { return true; }

extern "C" void* fn_02195a20(const void*) { return 0; }

extern "C" bool fn_02195a28(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02195a3c(void*) {}

extern "C" void* fn_02195a40(const void*, unsigned int) { return 0; }

extern "C" bool fn_02195a48(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(EquipHornUseBaseRuntimeType, Token, data_10488284, data_10488288,
                            data_1003b5f8, Token, data_10487af8, data_10487afc, data_1003b5e8,
                            Pointer, data_104876f0, data_104876f4, data_1003b5d8, Token,
                            data_10487388, data_10487384, data_1003b5c8, Token, data_10487130,
                            data_10487158, data_1003b5b8, Pointer, data_10485ed4, data_10486d3c,
                            data_1003b5a8, Token, data_10485ed0, data_10486d38, data_1003b598);

extern "C" bool fn_02195a50(const void*, const RuntimeTag* other) {
    return EquipHornUseBaseRuntimeType::isDerivedFrom(other);
}
