#include <iostream>
#include <string>
#include <vector>
#include "FiniteFunctions.h"
#include <filesystem> //To check extensions in a nice way
#include "CustomFunctions.h"
#include <cmath> 
#include "gnuplot-iostream.h" //Needed to produce plots (not part of the course) 
#include <random>
#include <algorithm>


Normal::Normal(double range_min, double range_max, std::string outfile, double mu, double sigma)
  : FiniteFunction(range_min, range_max, outfile), m_mu(mu), m_sigma(sigma) {}

double Normal::normal(double x){
    const double pi = std::acos(-1.0);
    double z = (x-m_mu)/m_sigma;
    return std::exp(-0.5 * z * z) / (m_sigma * std::sqrt(2 * pi));
}

double Normal::callFunction(double x) { return this->normal(x); }




std::vector<double> Normal::Sample(int Nsamples){
    std::random_device rd;
    std::mt19937 mtEngine{rd()};
    std::uniform_real_distribution<double> uniformPDF{rangeMin(), rangeMax()};
    std::uniform_real_distribution<double> TPDF{0,1};

    std::vector<double> samples;
    double rand_x = uniformPDF(mtEngine);

    for (int i = 0; i <Nsamples; i++){
        std::normal_distribution<double> proposal(rand_x,3);
        double rand_y = proposal(mtEngine);

        double A = 0.0;
        if (rand_y >= rangeMin() && rand_y <= rangeMax()){
            A = std::min(callFunction(rand_y)/callFunction(rand_x),1.0);
        }



        double T = TPDF(mtEngine);
        if (T<A){
            rand_x = rand_y; 
        }

        samples.push_back(rand_x);

    }
    return samples;


}




Cauchy::Cauchy(double range_min, double range_max, std::string outfile, double gamma, double xO): FiniteFunction(range_min,range_max,outfile), m_gamma(gamma), m_xO(xO){}

double Cauchy::cauchy(double x){

    const double pi = std::acos(-1.0);
    double z = (x-m_xO)/m_gamma;
    return 1/(pi*m_gamma*(1+z*z));
}

double Cauchy::callFunction(double x) {return this ->cauchy(x);}


std::vector<double> Cauchy::Sample(int Nsamples){
    std::random_device rd;
    std::mt19937 mtEngine{rd()};
    std::uniform_real_distribution<double> uniformPDF{rangeMin(), rangeMax()};
    std::uniform_real_distribution<double> TPDF{0,1};

    std::vector<double> samples;
    double rand_x = uniformPDF(mtEngine);

    for (int i = 0; i <Nsamples; i++){
        std::normal_distribution<double> proposal(rand_x,3);
        double rand_y = proposal(mtEngine);

        double A = 0.0;
        if (rand_y >= rangeMin() && rand_y <= rangeMax()){
            A = std::min(callFunction(rand_y)/callFunction(rand_x),1.0);
        }



        double T = TPDF(mtEngine);
        if (T<A){
            rand_x = rand_y; 
        }

        samples.push_back(rand_x);

    }
    return samples;


}


CrystalBall::CrystalBall(double range_min, double range_max, std::string outfile, double n, double alpha, double sigma, double xbar):FiniteFunction(range_min,range_max,outfile),m_n(n),m_alpha(alpha),m_sigma(sigma),m_xbar(xbar){}

double CrystalBall::crystalball(double x){
    const double pi = std::acos(-1.0);
    double n_a = m_n/std::abs(m_alpha);
    double expon = std::exp(-(std::abs(m_alpha)*std::abs(m_alpha)/2));
    double C = n_a*(1/(m_n-1))*expon;
    double D = std::sqrt(pi/2)*(1+std::erf((std::abs(m_alpha))/std::sqrt(2)));
    double N = 1/(m_sigma*(C+D));
    double B = n_a- std::abs(m_alpha);
    double A =  std::pow(n_a,m_n)*expon;
    if ((x-m_xbar)/m_sigma > -m_alpha){
        return N*std::exp(-(x-m_xbar)*(x-m_xbar)/(2*m_sigma*m_sigma));
    }
    else{
        return N*A*std::pow(B-((x-m_xbar)/m_sigma),-m_n);
    }
}




double CrystalBall::callFunction(double x) {return this->crystalball(x);}


std::vector<double> CrystalBall::Sample(int Nsamples){
    std::random_device rd;
    std::mt19937 mtEngine{rd()};
    std::uniform_real_distribution<double> uniformPDF{rangeMin(), rangeMax()};
    std::uniform_real_distribution<double> TPDF{0,1};

    std::vector<double> samples;
    double rand_x = uniformPDF(mtEngine);

    for (int i = 0; i <Nsamples; i++){
        std::normal_distribution<double> proposal(rand_x,3);
        double rand_y = proposal(mtEngine);

        double A = 0.0;
        if (rand_y >= rangeMin() && rand_y <= rangeMax()){
            A = std::min(callFunction(rand_y)/callFunction(rand_x),1.0);
        }



        double T = TPDF(mtEngine);
        if (T<A){
            rand_x = rand_y; 
        }

        samples.push_back(rand_x);

    }
    return samples;


}