#include "model.h"

using namespace std;

// This function initializes the parameters for the second 21 days model.
void ParametersInitializer21DaysModel() {
    params.microglia = 350.0;        // cells/mm²           // average microglia density                      
    params.microgliaAtivada = 20.0;  // cells/mm²           // average activated microglia density           
    params.oligod = 400.0;           // cells/mm²           // average oligodendrocyte density               
    params.citoP = 198.0;            // pg/ml               // average pro-inflamatory cytokine concentration
    params.citoA = 392.0;            // pg/ml               // average pro-inflamatory cytokine concentration
    params.tHelper = 3000.0;         // cells/mm²           // basal density of Helper T cells               
    params.tCytotoxic = 3400.0;      // cells/mm²           // basal density of Cytotoxic T cells            
    
    params.deltaMH = 1.9e-1;         //                    // homeostasis rate of homeostatic microglia
    params.lambda1MH = 1.0e-1;       //                    // 1st activation rate of homeostatic microglia 
    params.lambda2MH = 1.0e-1;       //                    // 2nd activation rate of homeostatic microglia 
    params.niMA = 1.0e-1;            //                    // anti-inflamatory cytokine inhibition rate of activated microglia
    params.miMA = 1.5e-2;            //                    // microglia decay rate 

    params.rho = 6.5e-1;             //                    // homeostasis rate of oligodendrocyte
    params.gammaMA = 7.3e-2;         //                    // pro-inflamatory cytokine-induced oligodendrocyte damage 
    params.gammaTC = 4.0e-3;         //                    // Cytotoxic T cells oligodendrocyte damage rate

    params.deltaCP = 1.0e-1;         //                    // homeostasis rate of pro-inflamatory cytokines
    params.betaCP = 0.0e-1;          //                    // pro-inflamatory cytokines production rate
    params.miCP = 8.8e-1;            //                    // pro-inflamatory cytokines decay rate

    params.deltaCA = 1.0e-1;         //                    // homeostasis rate of anti-inflamatory cytokines
    params.betaCA = 0.0e-1;          //                    // anti-inflamatory cytokines production rate
    params.miCA = 3.2e-1;            //                    // anti-inflamatory cytokines decay rate

    params.deltaTH = 5.0e-1;         //                    // Helper T cells homeostasis rate
    params.betaTH = 0.0e-1;          //                    // Helper T cells proliferation rate
    params.kappaTH = 6.0e-2;         //                    // Helper T cells decay rate
    
    params.deltaTC = 2.8e-1;         //                    // Cytotoxic T cells homeostasis rate
    params.betaTC = 1.0e-1;          //                    // Cytotoxic T cells proliferation rate
    params.kappaTC = 1.0e-1;         //                    // Cytotoxic T cells decay rate
    
    params.betaTR = 2.0e-1;          //                    // Regulatory T cells proliferation rate
    params.kappaTR = 2.0e-1;         //                    // Regulatory T cells decay rate

    params.MOG = true;      // microglia activation threshold
    params.epsilon = 0.0;   // treatment efficacy
}

int main() { 
    ParametersInitializer21DaysModel();

    double dt = 0.01;       // TIME STEP (DAYS)
    double t_final = 30.0;  // FINAL TIME (DAYS)

    // INITIAL CONDITIONS
             //     x[6]       = {MB[0], MA[0], O[0], CP[0], CA[0], TH[0], TC[0], TR[0], MT[0]}
    double x[NUM_VAR] = {params.microglia, params.microgliaAtivada, 400.0, params.citoP, params.citoA, 0.0, 0.0, 0.0, params.microglia+params.microgliaAtivada};

    string fileName = "dadosModelo.csv"; // OUTPUT FILE NAME

    // RUN SIMULATION FOR MODEL
    solveModel(x, dt, t_final, fileName);

    //runEpsilonSweep(dt, t_final);

    return 0;
}