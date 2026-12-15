#include "status.hpp"

void restore() {
    status = 7;
}

#ifndef EXPLICIT_ONLY
namespace {
[[maybe_unused]] const bool restored = (restore(), true);
}
#endif
