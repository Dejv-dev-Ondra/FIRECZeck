#include "ficz_utilities.h"
#include "ficz_finance.h"
#include "lang_cz.h"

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
    printf("Je při tom k dispozici %d CZK.\n", cashflow);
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
    printf("Je při tom k dispozici %d CZK.\n", cashflow);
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
        printf("%d. měsíc: %.2lf CZK\n", i+1, userout->portfolio[i]);
    }
}
void printInvestingPortfolioStats(INVESTOUTPUT * userout, INVESTMENTS * user, double cumul_infl)
{
    printf(STATS_MSG);
    
    printf("\nInvestice:\nInvestováno: %d CZK\nNominální hodnota portfolia: %.2lf CZK\n", userout->invested,userout->portfolio[user->investing_period-1]);
    printf("Reálná hodnota portfolia: %.2lf CZK\n", userout->portfolio_valuer);

    printf("Nominální zisk: %.2lf CZK\n", userout->profit);
    printf("Reálný zisk: %.2lf CZK\n", profitValueWithInflation(userout, user->investing_period, cumul_infl));

    printf("Investiční cíl naplněn z %.2lf %%\n", distanceFromInvestingTarget(userout, user));
    int target_month;
    if ((target_month = findTargetMonth(userout, user))!=0){
        printf("Dosažen za %d let a %d měsíců\n", target_month/12, target_month%12);
    }
    
}
void printInvestingPortfolioStatsSimul(INVESTOUTPUT * userout, INVESTMENTSSIMUL * user, double cumul_infl)
{
    printf("\nStatistiky:\n");
    
    printf("\nInvestice:\nInvestováno: %d CZK\nNominální hodnota portfolia: %.2lf CZK\n", userout->invested,userout->portfolio[user->investing_period-1]);
    printf("Reálná hodnota portfolia: %.2lf CZK\n", userout->portfolio_valuer);

    printf("Nominální zisk: %.2lf CZK\n", userout->profit);
    printf("Reálný zisk: %.2lf CZK\n", profitValueWithInflation(userout, user->investing_period, cumul_infl));

    printf("Investiční cíl naplněn z %.2lf %%\n", distanceFromInvestingTargetSimul(userout, user));
    int target_month;
    if ((target_month = findTargetMonthSimul(userout, user))!=0){
        printf("Dosažen za %d let a %d měsíců\n", target_month/12, target_month%12);
    }
    
}
void printCurrentStateofSavings(SAVINGS * usersav, INVESTMENTS * user){
    printf("\nSpoření:\nZa uběhlou dobu investování byste našetřili %.2lf CZK.\n", usersav->savings_portfolio[user->investing_period-1]);
    double fullfillment = distanceFromSavingsTarget(usersav, user->investing_period);
    printf("To představuje %.2lf%% naplnění spořicího cíle ve výši šestinásobku měsíčních výdajů, což je ve Vašem případě %d CZK.\n", fullfillment, usersav->savings_target);
    if (fullfillment >= 100){
        int time = timeOfReserves(usersav, user->investing_period);
        printf("Na takovéto výdaje byste měli 6měsíční rezervu za %d let a %d měsíců.\n",time/12, time%12);
    }
}
void printCurrentStateofSavingsSimul(SAVINGS * usersav, INVESTMENTSSIMUL * user){
    printf("\nSpoření:\nZa uběhlou dobu investování byste našetřili %.2lf CZK.\n", usersav->savings_portfolio[user->investing_period-1]);
    double fullfillment = distanceFromSavingsTarget(usersav, user->investing_period);
    printf("To představuje %.2lf%% naplnění spořicího cíle ve výši šestinásobku měsíčních výdajů, což je ve Vašem případě %d CZK.\n", fullfillment, usersav->savings_target);
    if (fullfillment >= 100){
        int time = timeOfReserves(usersav, user->investing_period);
        printf("Na takovéto výdaje byste měli 6měsíční rezervu za %d let a %d měsíců.\n",time/12, time%12);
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
    printf("\nPokud bychom u investičního portfolia aplikovali pravidlo 4%%, budete poté mít na pravidelné výdaje ve výši %.2lf CZK.\n", four_percent);
    if (four_percent >= userfin->costs){
        printf("V takovém případě budete finančně nezávislí a budete moci platit své výdaje z investičního portfolia.\n");
        int month = timeOfFIRE(userinvout, userinv->investing_period, userfin);
        printf("Tohoto stavu dosáhnete za %d let a %d měsíců.\n", convertMothsToYears(month), month%12);
    }
    else{
        printf("V takovém případě budete moci pomocí portfolia platit %.2lf %% Vašich pravidelných výdajů.\n", (four_percent/userfin->costs)*100);
    }
}
void financialIndependenceSimul(INVESTMENTSSIMUL * userinv,INVESTOUTPUT * userinvout, FINANCE * userfin){
    double four_percent = fourPercentPortfolio(userinvout, userinv->investing_period);
    printf("\nPokud bychom u investičního portfolia aplikovali pravidlo 4%%, budete poté mít na pravidelné výdaje ve výši %.2lf CZK.\n", four_percent);
    if (four_percent >= userfin->costs){
        printf("V takovém případě budete finančně nezávislí a budete moci platit své výdaje z investičního portfolia.\n");
        int month = timeOfFIRE(userinvout, userinv->investing_period, userfin);
        printf("Tohoto stavu dosáhnete za %d let a %d měsíců.\n", convertMothsToYears(month), month%12);
    }
    else{
        printf("V takovém případě budete moci pomocí portfolia platit %.2lf %% Vašich pravidelných výdajů.\n", (four_percent/userfin->costs)*100);
    }
}





