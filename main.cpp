#include "model.h"

using namespace std;

// This function initializes the parameters for the second 21 days model.
void ParametersInitializer21DaysModel() {
    params.microglia = 350.0;       // cells/mm²            // average microglia density                     
    params.microgliaAtivada = 20.0; // cells/mm²            // average activated microglia density                     
    params.oligod = 400.0;          // cells/mm²            // average oligodendrocyte density                             
    params.citoP = 198.0;           // pg/ml                // average pro-inflamatory cytokine concentration
    params.citoA = 392.0;           // pg/ml                // average anti-inflamatory cytokine concentration              
    
    params.deltaMH = 2.4e-1;     // dia^-1               // homeostasis rate of homeostatic microglia
    params.lambda1MH = 7.0e-1;   // cells/mm²*dia        // 1st activation rate of microglia of homeostatic microglia
    params.niMA = 4.0e-3;        // cells/mm²*dia        // microglia decay rate 
    params.lambda2MH = 2.0e-2;   // cells/mm²*dia        // 2nd activation rate of microglia of homeostatic microglia
    params.miMA = 2.0e-1;        // dia^-1               // anti-inflamatory cytokine production rate 

    params.p = 1.0e-1;           // dia^-1               // homeostasis rate of oligodendrocyte
    params.gamma = 4.0e-2;       // cells*ml/mm²*pg*dia  // pro-inflamatory cytokine-induced oligodendrocyte damage 
    
    params.deltaCP = 2.0e-2;     // dia^-1               // homeostasis rate of pro-inflamatory cytokines
    params.betaCP = 8.0e-1;      // pg*mm²/ml*cells*dia  // pro-inflamatory cytokine production rate per microglia               
    params.kappaCP = 1.0e-1;     // dia^-1               // pro-inflamatory cytokine decay rate                                  
    
    params.deltaCA = 1.0e-2;     // dia^-1               // homeostasis rate of pro-inflamatory cytokines
    params.betaCA = 8.4e-1;      // pg*mm²/ml*cells*dia  // anti-inflamatory cytokine production rate               
    params.kappaCA = 4.0e-1;     // dia^-1               // anti-inflamatory cytokine decay rate 

    params.MOG = 1;              // microglia activation threshold
    params.epsilon = 0.90;       // treatment efficacy
}

int main() { 
    // RUN SIMULATION FOR MODEL 2 (WITH MICROGLIA BASAL DENSITY)
    ParametersInitializer21DaysModel();

    double dt = 0.01;      // TIME STEP (DAYS)
    double t_final = 40.0;  // FINAL TIME (DAYS)

    // INITIAL CONDITIONS
    //    x[6]            = {MB[0], MA[0], O[0], CP[0], CA[0], T[0]}
    double x[NUM_VAR_M2] = {params.microglia, params.microgliaAtivada, 400.0, params.citoP, params.citoA, params.microglia+params.microgliaAtivada};

    string fileNameModel2 = "dadosModelo.csv"; // OUTPUT FILE NAME
    solveModel(x, dt, t_final, fileNameModel2);

    //runEpsilonSweep(dt, t_final);

    return 0;
}