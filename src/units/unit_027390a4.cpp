#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02739274(void*, const void*);

extern "C" unsigned char data_10120b90[];

extern "C" void* fn_02738ec8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_02739274(storage, arg);
    *(const void**)((char*)storage + 12) = data_10120b90;
    return storage;
}

extern "C" void fn_027392e0(void* object, unsigned flags);

extern "C" void fn_02738f2c(void* object, unsigned flags) {
    teardown::destroy<fn_027392e0, 0, 0>(object, flags);
}

extern "C" unsigned data_104e1cc0;

extern "C" float data_104e1cc4;

extern "C" float data_104e1cc8;

extern "C" unsigned data_104e1ccc;

extern "C" const float data_10120b88;

extern "C" const float data_10120b8c;

extern "C" void fn_027390a4() {
    data_104e1cc0 = 0;
    data_104e1cc4 = data_10120b88;
    data_104e1cc8 = data_10120b8c;
    data_104e1ccc = 0x8004efu;
}

extern "C" bool fn_027390e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027390f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027390fc(void*) { return false; }

extern "C" bool fn_02739104(void*) { return false; }

extern "C" bool fn_0273910c(void* p) { return true; }

extern "C" bool fn_02739114(void* p) { return false; }

extern "C" bool fn_0273911c(void* p) { return false; }

extern "C" bool fn_02739124(void*) { return true; }

extern "C" void fn_0273912c(void*) {}

extern "C" int fn_0273913c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02739144(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02739164(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0273916c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ca9c, data_1048caa0, data_10120b68, Pointer,
                            data_1048ca94, data_1048ca98, data_10120b58, Pointer, data_10485ed8,
                            data_10486e88, data_10120b48, Pointer, data_10485ed0, data_10486d38,
                            data_10120b38);

extern "C" bool fn_02739178(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
