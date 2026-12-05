#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02100970(void*, const void*);

extern "C" unsigned char data_10019c6c[];

extern "C" void* fn_020d24a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(152);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02100970(storage, a);
    *(const void**)((char*)storage + 12) = data_10019c6c;
    *(unsigned*)((char*)storage + 144) = 0;
    *(unsigned*)((char*)storage + 148) = 0;
    return storage;
}

extern "C" void fn_02100a04(void* object, unsigned flags);

extern "C" void fn_020d2514(void* object, unsigned flags) {
    teardown::destroy<fn_02100a04, 0, 0>(object, flags);
}

extern "C" unsigned char data_10019c44[];

extern "C" unsigned char data_10019c54[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02100b60(void* arg0);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_020d2678(void* self) {
    SafeString key;
    if (true) {
        fn_02100b60(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10019c44;
        fn_030e9be0(self, (char*)self + 144, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10019c54;
    }
    fn_030e9be0(self, (char*)self + 148, &key);
}

extern "C" bool fn_020d2748(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020d2754(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020d2760(void*) { return false; }

extern "C" bool fn_020d2768(void*) { return false; }

extern "C" bool fn_020d2770(void* p) { return true; }

extern "C" bool fn_020d2778(void* p) { return false; }

extern "C" bool fn_020d2780(void* p) { return false; }

extern "C" bool fn_020d2788(void*) { return true; }

extern "C" void fn_020d2790(void*) {}

extern "C" void* fn_020d2794(void*, void*) { return 0; }

extern "C" int fn_020d279c(const void*) { return 0; }

extern "C" bool fn_020d27a4(void*, void*, void*) { return true; }

extern "C" void* fn_020d27ac(const void*) { return 0; }

extern "C" bool fn_020d27b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020d27c8(void*) {}

extern "C" void* fn_020d27cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_020d27d4(void*, const void*) { return true; }

extern "C" bool fn_020d27dc(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_020d27e4, Token, data_10487590, data_10487594,
                            data_10019c30, Token, data_10487588, data_1048758c, data_10019c20,
                            Pointer, data_10487580, data_10487584, data_10019c10, Token,
                            data_10487578, data_1048757c, data_10019c00, Token, data_10487130,
                            data_10487158, data_10019bf0, Pointer, data_10485ed4, data_10486d3c,
                            data_10019be0, Token, data_10485ed0, data_10486d38, data_10019bd0);

extern "C" bool fn_020d27e4(const void*, const RuntimeTag* other) {
    return RuntimeType_020d27e4::isDerivedFrom(other);
}
