#ifndef _MODEL_H_
#define _MODEL_H_
#define NUM_VAR_M1 4
#define NUM_VAR_M2 6

#include <iostream>
#include <string>
#include <fstream>
#include <cmath>

struct parameters {
    double microglia;          // average microglia density              
    double microgliaAtivada;   // average activated microglia density
    double oligod;             // average oligodendrocyte density              
    double citoP;              // average pro-inflamatory cytokine concentration  
    double citoA;              // average anti-inflamatory cytokine concentration  

    double deltaMH;            // homeostasis rate of homeostatic microglia
    double lambda1MH;          // 1st activation rate of homeostatic microglia    
    double lambda2MH;          // 2nd activation rate of homeostatic microglia    
    double niMA;               // anti-inflamatory cytokine inhibition rate of microglia activation
    double miMA;               // microglia decay rate                 

    double p;                  // production rate of oligodendrocyte
    double gamma;              // pro-inflamatory cytokine-induced oligodendrocyte damage

    double deltaCP;            // homeostasis rate of pro-inflamatory cytokines
    double betaCP;             // pro-inflamatory cytokine production rate per microglia       
    double kappaCP;            // pro-inflamatory cytokine decay rate                       

    double deltaCA;            // homeostasis rate of anti-inflamatory cytokines
    double betaCA;             // anti-inflamatory cytokine production rate
    double kappaCA;            // anti-inflamatory cytokine decay rate   

    double MOG;                // microglia activation threshold
    double epsilon;            // treatment efficacy
};

extern parameters params;

void eulerMethod(double *x, double dt);

void rk4(double *x, double dt);

void calculateDerivatives(double *current_x, double *dxdt);

void solveModel(double *x, double dt, double t_final, const std::string &file_name);

void writeFile(double *x, double t, std::ofstream &file);

void ParametersInitializer21DaysModel();

void runEpsilonSweep(double dt, double t_final);

#endif