#include "ficz_simulation.h"

void printPredictionofInvestingPortfolioScenarios(INVESTOUTPUT * userout, INVESTMENTSSIMUL * user, FINANCE * userfin){
    double cumul_inflation = countCumulatedInflationSimul(user);
    userout->invested = countInvestedSimul(user);
    SCENARIOS scenario[] = {{0.085,"Optimistický"},{0.06, "Průměrný"},{0.02, "Pesimistický"}};
    printf("\n");
    for (int j = 0; j<3 ;j++){
        userout->portfolio[0] = (user->monthly_investment+user->start_capital)*(1+(scenario[j].return_value/12));
        for (int i = 1; i < user->investing_period; i++){
            userout->portfolio[i] = (userout->portfolio[i-1]+user->monthly_investment)*(1+(scenario[j].return_value/12));
        }
        printf("Scénář: %s\n", scenario[j].name);
        for (int i = 0; i < user->investing_period; i++){
            printf("%d. měsíc: %.2lf CZK\n", i+1, userout->portfolio[i]);
        }
        printf("\n");
        userout->portfolio_valuer = portfolioValueWithInflation(userout, user->investing_period, cumul_inflation); 
        userout->profit = countProfit(userout, user->investing_period);
        printInvestingPortfolioStatsSimul(userout, user,cumul_inflation);
        financialIndependenceSimul(user,userout, userfin);
    }
}