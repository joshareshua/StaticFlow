#pragma once

#include <string>

#if defined(__APPLE__)
#include <mach/mach.h>
#include <mach/thread_policy.h>
#include <pthread.h>
#include <pthread/qos.h>
#endif

namespace staticflow::bench {

// macOS has no public hard CPU-pinning API equivalent to Linux
// pthread_setaffinity_np. THREAD_AFFINITY_POLICY is a hint that threads
// sharing a tag should share an L2 cache. QoS requests a performance core
// class. Neither call is reported as hard pinning.
inline std::string place_current_thread(int tag) {
#if defined(__APPLE__)
    pthread_set_qos_class_self_np(QOS_CLASS_USER_INTERACTIVE, 0);
    thread_affinity_policy_data_t policy{tag};
    const kern_return_t kr = thread_policy_set(
        mach_thread_self(),
        THREAD_AFFINITY_POLICY,
        reinterpret_cast<thread_policy_t>(&policy),
        THREAD_AFFINITY_POLICY_COUNT);
    if (kr == KERN_SUCCESS) {
        return "macos_qos_user_interactive+affinity_hint_tag_" + std::to_string(tag);
    }
    return "macos_qos_user_interactive+affinity_hint_failed";
#else
    (void)tag;
    return "thread_placement_unsupported";
#endif
}

}  // namespace staticflow::bench
