#include "botw/paired_subtract.h"

extern "C" const float data_103ef5c4;

extern "C" void fn_03cebc98(void* p) {
    *(unsigned*)((char*)p + 20) = 3;
    *(float*)((char*)p + 24) = data_103ef5c4;
}

extern "C" void* fn_03ced41c(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

extern "C" bool fn_03cef824(void* object) { return (*(int*)((char*)object + 60)) > 0; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03cef838(void* context) {
    if (!context)
        context = fn_0308e578(1);
    if (context) {
        *static_cast<unsigned char*>(context) = 1;
    }
    return context;
}
