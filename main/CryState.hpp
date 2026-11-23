#pragma once

enum class CryStateChange
{
    none,
    crying_started,
    crying_ended,
};

// Apply the lab model's confidence rule independently of the microphone and
// ESP-IDF so the state transitions can be checked on a regular computer.
inline CryStateChange update_cry_state(float crying_score, float noise_score,
                                       float threshold, bool &is_crying)
{
    if (crying_score >= threshold && crying_score > noise_score && !is_crying)
    {
        is_crying = true;
        return CryStateChange::crying_started;
    }

    if (noise_score >= threshold && noise_score > crying_score && is_crying)
    {
        is_crying = false;
        return CryStateChange::crying_ended;
    }

    return CryStateChange::none;
}
