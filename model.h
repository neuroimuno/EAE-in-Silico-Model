#ifndef _MODEL_H_
#define _MODEL_H_
#define NUM_VAR 9

#include <iostream>
#include <string>
#include <fstream>
#include <cmath>

struct parameters {
    double microglia; // average microglia density               
    double microgliaAtivada; // average activated microglia density               
    double oligod;    // average oligodendrocyte density              
    double citoP;     // average pro-inflamatory cytokine concentration
    double citoA;     // average pro-inflamatory cytokine concentration
    double tHelper;       // basal density of Helper T cells
    double tCytotoxic;    // basal density of Cytotoxic T cells
    
    double betaCP;  // Helper T cells proliferation rate
    double betaCA;  // Helper T cells proliferation rate
    double betaTH;  // Helper T cells proliferation rate
    double betaTC;  // Cytotoxic T cells proliferation rate
    double betaTR;  // Regulatory T cells proliferation rate

    double niMA;

    double deltaMH;
    double deltaCP;
    double deltaCA;
    double deltaTH;
    double deltaTC;

    double kappaTH; // Helper T cells decay rate
    double kappaTC; // Cytotoxic T cells decay rate
    double kappaTR; // Regulatory T cells decay rate

    double miMA;
    double miCP;
    double miCA;    

    double rho;       // production rate of oligodendrocyte

    double lambda1MH; // 1st activation rate of microglia    
    double lambda2MH; // 2nd activation rate of microglia     

    double gammaTC; // Cytotoxic T cells oligodendrocyte damage rate
    double gammaMA; // activated microglia oligodendrocyte damage rate

    double MOG;       // microglia activation threshold
    double epsilon;   // treatment efficacy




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