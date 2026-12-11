#include "model.h"

using namespace std;

// This function initializes the parameters for the second 21 days model.
void ParametersInitializer21DaysModel() {
    params.microglia = 350.0; // cells/mm²            // average microglia density                     
    params.oligod = 400.0;    // cells/mm²            // average oligodendrocyte density                             
    params.citoP = 198.0;    // cells/mm²            // average pro-inflamatory cytokine concentration
    params.citoA = 392.0;    // cells/mm²            // average anti-inflamatory cytokine concentration              
    
    params.deltaMH = 2.4e-1;  // dia^-1               // production rate of microglia
    params.lambda = 7.0e-1;   // cells/mm²*dia        // activation rate of microglia by basal microglia
    params.ni = 4.0e-3;       // cells/mm²*dia        // microglia decay rate 
    params.betaMA = 1.2e-3;   // pg*mm²/ml*cells*dia  // pro-inflamatory cytokine production rate per microglia               
    params.miMA = 1.0e-1;     // dia^-1               // anti-inflamatory cytokine production rate 

    params.p = 1.0e-1;        // dia^-1               // production rate of oligodendrocyte
    params.gamma = 4.0e-2;    // cells*ml/mm²*pg*dia  // pro-inflamatory cytokine -induced oligodendrocyte damage 
    
    params.deltaCP = 1.0e-2;  // dia^-1               // production rate of pro-inflamatory cytokines
    params.betaCP = 8.4e-1;     // pg*mm²/ml*cells*dia  // pro-inflamatory cytokine production rate per microglia               
    params.alpha = 5.0e-3;    // dia^-1               // pro-inflamatory cytokine decay rate                                  
    
    params.deltaCA = 1.0e-2;  // dia^-1               // production rate of pro-inflamatory cytokines
    params.betaCA = 8.4e-1;     // pg*mm²/ml*cells*dia  // pro-inflamatory cytokine production rate per microglia               
    params.kappa = 3.0e-1;    // dia^-1               // anti-inflamatory cytokine decay rate 

    params.MOG = 1;       // microglia activation threshold
    params.epsilon = 0.0;     // treatment efficacy
}

int main() { 
    // RUN SIMULATION FOR MODEL 2 (WITH MICROGLIA BASAL DENSITY)
    ParametersInitializer21DaysModel();

    double dt = 0.01;      // TIME STEP (DAYS)
    double t_final = 40.0;  // FINAL TIME (DAYS)

    // INITIAL CONDITIONS
    //    x[6]            = {MB[0], MA[0], O[0], CP[0], CA[0], T[0]}
    double x[NUM_VAR_M2] = {params.microglia, 0.0, 400.0, params.citoP, params.citoA, params.microglia};

    string fileNameModel2 = "dadosModelo.csv"; // OUTPUT FILE NAME
    solveModel(x, dt, t_final, fileNameModel2);

    //runEpsilonSweep(dt, t_final);

    return 0;
}