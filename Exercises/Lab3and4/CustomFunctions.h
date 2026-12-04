#pragma once
#include "FiniteFunctions.h"

class Normal : public FiniteFunction {
public:
  Normal(double range_min, double range_max, std::string outfile, double mu, double sigma);
  double callFunction(double x) override;
  std::vector<double> Sample(int Nsamples);

private:
  double m_mu;
  double m_sigma;
  double normal(double x);
};

class Cauchy: public FiniteFunction {
public:
    Cauchy(double range_min, double range_max, std::string outfile, double gamma, double xO);
    double callFunction(double x) override;
    std::vector<double> Sample(int Nsamples);
private:
    double m_gamma;
    double m_xO;
    double cauchy(double x);
};
class CrystalBall: public FiniteFunction {
public:
    CrystalBall(double range_min, double range_max, std::string outfile, double n, double alpha, double sigma, double xbar);
    double callFunction(double x) override;
    std::vector<double> Sample(int Nsamples);
private:
    double m_n;
    double m_alpha;
    double m_sigma;
    double m_xbar;
    double crystalball(double x);
};
