#ifndef SIMUL_H
#define SIMUL_H
#include "ficz_finance.h"

typedef struct scenarios{
double return_value;
char * name;
}SCENARIOS;

void printPredictionofInvestingPortfolioScenarios(INVESTOUTPUT * userinvout, INVESTMENTSSIMUL * usersimul, FINANCE * userfin);

#endif