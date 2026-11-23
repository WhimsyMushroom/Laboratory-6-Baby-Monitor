#include "CryState.hpp"

#include <cassert>
#include <cstdio>

int main()
{
    constexpr float threshold = 0.8f;
    bool is_crying = false;

    assert(update_cry_state(0.91f, 0.09f, threshold, is_crying) == CryStateChange::crying_started);
    assert(is_crying);

    assert(update_cry_state(0.95f, 0.05f, threshold, is_crying) == CryStateChange::none);
    assert(is_crying);

    assert(update_cry_state(0.55f, 0.45f, threshold, is_crying) == CryStateChange::none);
    assert(is_crying);

    assert(update_cry_state(0.80f, 0.80f, threshold, is_crying) == CryStateChange::none);
    assert(is_crying);

    assert(update_cry_state(0.12f, 0.88f, threshold, is_crying) == CryStateChange::crying_ended);
    assert(!is_crying);

    assert(update_cry_state(0.10f, 0.90f, threshold, is_crying) == CryStateChange::none);
    assert(!is_crying);

    assert(update_cry_state(0.80f, 0.20f, threshold, is_crying) == CryStateChange::crying_started);
    assert(is_crying);

    std::puts("Cry-state tests passed (7 cases).");
    return 0;
}
