#include "botw/linear_ramp.h"

extern "C" char* data_1047f05c;

extern "C" float fn_03bb55c4() { return *(float*)(*(char**)(data_1047f05c + 28) + 36); }

extern "C" void fn_03bb5814(LinearRamp* ramp) {
    if (ramp->start != ramp->target) {
        ramp->start = ramp->current;
        ramp->current = fn_03bb57ac(ramp);
    }
}

extern "C" const float data_103cbab4;

extern "C" void fn_03bb5860(LinearRamp* ramp, float target, float duration) {
    if (data_103cbab4 > duration) {
        return;
    }
    ramp->target = target;
    if (target == ramp->start || duration == data_103cbab4) {
        fn_03bb572c(ramp, target);
    } else {
        ramp->rate = (target - ramp->start) / duration;
        ramp->current = fn_03bb57ac(ramp);
    }
}

struct LinearRamp;

extern "C" void fn_03bb572c(LinearRamp*, float);

extern "C" float fn_03bb57ac(LinearRamp*);

namespace {
struct Ramp {
    float current;
    float step;
    float target;
    float rate;
};
} // namespace

extern "C" void fn_03bb58e4(int ramp_address, void* unused1, void* unused2, void* unused3,
                            float new_target, float new_rate) {
    float current;
    float rate;
    rate = new_rate;
    if (!(data_103cbab4 > rate)) {
        current = ((Ramp*)ramp_address)->current;
        ((Ramp*)ramp_address)->target = new_target;
        if (new_target == ((Ramp*)ramp_address)->current || rate == data_103cbab4) {
            fn_03bb572c((LinearRamp*)ramp_address, new_target);
            return;
        }
        if (!((new_target - current) > data_103cbab4)) {
            rate = -rate;
        }
        ((Ramp*)ramp_address)->rate = rate;
        ((Ramp*)ramp_address)->step = fn_03bb57ac((LinearRamp*)ramp_address);
    }
}

extern "C" void fn_030a5188(void*, unsigned);

extern "C" void fn_030a5190(void*, void*);

extern "C" void fn_030a51c4(unsigned*, unsigned);

extern "C" int data_10549864;

extern "C" void fn_03bb6798(unsigned int* object, unsigned int value, void* other) {
    fn_030a5188(object, value);
    fn_030a5190(object, other);
    fn_030a51c4(object, (unsigned int)&data_10549864);
}
