#include "binom_dist.hpp"
#include <iostream>
#include <cmath>
#include <stdexcept>

double binom_dist_calculation::ln_factorial(int n)
{
    if (n < 0) 
    {
        throw std::invalid_argument("Error: n < 0");
    }

    errno = 0;
    double n_factorial = std::lgamma(n + 1.0);  //Г(n+1) = n!

    if (errno == ERANGE) 
    {
        throw std::overflow_error("Error: lgamma overflow");
    }

    return n_factorial;
}

double binom_dist_calculation::binomial_distribution_dot(int n)
{
    if (N < 0)
    {    
        throw std::invalid_argument("Error: N < 0");
    }

    // if (n < 0 || n > N)
    //{
    //    throw std::invalid_argument("Error: n out of [0, N]");
    //}     
    
    if (average_concentration_in_matrix <= 0.0 || average_concentration_in_matrix >= 1.0) 
    {
        throw std::invalid_argument("Error: average_concentration_in_matrix out of (0, 1)");
    }

    double N_factorial = ln_factorial(N);
    double n_factorial = ln_factorial(n);
    double N_n_factorial = ln_factorial(N-n);
    
    double ln_coef = N_factorial - n_factorial - N_n_factorial;
    double ln_distrib_dot = std::log(N) + ln_coef + n * std::log(average_concentration_in_matrix) + (N-n) * std::log(1 - average_concentration_in_matrix); // теперь не должно быть overflowed

    return std::exp(ln_distrib_dot);    
}

std::vector<double> binom_dist_calculation::binomial_distribution()
{
    std::vector<double> result (N+1);
    for (int n = 0; n <= N; n++){
        result[n] = binomial_distribution_dot(n);
    }

    return result;    
}
