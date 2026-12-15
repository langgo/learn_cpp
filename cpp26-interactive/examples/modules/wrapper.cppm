module;

#include "legacy.hpp"
#define WRAPPER_INTERNAL_MODE 1

export module wrapper;

export int run_legacy(int value) {
    return legacy_twice(value);
}
