#include "adapters.hpp"
#include "payload.hpp"

#include <iostream>

namespace {

using staticflow::bench::Payload;

template<typename Adapter>
bool check_copy(const char* name) {
    Adapter adapter(64);
    Payload<64> in;
    Payload<64> out;
    for (std::uint64_t i = 0; i < 200; ++i) {
        in.fill(i);
        while (!adapter.try_push(in)) {
        }
        while (!adapter.try_pop(out)) {
        }
        if (!out.valid(i)) {
            std::cerr << name << " copy path failed at " << i << "\n";
            return false;
        }
    }
    return true;
}

}  // namespace

int main() {
    bool ok = true;
    ok = check_copy<staticflow::bench::rigtorp_adapter<Payload<64>>>("rigtorp") && ok;
    ok = check_copy<staticflow::bench::boost_adapter<Payload<64>, 64>>("boost") && ok;
    ok = check_copy<staticflow::bench::moodycamel_adapter<Payload<64>>>("moodycamel") && ok;
    ok = check_copy<staticflow::bench::folly_adapter<Payload<64>>>("folly") && ok;
    ok = check_copy<staticflow::bench::atomic_adapter<Payload<64>, 64>>("atomic_queue") && ok;
    ok = check_copy<staticflow::bench::drogalis_adapter<Payload<64>>>("drogalis") && ok;
    ok = check_copy<staticflow::bench::batch_adapter<
        staticflow::spsc_queue<Payload<64>, staticflow::capacity<65>>, Payload<64>>>("staticflow") && ok;
    if (!ok) {
        return 1;
    }
    std::cout << "all external queue adapter tests passed\n";
    return 0;
}
