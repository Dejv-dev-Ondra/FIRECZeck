#include "ficz_utilities.h"
#include "ficz_finance.h"
#include "lang_en.h"

int scanFinance(FINANCE * user){
    printf(WELCOME_MSG);
    printf(BUDGET_MSG);
    printf(INCOME_MSG);
    if (scanf("%d", &user->income)!=1 || user->income<0){
        return 0;
    }
    printf(COSTS_MSG);
    if (scanf("%d", &user->costs)!=1 || user->costs<0){
        return 0;
    }

    return 1;
}

int scanSaving(SAVINGS * user){
    printf(SAVINGS_MSG);
    printf(SURPLUS_PERCENTAGE_SAV_MSG);
    if ((scanf("%lf",&user->cashflow_percentage)!=1) || user->cashflow_percentage>100 || user->cashflow_percentage<0){
        return 0;
    }
    printf(SAV_INTEREST_RATE_MSG);
    if ((scanf("%lf", &user->interest_rate)!=1) || user->interest_rate>100 || user->interest_rate<0){
        return 0;
    }
    return 1;
}

int scanInvesting(INVESTMENTS * userinv, int cashflow){
    printf(INVESTMENTS_MSG);
    printf(MONTHLY_INVESTMENT_MSG);
    printf("There is %d $ left.\n", cashflow);
    if ((scanf("%d", &userinv->monthly_investment)!=1) || (userinv->monthly_investment>cashflow)){
        return 0;
    }
    printf(INVESTMENT_CAPITAL_MSG);
    if ((scanf("%d", &userinv->start_capital)!=1) || userinv->start_capital < 0){
        return 0;
    }
    printf(INVESTMENT_YIELD_MSG);
    if (scanf("%lf", &userinv->interest_return)!=1){
        return 0;
    }
    printf(INFLATION_MSG);
    if (scanf("%lf", &userinv->inflation)!=1){
        return 0;
    }
    printf(INVESTING_PERIOD_MSG);
    if ((scanf("%d", &userinv->investing_period)!=1)||userinv->investing_period<=0){
        return 0;
    }
    printf(TARGET_VALUE_MSG);
    if (scanf("%d", &userinv->target_value)!=1){
        return 0;
    }

    return 1;
}
int scanInvestingSimul(INVESTMENTSSIMUL * userinv, int cashflow){
    printf(INVESTMENTS_MSG);
    printf(MONTHLY_INVESTMENT_MSG);
    printf("There is %d $ left.\n", cashflow);
    if ((scanf("%d", &userinv->monthly_investment)!=1) || (userinv->monthly_investment>cashflow)){
        return 0;
    }
    printf(INVESTMENT_CAPITAL_MSG);
    if ((scanf("%d", &userinv->start_capital)!=1) || userinv->start_capital < 0){
        return 0;
    }
    printf(INFLATION_MSG);
    if (scanf("%lf", &userinv->inflation)!=1){
        return 0;
    }
    printf(INVESTING_PERIOD_MSG);
    if ((scanf("%d", &userinv->investing_period)!=1)||userinv->investing_period<=0){
        return 0;
    }
    printf(TARGET_VALUE_MSG);
    if (scanf("%d", &userinv->target_value)!=1){
        return 0;
    }

    return 1;
}
int convertYearstoMonths(int time){
    return 12*time;
}

double convertYearlyInterestRateToMonthly(double interest){
    return interest/1200;
}

void printInvestPrediction(INVESTOUTPUT * userout, int period){
    printf(PORTFOLIO_DEVELOPMENT_MSG);
    for (int i = 0; i<period; i++){
        printf("%d. month: %.2lf $\n", i+1, userout->portfolio[i]);
    }
}
void printInvestingPortfolioStats(INVESTOUTPUT * userout, INVESTMENTS * user, double cumul_infl)
{
    printf(STATS_MSG);
    
    printf("\nInvestments:\nInvested: %d $\nNominal value of portfolio: %.2lf $\n", userout->invested,userout->portfolio[user->investing_period-1]);
    printf("Real value of portfolio: %.2lf $\n", userout->portfolio_valuer);

    printf("Nominal profit: %.2lf $\n", userout->profit);
    printf("Real profit: %.2lf $\n", profitValueWithInflation(userout, user->investing_period, cumul_infl));

    printf("Investing target fullfilled from %.2lf %%\n", distanceFromInvestingTarget(userout, user));
    int target_month;
    if ((target_month = findTargetMonth(userout, user))!=0){
        printf("Reached for %d years and %d months\n", target_month/12, target_month%12);
    }
    
}
void printInvestingPortfolioStatsSimul(INVESTOUTPUT * userout, INVESTMENTSSIMUL * user, double cumul_infl)
{
    printf(STATS_MSG);
    
    printf("\nInvestments:\nInvested: %d $\nNominal value of portfolio: %.2lf $\n", userout->invested,userout->portfolio[user->investing_period-1]);
    printf("Real value of portfolio: %.2lf $\n", userout->portfolio_valuer);

    printf("Nominal profit: %.2lf $\n", userout->profit);
    printf("Real profit: %.2lf $\n", profitValueWithInflation(userout, user->investing_period, cumul_infl));

    printf("Investing target fullfilled from %.2lf %%\n", distanceFromInvestingTargetSimul(userout, user));
    int target_month;
    if ((target_month = findTargetMonthSimul(userout, user))!=0){
        printf("Reached for %d years and %d months\n", target_month/12, target_month%12);
    }
    
}
void printCurrentStateofSavings(SAVINGS * usersav, INVESTMENTS * user){
    printf("\nSavings:\nDuring the time of investing you have saved %.2lf $.\n", usersav->savings_portfolio[user->investing_period-1]);
    double fullfillment = distanceFromSavingsTarget(usersav, user->investing_period);
    printf("This represents %.2lf%% fullfillment of savings target in the amount of six times monthly expenses, which means in your case %d $.\n", fullfillment, usersav->savings_target);
    if (fullfillment >= 100){
        int time = timeOfReserves(usersav, user->investing_period);
        printf("On these expenses you would have a 6 month reserve for %d years and %d months.\n",time/12, time%12);
    }
}
void printCurrentStateofSavingsSimul(SAVINGS * usersav, INVESTMENTSSIMUL * user){
    printf("\nSavings:\nDuring the time of investing you have saved %.2lf $.\n", usersav->savings_portfolio[user->investing_period-1]);
    double fullfillment = distanceFromSavingsTarget(usersav, user->investing_period);
    printf("This represents %.2lf%% fullfillment of savings target in the amount of six times monthly expenses, which means in your case %d $.\n", fullfillment, usersav->savings_target);
    if (fullfillment >= 100){
        int time = timeOfReserves(usersav, user->investing_period);
        printf("On these expenses you would have a 6 month reserve for %d years and %d months.\n",time/12, time%12);
    }
}
void freePortfolioMemory(INVESTOUTPUT * user, SAVINGS * usersav){
    free(user->portfolio);
    free(usersav->savings_portfolio);
}

int convertMothsToYears(int time){
    return time/12;
}

void financialIndependence(INVESTMENTS * userinv,INVESTOUTPUT * userinvout, FINANCE * userfin){
    double four_percent = fourPercentPortfolio(userinvout, userinv->investing_period);
    printf("\nIf we applied in our portfolio the rule of 4%%, we would have on regular expenses in amount of %.2lf $.\n", four_percent);
    if (four_percent >= userfin->costs){
        printf("In this case you will be financially independent and be able to pay your own expenses from investing portfolio.\n");
        int month = timeOfFIRE(userinvout, userinv->investing_period, userfin);
        printf("You reach this state for %d years and %d months.\n", convertMothsToYears(month), month%12);
    }
    else{
        printf("In this case you can pay thanks to your portfolio %.2lf %% of your regular expenses.\n", (four_percent/userfin->costs)*100);
    }
}
void financialIndependenceSimul(INVESTMENTSSIMUL * userinv,INVESTOUTPUT * userinvout, FINANCE * userfin){
    double four_percent = fourPercentPortfolio(userinvout, userinv->investing_period);
    printf("\nIf we applied in our portfolio the rule of 4%%, we would have on regular expenses in amount of %.2lf $.\n", four_percent);
    if (four_percent >= userfin->costs){
        printf("In this case you will be financially independent and be able to pay your own expenses from investing portfolio.\n");
        int month = timeOfFIRE(userinvout, userinv->investing_period, userfin);
        printf("You reach this state for %d years and %d months.\n", convertMothsToYears(month), month%12);
    }
    else{
        printf("In this case you can pay thanks to your portfolio %.2lf %% of your regular expenses.\n", (four_percent/userfin->costs)*100);
    }
}





