#include "kde.h"

KernelDensity::KernelDensity(){} // Default Contructor

double KernelDensity::SilvermanBandwidth(size_t num_rows, size_t dimensions){
  if(num_rows < 2 || dimensions == 0){
    throw std::invalid_argument("Invalid number of rows or dimensions");
  }
  double exponent = -1.0/(dimensions + 4.0);
  double base = (num_rows * (dimensions+2.0))/4.0;
  return std::pow(base,exponent);
}

std::vector<double> KernelDensity::GaussianKernel(
  const std::vector<double>& SquaredDist,
  const size_t p, // Number of dimensions
  double h
){
  if(h <= 0.0 || p == 0){
    throw std::invalid_argument("Invald bandwidth or dimensions");
  }

  const double pi = std::acos(-1.0);

  std::vector<double> k_weights(SquaredDist.size(), 0.0);
  double normalization_factor = 1.0/(std::pow(2.0 * pi, p/2.0) * std::pow(h, p));
  
  double dist_contribution_normalizer = 2.0 * h * h;

  for(size_t i=0; i<SquaredDist.size(); i++){
    k_weights[i] = normalization_factor * std::exp(-SquaredDist[i]/dist_contribution_normalizer);
  }
  return k_weights;
}

double KernelDensity::KDE(const std::vector<double>& SquareDist, size_t p)
{
  if (SquareDist.empty())
    throw std::invalid_argument("Empty dataset");

  double h =  SilvermanBandwidth(SquareDist.size(), SquareDist.size());

  std::vector<double> weights =
    GaussianKernel(SquareDist, p, h);

    return std::accumulate(
        weights.begin(), weights.end(), 0.0
    ) / weights.size();
}

KernelDensity::~KernelDensity(){} // Destructor