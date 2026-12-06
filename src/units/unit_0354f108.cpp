extern "C" const float data_102e0760;

extern "C" const float data_102e0764;

extern "C" void fn_03bb5d88(void* target, float value);

extern "C" void fn_03bb60c8(void* target, float first, float second);

extern "C" void fn_0354eebc(unsigned char* object, float value) {
    if (value != data_102e0764) {
        fn_03bb5d88(object + 124, data_102e0764);
        unsigned char* target = object + 124;
        fn_03bb60c8(target, data_102e0760, value);
    }
}

namespace {
struct Request {
    char unknown_0[4];
    void* target;
};
} // namespace

extern "C" char* fn_035194bc();

extern "C" void* fn_03513434(void*);

extern "C" void* fn_03baa330(int);

extern "C" void* fn_03bad7fc(void*, void*);

extern "C" void* fn_03513838(void*, void*);

extern "C" void fn_0354efc8(void* self, void* request) {
    void* entry = fn_03513434(fn_035194bc());
    if (entry != 0) {
        void* target = ((Request*)request)->target;
        if (target != 0) {
            void* owner = fn_03baa330((int)target);
            if (owner != 0) {
                fn_03bad7fc(owner, entry);
                fn_03513838(entry, target);
            }
        }
    }
}
