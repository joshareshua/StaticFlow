#include "bench_runner.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {

using staticflow::bench::Options;
using staticflow::bench::Payload;
using staticflow::bench::emit_json;

Options parse(int argc, char** argv) {
    Options opt;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        auto need = [&](const char* name) -> std::string {
            if (i + 1 >= argc) {
                std::cerr << "missing value for " << name << "\n";
                std::exit(2);
            }
            return argv[++i];
        };
        if (arg == "--impl") opt.impl = need("--impl");
        else if (arg == "--workload") opt.workload = need("--workload");
        else if (arg == "--mode") opt.mode = need("--mode");
        else if (arg == "--payload") opt.payload = static_cast<std::size_t>(std::stoul(need("--payload")));
        else if (arg == "--capacity") opt.capacity = static_cast<std::size_t>(std::stoul(need("--capacity")));
        else if (arg == "--batch") opt.batch = static_cast<std::size_t>(std::stoul(need("--batch")));
        else if (arg == "--trial") opt.trial = std::stoi(need("--trial"));
        else if (arg == "--warmup") opt.warmup_s = std::stod(need("--warmup"));
        else if (arg == "--measure") opt.measure_s = std::stod(need("--measure"));
        else if (arg == "--seed") opt.seed = static_cast<std::uint64_t>(std::stoull(need("--seed")));
        else if (arg == "--out") opt.out = need("--out");
        else {
            std::cerr << "unknown argument " << arg << "\n";
            std::exit(2);
        }
    }
    return opt;
}

template<typename T, std::size_t Usable>
int run_named(const Options& opt) {
    constexpr std::size_t Storage = Usable + 1;
    const double overhead = staticflow::bench::measure_clock_overhead_ns();
    const std::string& impl = opt.impl;
    if (impl == "mutex") {
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::mutex_adapter<T, Storage>, T>(opt), overhead);
    }
    if (impl == "seq_cst") {
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::seq_cst_adapter<T, Storage>, T>(opt), overhead);
    }
    if (impl == "acq_rel") {
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::acq_rel_adapter<T, Storage>, T>(opt), overhead);
    }
    if (impl == "padded") {
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::padded_adapter<T, Storage>, T>(opt), overhead);
    }
    if (impl == "cached") {
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::cached_adapter<T, Storage>, T>(opt), overhead);
    }
    if (impl == "stage6") {
        using Q = staticflow::spsc_queue_stage6<T, staticflow::capacity<Storage>,
            staticflow::cached_index, staticflow::padded, staticflow::acquire_release>;
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::stage6_adapter<Q, T>, T>(opt), overhead);
    }
    if (impl == "stage7") {
        using Q = staticflow::spsc_queue_stage7<T, staticflow::capacity<Storage>,
            staticflow::cached_index, staticflow::padded, staticflow::acquire_release>;
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::inplace_adapter<Q, T>, T>(opt), overhead);
    }
    if (impl == "stage8") {
        using Q = staticflow::spsc_queue_stage8<T, staticflow::capacity<Storage>,
            staticflow::cached_index, staticflow::padded, staticflow::acquire_release,
            staticflow::batch<32>>;
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt), overhead);
    }
    if (impl == "staticflow_default") {
        using Q = staticflow::spsc_queue<T, staticflow::capacity<Storage>>;
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt), overhead);
    }
    if (impl == "staticflow_manual") {
        using Q = staticflow::spsc_queue<T, staticflow::capacity<Storage>,
            staticflow::cached_index, staticflow::cache_aligned<128>,
            staticflow::acquire_release, staticflow::batch<32>>;
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt), overhead);
    }
    if (impl == "staticflow_tuned") {
        using Q = staticflow::tuned_queue<T, Storage>;
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::batch_adapter<Q, T>, T>(opt), overhead);
    }
    if (impl == "rigtorp") {
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::rigtorp_adapter<T>, T>(opt), overhead);
    }
    if (impl == "boost") {
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::boost_adapter<T, Usable>, T>(opt), overhead);
    }
    if (impl == "moodycamel") {
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::moodycamel_adapter<T>, T>(opt), overhead);
    }
    if (impl == "folly") {
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::folly_adapter<T>, T>(opt), overhead);
    }
    if (impl == "atomic_queue") {
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::atomic_adapter<T, static_cast<unsigned>(Usable)>, T>(opt), overhead);
    }
    if (impl == "drogalis") {
        return emit_json(opt, staticflow::bench::run_adapter<staticflow::bench::drogalis_adapter<T>, T>(opt), overhead);
    }
    std::cerr << "unknown impl " << impl << "\n";
    return 2;
}

template<typename T>
int dispatch_capacity(const Options& opt) {
    if (opt.capacity == 64) return run_named<T, 64>(opt);
    if (opt.capacity == 1024) return run_named<T, 1024>(opt);
    if (opt.capacity == 65536) return run_named<T, 65536>(opt);
    std::cerr << "unsupported capacity\n";
    return 2;
}

}  // namespace

int main(int argc, char** argv) {
    const Options opt = parse(argc, argv);
    if (opt.payload == 8) return dispatch_capacity<Payload<8>>(opt);
    if (opt.payload == 64) return dispatch_capacity<Payload<64>>(opt);
    if (opt.payload == 256) return dispatch_capacity<Payload<256>>(opt);
    if (opt.payload == 1024) return dispatch_capacity<Payload<1024>>(opt);
    std::cerr << "unsupported payload\n";
    return 2;
}
