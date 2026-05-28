#ifndef UTILS_H
#define UTILS_H
#include <stdlib.h>
#include <stdio.h>

typedef struct finance{
    int income;
    int costs;
}FINANCE;

typedef struct savings{
    double cashflow_percentage;
    double monthly_saving;
    double interest_rate;
    double * savings_portfolio;
    int savings_target;
}SAVINGS;

typedef struct investments{
    int monthly_investment;
    int start_capital;
    double interest_return;
    double inflation;
    int investing_period;
    int target_value;
}INVESTMENTS;

typedef struct investmentsSimul{
    int monthly_investment;
    int start_capital;
    double inflation;
    int investing_period;
    int target_value;
}INVESTMENTSSIMUL;

typedef struct invest_output{
    double * portfolio;
    double portfolio_valuer;
    int target_value_date;
    int invested;
    double profit;
}INVESTOUTPUT;

int scanFinance(FINANCE * user);
int scanSaving(SAVINGS * user);
int scanInvesting(INVESTMENTS * user, int cashflow);
int convertYearstoMonths(int time);
double convertYearlyInterestRateToMonthly(double interest);
void printInvestPrediction(INVESTOUTPUT * userout, int period);
void printInvestingPortfolioStats(INVESTOUTPUT * userout, INVESTMENTS * user, double cumul_infl);
void printInvestingPortfolioStatsSimul(INVESTOUTPUT * userout, INVESTMENTSSIMUL * user, double cumul_infl);
void financialIndependence(INVESTMENTS * userinv,INVESTOUTPUT * userinvout, FINANCE * userfin);
void financialIndependenceSimul(INVESTMENTSSIMUL * userinv,INVESTOUTPUT * userinvout, FINANCE * userfin);
void printCurrentStateofSavings(SAVINGS * usersav, INVESTMENTS * user);
void printCurrentStateofSavingsSimul(SAVINGS * usersav, INVESTMENTSSIMUL * user);
void freePortfolioMemory(INVESTOUTPUT * user, SAVINGS * usersav);
int convertMothsToYears(int time);
int scanInvestingSimul(INVESTMENTSSIMUL * userinv, int cashflow);

#endif