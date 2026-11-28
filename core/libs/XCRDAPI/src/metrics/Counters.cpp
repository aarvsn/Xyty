#include "Counters.hpp"

Xyty::Storage::Counters& Xyty::Storage::GetCounters() {
    static Counters counters;
    return counters;
}
