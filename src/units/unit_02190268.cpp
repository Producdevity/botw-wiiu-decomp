#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_032676b0(void*, const void*);

extern "C" unsigned char data_1003ad1c[];

extern "C" void* fn_0218efc0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(100);
        if (!storage)
            return storage;
    }
    fn_032676b0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003ad1c;
    *(unsigned*)((char*)storage + 32) = 0;
    {
        char* m1 = (char*)storage + 36;
        if (!m1)
            m1 = (char*)fn_0308e578(64);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
            *(unsigned*)(m1 + 16) = 0;
            *(unsigned*)(m1 + 20) = 0;
            *(unsigned*)(m1 + 24) = 0;
            *(unsigned*)(m1 + 28) = 0;
            *(unsigned*)(m1 + 32) = 0;
            *(unsigned*)(m1 + 36) = 0;
            *(unsigned*)(m1 + 40) = 0;
            *(unsigned*)(m1 + 44) = 0;
            *(unsigned*)(m1 + 48) = 0;
            *(unsigned*)(m1 + 52) = 0;
            *(unsigned*)(m1 + 56) = 0;
            *(unsigned*)(m1 + 60) = 0;
        }
    }
    return storage;
}

extern "C" int fn_0218f084(void* object, int value) {
    *(int*)((char*)object + 32) = value;
    return 1;
}

namespace {
struct InferredInner {
    float value;
};

struct InferredObject {
    unsigned char padding_0[64];
    InferredInner* inner;
};
} // namespace

extern "C" float fn_0218f7fc(const InferredObject* object) { return object->inner->value; }

extern "C" const float data_1003acf8;

extern "C" float fn_0218f808(char* self) { return **(float**)(self + 68) * data_1003acf8; }

extern "C" bool fn_02190490(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0219049c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021904a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021904b4(void* p) { return false; }

extern "C" bool fn_021904bc(void* p) { return false; }

extern "C" bool fn_021904c4(void* p) { return true; }

extern "C" bool fn_021904cc(void* p) { return false; }

extern "C" bool fn_021904d4(void* p) { return false; }

extern "C" bool fn_021904dc(void* p) { return true; }

extern "C" void* fn_021904e8(void*, void*) { return 0; }

extern "C" int fn_021904f0(const void*) { return 0; }

extern "C" bool fn_021904f8(void* p) { return true; }

extern "C" void* fn_02190500(const void*) { return 0; }

extern "C" bool fn_02190508(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0219051c(void*) {}

extern "C" void* fn_02190520(const void*, unsigned int) { return 0; }

extern "C" bool fn_02190528(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488230, data_1048822c, data_1003ab9c, Pointer,
                            data_10486efc, data_10486f00, data_1003ab8c, Pointer, data_10485ed4,
                            data_10486d3c, data_1003ab6c, Pointer, data_10485ed0, data_10486d38,
                            data_1003ab5c);

extern "C" bool fn_02190530(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
