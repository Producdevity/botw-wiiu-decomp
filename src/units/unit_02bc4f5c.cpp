#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_02bc380c(void* p) { return -1; }

extern "C" int fn_02bc3814(void* p) { return -1; }

extern "C" bool fn_02bc381c(void* p) { return false; }

namespace {
struct InferredInner {
    unsigned char value;
};

struct InferredObject {
    unsigned char unknown_0[460];
    InferredInner* inner;
};
} // namespace

extern "C" unsigned char fn_02bc4900(void* context) {
    const InferredObject* object = static_cast<const InferredObject*>(context);
    return object->inner->value;
}

extern "C" unsigned char fn_02bc4900(void* context);

extern "C" bool fn_02bc490c(void* context) { return fn_02bc4900(context) == 0; }

extern "C" void fn_02bc4e24(void* p, float* out) {
    const char* q = (const char*)p;
    out[0] = *(const float*)(q + 244);
    out[1] = *(const float*)(q + 260);
    out[2] = *(const float*)(q + 276);
}

extern "C" void fn_02bc4e40(void* p, float* out) {
    const char* q = (const char*)p;
    out[0] = *(const float*)(q + 292);
    out[1] = *(const float*)(q + 308);
    out[2] = *(const float*)(q + 324);
}

extern "C" float data_101b851c;

extern "C" float fn_02bc4e80(void* object) {
    return data_101b851c - (*(float*)((char*)object + 412));
}

extern "C" bool fn_02bc5118(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02bc515c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bc51a0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02bc51e4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02bc5228(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bc5234(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bc5240(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bc524c(void* p) { return false; }

extern "C" bool fn_02bc5254(void* p) { return false; }

extern "C" bool fn_02bc525c(void* p) { return true; }

extern "C" bool fn_02bc5264(void* p) { return false; }

extern "C" bool fn_02bc526c(void* p) { return false; }

extern "C" bool fn_02bc5274(void* p) { return true; }

extern "C" void* fn_02bc5280(void*, void*) { return 0; }

extern "C" int fn_02bc5288(const void*) { return 0; }

extern "C" bool fn_02bc5290(void* p) { return true; }

extern "C" void* fn_02bc5298(const void*) { return 0; }

extern "C" bool fn_02bc52a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bc52b4(void*) {}

extern "C" void* fn_02bc52b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bc5ab0(void*, const void*) { return true; }

extern "C" bool fn_02bc5ab8(void* p) { return true; }

extern "C" bool fn_02bc5ac0(void* p) { return true; }

extern "C" bool fn_02bc5acc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_02bc5ad4, Token, data_1048fc60, data_104905c4,
                            data_101b8434, Token, data_1048fc5c, data_104905c0, data_101b8424,
                            Pointer, data_1048fc58, data_104905bc, data_101b8414, Token,
                            data_1048fbf8, data_10490558, data_101b8404, Token, data_1048fbdc,
                            data_10490534, data_101b83f4, Pointer, data_10485ed4, data_10486d3c,
                            data_101b83e4, Token, data_10485ed0, data_10486d38, data_101b83d4);

extern "C" bool fn_02bc5ad4(const void*, const RuntimeTag* other) {
    return RuntimeType_02bc5ad4::isDerivedFrom(other);
}
