#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100a7b40[];

extern "C" void* fn_023ed054(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a7b40;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023ed0b8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" char* data_1047c390;

extern "C" void* fn_0355ef40(void* object);

extern "C" void fn_0356fc30(void* object, int flag);

extern "C" void fn_023ed210() {
    void* object = *(void**)(data_1047c390 + 28);
    if (object) {
        void* result = fn_0355ef40(object);
        if (result)
            fn_0356fc30(result, 1);
    }
}

extern "C" void* fn_0355ef40(void*);

extern "C" void fn_0356fc30(void*, int);

namespace {
struct Root {
    unsigned char padding_0[0x1C];
    void* child;
};
} // namespace

extern "C" void fn_023ed42c(void) {
    void* child;
    void* resource;

    child = ((Root*)data_1047c390)->child;
    if (child != 0) {
        resource = fn_0355ef40(child);
        if (resource != 0) {
            fn_0356fc30(resource, 0);
        }
    }
}

extern "C" bool fn_023ed4f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023ed500(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023ed50c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023ed518(void*) { return false; }

extern "C" bool fn_023ed520(void*) { return false; }

extern "C" bool fn_023ed528(void* p) { return true; }

extern "C" bool fn_023ed530(void* p) { return false; }

extern "C" bool fn_023ed538(void* p) { return false; }

extern "C" bool fn_023ed540(void*) { return true; }

extern "C" void fn_023ed548(void*) {}

extern "C" void* fn_023ed54c(void*, void*) { return 0; }

extern "C" int fn_023ed554(const void*) { return 0; }

extern "C" bool fn_023ed55c(void*, void*, void*) { return true; }

extern "C" void* fn_023ed564(const void*) { return 0; }

extern "C" bool fn_023ed56c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ed580(void*) {}

extern "C" void* fn_023ed584(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ed58c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a8e0, data_1048a8e4, data_100a7b1c, Token,
                            data_10485ed4, data_10486d3c, data_100a7b0c, Token, data_10485ed0,
                            data_10486d38, data_100a7afc);

extern "C" bool fn_023ed594(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
