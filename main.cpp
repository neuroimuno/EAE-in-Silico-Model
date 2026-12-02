#include "model.h"

using namespace std;

// This function initializes the parameters for the second 21 days model.
void ParametersInitializer21DaysModel() {
    params.microglia = 350.0;   // average homeostatic microglia density                     
    params.oligod = 400.0;      // average oligodendrocyte density                             
    params.citoP = 198.0;       // basal pro-inflamatory cytokine concentration
    params.citoA = 392.0;       // basal anti-inflamatory cytokine concentration
    params.tHelper = 3000.0;    // basal density of homeostasis Helper T cells
    params.tCytotoxic = 3400.0; // basal density of homeostasis Cytotoxic T cells

    params.delta = 1.0e-1;   // production rate of microglia
    params.gammaMA = 2.0e-5; // pro-inflamatory cytokine-induced oligodendrocyte damage            

    params.alphaTH = 4.0e-1; // Helper T cells homeostasis rate
    params.alphaTC = 2.8e-1; // Cytotoxic T cells homeostasis rate

    params.betaTH = 6.0e-1;  // Helper T cells proliferation rate
    params.betaTC = 3.9e-1;  // Cytotoxic T cells proliferation rate
    params.betaTR = 6.0e-2;  // Regulatory T cells proliferation rate

    params.kappaMA = 1.5e-2; // microglia decay rate 
    params.kappaCP = 6.0e-1; // pro-inflamatory cytokine decay rate                                  
    params.kappaCA = 4.0e-2; // anti-inflamatory cytokine decay rat
    params.kappaTH = 7.8e-3; // Helper T cells decay rate
    params.kappaTC = 5.0e-2; // Cytotoxic T cells decay rate
    params.kappaTR = 9.0e-2; // Regulatory T cells decay rate

    params.lambdaMA = 2.3e-1; // activation rate of microglia by basal microglia
    params.lambdaTH = 1.0e-2; // activation rate of Helper T cells by activated microglia

    params.rhoO = 6.5e-1;    // production rate of oligodendrocyte
    params.rhoCA = 4.4e-1;   // Helper T cells anti-inflamatory cytokine production rate
    params.rhoCP = 2.0e-1;   // Cytotoxic T cells pró-inflamatory cytokine production rate    

    params.gammaTC = 1.0e-5; // Cytotoxic T cells oligodendrocyte damage rate

    params.MOG = true;       // microglia activation threshold
    params.epsilon = 0.0;    // treatment efficacy

}

int main() { 
    ParametersInitializer21DaysModel();

    double dt = 0.01;       // TIME STEP (DAYS)
    double t_final = 30.0;  // FINAL TIME (DAYS)

    // INITIAL CONDITIONS
    //     x[6]       = {MB[0], MA[0], O[0], CP[0], CA[0], TH[0], TC[0], TR[0], MT[0]}
    double x[NUM_VAR] = {params.microglia, 0.0, 400.0, params.citoP, params.citoA, 0.0, 0.0, 0.0, params.microglia};

    string fileName = "dadosModelo.csv"; // OUTPUT FILE NAME

    // RUN SIMULATION FOR MODEL
    solveModel(x, dt, t_final, fileName);

    //runEpsilonSweep(dt, t_final);

    return 0;
}