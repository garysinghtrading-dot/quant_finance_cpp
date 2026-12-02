#ifndef KernelDensity_H
#define KernelDensity_H

#include<vector>
#include<algorithm>
#include<numeric>
#include<cmath>
#include<stdexcept>

class KernelDensity{
  private:
    double SilvermanBandwidth(size_t num_rows, size_t dimensions);
    std::vector<double> GaussianKernel(
      const std::vector<double>& SquaredDist,
      const size_t p,
      double h=1.0
    );
  public:
    KernelDensity(); // Defo Constuctor
    double KDE(const std::vector<double>& SquareDist, size_t p);
    ~KernelDensity(); // Destructor

};

#endif