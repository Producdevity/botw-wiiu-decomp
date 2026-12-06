#include "botw/ghs_intrinsics.h"

struct ReadyFlagged {
    char unknown_0[0x50];
    unsigned char ready;
};

struct DependentNode {
    char unknown_0[0x18];
    void* source;
    char unknown_1c[0x3c - 0x1c];
    unsigned char notifier[0x50 - 0x3c];
    unsigned char flags;
};

extern "C" ReadyFlagged* fn_03b9e7e0(void* source);

extern "C" void fn_03b9d104(void* notifier);

extern "C" void fn_03b9f39c(DependentNode* node) {
    unsigned char flags = node->flags;
    if ((flags >> 1) & 1) {
        return;
    }
    ReadyFlagged* resolved = fn_03b9e7e0(node->source);
    if (resolved != 0 && resolved->ready != 0) {
        fn_03b9d104(node->notifier);
    }
}

extern "C" void fn_03b9de88(void* notifier, void* value, void* context, int index);

extern "C" void fn_03b9faec(DependentNode* node, void* value, void* context, int index) {
    __schedule_barrier();
    void* source = node->source;
    ReadyFlagged* resolved = fn_03b9e7e0(source);
    if (!resolved->ready)
        return;
    unsigned char* notifier = node->notifier;
    fn_03b9de88(notifier, value, context, index);
}

extern "C" void fn_03b9e020(void* notifier, void* value, int index);

extern "C" void fn_03b9fb60(DependentNode* node, void* value, int index) {
    __schedule_barrier();
    void* source = node->source;
    ReadyFlagged* resolved = fn_03b9e7e0(source);
    if (!resolved->ready)
        return;
    unsigned char* notifier = node->notifier;
    fn_03b9e020(notifier, value, index);
}

extern "C" void fn_03b9e13c(void* notifier, int index);

extern "C" void fn_03b9fbc4(DependentNode* node, int index) {
    __schedule_barrier();
    ReadyFlagged* resolved = fn_03b9e7e0(node->source);
    if (resolved->ready) {
        fn_03b9e13c(node->notifier, index);
    }
}

namespace {
struct InferredObject {
    unsigned char unknown_0[72];
    unsigned int value;
};
} // namespace

extern "C" bool fn_03b9fc18(const InferredObject* object) { return object->value != 0; }

extern "C" void fn_03b9e8e4(void*, void*, void*);

extern "C" void fn_03b9f188(void*, void*, void*);

namespace {
struct ValueForwardTarget {
    char unknown_0[0x18];
    void* value_18;
};
} // namespace

extern "C" void fn_03b9fc28(void* object, void* first, void* second) {
    fn_03b9e8e4(static_cast<ValueForwardTarget*>(object)->value_18, first, second);
    fn_03b9f188(object, first, second);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_03ba0cc0(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(12));
    if (context) {
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}
