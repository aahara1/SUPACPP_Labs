#include <iostream>
#include <string>
#include <fstream>
#include <cmath>
#include <vector>
#include <numeric>
#include "FiniteFunctions.h"
#include <filesystem> //To check extensions in a nice way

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

f.plotFunction();              // add the function curve to the plot
f.plotData(dataValues, 50);    // add the data as a histogram with 50 bins
f.printInfo();

return 0;


}