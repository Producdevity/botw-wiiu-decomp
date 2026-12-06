#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02cef590(const unsigned char*) { return false; }

extern "C" bool fn_02cef598(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02cef5a0(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" void* fn_0312534c(void*);

extern "C" unsigned char data_101dc220[];

extern "C" void* fn_02cef5e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(132);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101dc220;
    fn_0312534c((char*)storage + 20);
    return storage;
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cef64c(void* object, unsigned flags) {
    unsigned char* bytes = static_cast<unsigned char*>(object);
    if (object) {
        void* handle = bytes + 20;
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 48), 2);
        fn_0378da14(handle);
        fn_030eb73c(bytes + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

typedef void (*Method)(void*);

extern "C" void fn_02d6b514(void* owner);

extern "C" int fn_02a155e0(void* manager);

extern "C" void fn_030ea2cc(void* object);

extern "C" void* data_10463708;

namespace {
struct Table {
    unsigned char unknown_0[0xB54];
    Method method_b54;
};

struct Owner {
    unsigned char unknown_0[0xE8];
    Table* table;
};
} // namespace

extern "C" void fn_02cef700(void** object) {
    fn_02d6b514(*object);
    if (data_10463708 != 0 && fn_02a155e0(data_10463708) != 0) {
        Owner* owner = (Owner*)*object;
        owner->table->method_b54(owner);
        fn_030ea2cc(object);
    }
}

extern "C" bool fn_02cef990(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cef99c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cef9a8(void* p) { return false; }

extern "C" bool fn_02cef9b0(void* p) { return false; }

extern "C" bool fn_02cef9b8(void* p) { return true; }

extern "C" bool fn_02cef9c4(void* p) { return false; }

extern "C" bool fn_02cef9cc(void* p) { return false; }

extern "C" bool fn_02cef9d4(void* p) { return true; }

extern "C" void* fn_02cef9e0(void*, void*) { return 0; }

extern "C" int fn_02cef9e8(const void*) { return 0; }

extern "C" bool fn_02cef9f0(void* p) { return true; }

extern "C" void* fn_02cef9f8(const void*) { return 0; }

extern "C" bool fn_02cefa00(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cefa14(void*) {}

extern "C" void* fn_02cefa18(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cefa20(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900a0, data_10491144, data_101dc1fc, Pointer,
                            data_1048999c, data_104899a0, data_101dc1ec, Pointer, data_10487130,
                            data_10487158, data_101dc1dc, Token, data_10485ed4, data_10486d3c,
                            data_101dc1cc, Token, data_10485ed0, data_10486d38, data_101dc1bc);

extern "C" bool fn_02cefa28(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
