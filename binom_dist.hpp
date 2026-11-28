#pragma once
#include <vector>

class binom_dist_calculation
{
    public:
    binom_dist_calculation(int blocks_count, double average_concentration_in_matrix_) : N(blocks_count), average_concentration_in_matrix(average_concentration_in_matrix_) {}
    ~binom_dist_calculation() = default;

    double ln_factorial(int n);
    double binomial_distribution_dot(int n);
    std::vector<double> binomial_distribution();

    private:
    int N{0};
    double average_concentration_in_matrix{0.0};
};