#ifndef FINANCE_H
#define FINANCE_H
#include "ficz_utilities.h"

int countCashflow(FINANCE * user);
int countInvested(INVESTMENTS * user);
double countSavingsMonthly(SAVINGS * user, int cashflow);
double * predictInvestingPortfolio(INVESTOUTPUT * userout, INVESTMENTS * user);
double * predictSavings(SAVINGS * usersav, int time);
int countInvestedAmount(int period, INVESTMENTS * user);
double countProfit(INVESTOUTPUT * userout, int period);
double countCumulatedInflation(INVESTMENTS * user);
double countCumulatedInflationSimul(INVESTMENTSSIMUL * user);
double portfolioValueWithInflation(INVESTOUTPUT * userout, int period, double cumul_infl);
double profitValueWithInflation(INVESTOUTPUT * userout, int period, double cumul_infl);
double distanceFromSavingsTarget(SAVINGS * usersav, int time);
double distanceFromInvestingTarget(INVESTOUTPUT * userinvout, INVESTMENTS * user);
int findTargetMonth(INVESTOUTPUT * userinvout, INVESTMENTS * user);
int findTargetMonthSimul(INVESTOUTPUT * userinvout, INVESTMENTSSIMUL * user);
double fourPercentPortfolio(INVESTOUTPUT * userinvout, int time);
int timeOfFIRE(INVESTOUTPUT * userinvout, int time, FINANCE * userfin);
int timeOfReserves(SAVINGS * usersaving, int time);
double distanceFromInvestingTargetSimul(INVESTOUTPUT * userinvout, INVESTMENTSSIMUL * user);
int countInvestedSimul(INVESTMENTSSIMUL * user);
#endif