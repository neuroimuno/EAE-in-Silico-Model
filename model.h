#ifndef _MODEL_H_
#define _MODEL_H_
#define NUM_VAR 9

#include <iostream>
#include <string>
#include <fstream>
#include <cmath>

struct parameters {
    double microglia;         // average microglia density                     
    double microgliaAtivada;  // average activated microglia density           
    double oligod;            // average oligodendrocyte density               
    double citoP;             // average pro-inflamatory cytokine concentration
    double citoA;             // average pro-inflamatory cytokine concentration
    double tHelper;           // basal density of Helper T cells               
    double tCytotoxic;        // basal density of Cytotoxic T cells            
    
    double betaCP;  // pro-inflamatory cytokines production rate
    double beta1CA;  // anti-inflamatory cytokines production rate per Helper T cells
    double beta2CA;  // anti-inflamatory cytokines production rate per Regulatory T cells
    double betaTH;  // Helper T cells proliferation rate
    double betaTC;  // Cytotoxic T cells proliferation rate
    double beta1TR;  // Regulatory T cells proliferation rate due to T cells increment
    double beta2TR;  // Regulatory T cells proliferation rate due to pro-inflamatory cytokine increment

    double alphaTH; // Helper T cells apoptosis rate
    double alphaTC; // Cytotoxic T cells apoptosis rate
    double alphaTR; // Regulatory T cells apoptosis rate

    double niMA;    // anti-inflamatory cytokine inhibition rate of activated microglia

    double deltaMH; // homeostasis rate of homeostatic microglia
    double deltaCP; // homeostasis rate of pro-inflamatory cytokines
    double deltaCA; // homeostasis rate of anti-inflamatory cytokines
    double deltaTH; // homeostasis rate of Helper T cells
    double deltaTC; // homeostasis rate of Cytotoxic T cells

    double kappaTH; // Regulatory T cells inhibition rate of Helper T cells 
    double kappaTC; // Regulatory T cells inhibition rate of Cytotoxic T cells
    double kappaTR; // anti-inflamatory cytokine inhibition rate of Cytotoxic T cells

    double miMA;    // activated microglia decay rate
    double miCP;    // pro-inflamatory cytokines decay rate
    double miCA;    // anti-inflamatory cytokines decay rate

    double rho;     // production rate of oligodendrocyte

    double lambda1MH; // 1st activation rate of microglia    
    double lambda2MH; // 2nd activation rate of microglia     

    double gammaTC;   // Cytotoxic T cells oligodendrocyte damage rate
    double gammaMA;   // activated microglia oligodendrocyte damage rate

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