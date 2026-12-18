#include "model.h"

using namespace std;

// This function initializes the parameters for the second 21 days model.
void ParametersInitializer21DaysModel() {
    
    // basal densities and concentrations
    params.microglia = 350.0;        // cells/mm²          // average microglia density                      
    params.microgliaAtivada = 20.0;  // cells/mm²          // average activated microglia density           
    params.oligod = 400.0;           // cells/mm²          // average oligodendrocyte density               
    params.citoP = 198.0;            // pg/ml              // average pro-inflamatory cytokine concentration
    params.citoA = 392.0;            // pg/ml              // average pro-inflamatory cytokine concentration
    params.tHelper = 5.0;         // cells/mm²          // basal density of Helper T cells               
    params.tCytotoxic = 5.0;      // cells/mm²          // basal density of Cytotoxic T cells            
    
    // microglias equation parameters
    params.deltaMH = 2.0e-2;         //                    // homeostasis rate of homeostatic microglia
    params.lambda1MH = 8.0e-1;       //                    // 1st activation rate of homeostatic microglia 
    params.lambda2MH = 4.0e-3;       //                    // 2nd activation rate of homeostatic microglia 
    params.niMA = 1.0e-2;            //                    // anti-inflamatory cytokine inhibition rate of activated microglia
    params.miMA = 2.0e-2;            //                    // microglia decay rate 

    // oligodendrocyte equation parameters
    params.rho = 6.0e-1;             //                    // homeostasis rate of oligodendrocyte
    params.gammaMA = 7.3e-2;         //                    // pro-inflamatory cytokine-induced oligodendrocyte damage 
    params.gammaTC = 9.0e-2;         //                    // Cytotoxic T cells oligodendrocyte damage rate
    
    // pro-inflamatory cytokines equation parameters
    params.deltaCP = 3.0e-1;         //                    // homeostasis rate of pro-inflamatory cytokines
    params.betaCP = 7.0e-1;          //                    // pro-inflamatory cytokines production rate
    params.miCP = 4.0e-1;            //                    // pro-inflamatory cytokines decay rate

    // anti-inflamatory cytokines equation parameters
    params.deltaCA = 4.0e-1;         //                    // homeostasis rate of anti-inflamatory cytokines
    params.beta1CA = 6.0e-1;          //                    // anti-inflamatory cytokines production rate
    params.beta2CA = 30.0e-1;          //                    // anti-inflamatory cytokines production rate
    params.miCA = 8.0e-2;            //                    // anti-inflamatory cytokines decay rate

    // T-helper lymphocytes equation parameters
    params.deltaTH = 1.0e-3;         //                    // Helper T cells homeostasis rate
    params.betaTH = 6.0e-1;          //                    // Helper T cells proliferation rate
    params.kappaTH = 3.0e-3;         //                    // Helper T cells decay rate
    params.alphaTH = 1.0e-2;         //                    // Helper T cells apoptosis rate

    // T-cytotoxic lymphocytes equation parameters
    params.deltaTC = 1.0e-2;         //                    // Cytotoxic T cells homeostasis rate
    params.betaTC = 6.0e-1;          //                    // Cytotoxic T cells proliferation rate
    params.kappaTC = 4.0e-2;         //                    // Cytotoxic T cells decay rate
    params.alphaTC = 1.0e-2;         //                    // Cytotoxic T cells apoptosis rate
    
    // T-reg lymphocytes equation parameters
    params.beta1TR = 1.0e-2;         //                    // Regulatory T cells proliferation rate due to T cells increment
    params.beta2TR = 6.0e-2;         //                    // Regulatory T cells proliferation rate due to pro-inflamatory cytokines increment
    params.alphaTR = 7.0e-1;         //                    // Regulatory T cells apoptosis rate

    params.MOG = true;      // microglia activation threshold
    params.epsilon = 0.0;   // treatment efficacy
}

int main() { 
    ParametersInitializer21DaysModel();

    double dt = 0.01;       // TIME STEP (DAYS)
    double t_final = 300.0;  // FINAL TIME (DAYS)

    // INITIAL CONDITIONS
             //     x[6]       = {MB[0], MA[0], O[0], CP[0], CA[0], TH[0], TC[0], TR[0], MT[0]}
    double x[NUM_VAR] = {params.microglia, params.microgliaAtivada, 400.0, params.citoP, params.citoA, 5.0, 5.0, 5.0, (params.microglia)+(params.microgliaAtivada)};

    string fileName = "dadosModelo.csv"; // OUTPUT FILE NAME

    // RUN SIMULATION FOR MODEL
    solveModel(x, dt, t_final, fileName);

    //runEpsilonSweep(dt, t_final);

    return 0;
}