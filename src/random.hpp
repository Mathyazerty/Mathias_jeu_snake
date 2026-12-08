#pragma once

/// Returns an integer between min (included) and max (excluded).
int random_int(int min, int max);

/// Returns a float between min (included) and max (excluded).
float random_float(float min, float max);

bool true_with_probability(float probability_of_being_true);

/// Sets the seed used by the random-number generator.
/// Using the same seed produces the same sequence of random values.
void set_random_seed(int seed);