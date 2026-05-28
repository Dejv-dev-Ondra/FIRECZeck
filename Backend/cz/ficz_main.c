#include <stdio.h>
#include "ficz_utilities.h"
#include "ficz_finance.h"
#include "ficz_simulation.h"
#include "lang_cz.h"

int main(){
    FINANCE userfin;
    SAVINGS usersave;
    INVESTMENTS userinvest;
    INVESTOUTPUT userinvout;
    int cashflow;

    if (!scanFinance(&userfin)){
        printf(INCORRECT_INPUT_MSG);
        return 1;
    }
    if ((cashflow = countCashflow(&userfin))<=0){
        printf(NO_CASHFLOW_MSG);
        return 2;
    }

    usersave.savings_target = 6*userfin.costs;

    if (!scanSaving(&usersave)){
        printf(INCORRECT_INPUT_MSG);
        return 1;
    }
    
    usersave.monthly_saving = countSavingsMonthly(&usersave, cashflow);
    cashflow -= usersave.monthly_saving;

    if (cashflow == 0){
        printf(FULLY_USED_SURPLUS_MSG);
        return 3;
    }
    printf(SIMULATION_OR_OWN_VALUATOIN_MSG);
    int answer;
    if (scanf("%d", &answer)!=1 || (answer<0 || answer>1)){
        printf(INCORRECT_INPUT_MSG);
        return 1;
    }
    if (!answer){
        if (!scanInvesting(&userinvest, cashflow)){
        printf(INCORRECT_INPUT_MSG);
        return 1;
        }
        userinvest.investing_period = convertYearstoMonths(userinvest.investing_period);
        userinvest.interest_return = convertYearlyInterestRateToMonthly(userinvest.interest_return);
        
        userinvout.portfolio = (double*)malloc(sizeof(double)*userinvest.investing_period);
        usersave.savings_portfolio = (double*)malloc(sizeof(double)*userinvest.investing_period);

        predictInvestingPortfolio(&userinvout, &userinvest);
        printInvestPrediction(&userinvout, userinvest.investing_period);

        userinvout.invested = countInvested(&userinvest);
        userinvout.profit = countProfit(&userinvout, userinvest.investing_period);

        double cumul_inflation = countCumulatedInflation(&userinvest);
        userinvout.portfolio_valuer = portfolioValueWithInflation(&userinvout, userinvest.investing_period,cumul_inflation);
        printInvestingPortfolioStats(&userinvout, &userinvest, cumul_inflation);
        financialIndependence(&userinvest,&userinvout, &userfin);
        usersave.interest_rate = convertYearlyInterestRateToMonthly(usersave.interest_rate);
        predictSavings(&usersave, userinvest.investing_period);
        printCurrentStateofSavings(&usersave, &userinvest);

    }
    else{
        INVESTMENTSSIMUL userinvsimul;
        if (!scanInvestingSimul(&userinvsimul, cashflow)){
        printf(INCORRECT_INPUT_MSG);
        return 1;
        }
        userinvsimul.investing_period = convertYearstoMonths(userinvsimul.investing_period);
        
        userinvout.portfolio = (double*)malloc(sizeof(double)*userinvsimul.investing_period);
        usersave.savings_portfolio = (double*)malloc(sizeof(double)*userinvsimul.investing_period);
        usersave.interest_rate = convertYearlyInterestRateToMonthly(usersave.interest_rate);
        printPredictionofInvestingPortfolioScenarios(&userinvout, &userinvsimul, &userfin);
        predictSavings(&usersave, userinvsimul.investing_period);
        printCurrentStateofSavingsSimul(&usersave, &userinvsimul);

    }

    freePortfolioMemory(&userinvout, &usersave);
    return 0;
}