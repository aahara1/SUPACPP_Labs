#include <iostream>
#include <string>
#include <fstream>
#include <cmath>
#include <vector>
#include <numeric>
#include "FiniteFunctions.h"
#include <filesystem> //To check extensions in a nice way
#include "CustomFunctions.h"
#include <algorithm>   // std::sort
#include "gnuplot-iostream.h" //Needed to produce plots (not part of the course) 

int main(){
std::string inputfile= "Outputs/data/MysteryData15160.txt";
std::ifstream dataFile;
dataFile.open(inputfile);

std::vector<double> dataValues;
std::string line;
while (std::getline(dataFile, line)){
    dataValues.push_back(std::stod(line));
}

dataFile.close();

double xmin = *std::min_element(dataValues.begin(), dataValues.end()); // star is used because we want the actual value not the location
double xmax = *std::max_element(dataValues.begin(), dataValues.end());

FiniteFunction f(xmin, xmax, "DefaultFunction"); // creates object of class finitefunctionts f. We can then do things to f

// f.plotFunction();              // add the function curve to the plot
// f.plotData(dataValues, 50);    // add the data as a histogram with 50 bins
// f.printInfo();


double mean = std::accumulate(dataValues.begin(), dataValues.end(), 0.0) / dataValues.size(); // finding the mean

double sumSq = 0.0;
for (double v : dataValues) sumSq += (v - mean) * (v - mean);
double stdev = std::sqrt(sumSq / dataValues.size()); // finding std

Normal n(xmin,xmax,"NormalFunction", mean, stdev);

// n.plotFunction();
// n.plotData(dataValues,50);





std::vector<double> sorted = dataValues;   // copy, so the original order is kept
std::sort(sorted.begin(), sorted.end());

size_t N = sorted.size();
double median = sorted[N / 2];
double q1     = sorted[N / 4];        // 25th percentile
double q3     = sorted[3 * N / 4];    // 75th percentile

double xO    = median;
double gamma = (q3 - q1) / 2.0;

Cauchy c(xmin,xmax,"CauchyFunction", gamma, xO);
// c.plotFunction();
// c.plotData(dataValues,50);



double xbar  = median;
double sigma = (q3 - q1) / 1.349;

CrystalBall b(xmin,xmax,"CrystalBallFunction",5,2,sigma,xbar);
// b.plotFunction();
// b.plotData(dataValues,50);

std::random_device rd;
std::mt19937 mtEngine{rd()};
std::uniform_real_distribution<double> uniformPDF{xmin,xmax};
std::uniform_real_distribution<double> TPDF{0,1};
std::normal_distribution<double> gaussian(rand_x,3)


double rand_x = uniformPDF(mtEngine);
double T = TPDF(mtEngine);
double rand_y = gaussian(mtEngine);


double A = std::min(c.callFunction(rand_y)/c.callFunction(rand_x),1);

if (T<A){
    x 
}

}