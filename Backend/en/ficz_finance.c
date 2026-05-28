#include "ficz_finance.h"
#include <math.h>

int countCashflow(FINANCE * user){
    return user->income - user->costs;
}
int countInvested(INVESTMENTS * user){
    return (user->monthly_investment*user->investing_period)+user->start_capital;
}
int countInvestedSimul(INVESTMENTSSIMUL * user){
    return (user->monthly_investment*user->investing_period)+user->start_capital;
}
double countSavingsMonthly(SAVINGS * user, int cashflow){
    double percent = user->cashflow_percentage/100;
    return cashflow*percent;
}
double * predictInvestingPortfolio(INVESTOUTPUT * userout, INVESTMENTS * user){
    userout->portfolio[0] = (user->monthly_investment+user->start_capital)*(1+user->interest_return);
    for (int i = 1; i < user->investing_period; i++){
        userout->portfolio[i] = (userout->portfolio[i-1]+user->monthly_investment)*(1+user->interest_return);
    }
    return userout->portfolio;
}
double countProfit(INVESTOUTPUT * userout, int period){
    return userout->portfolio[period-1]-userout->invested;
}
double countCumulatedInflation(INVESTMENTS * user){
    return pow((1+(user->inflation/1200)),user->investing_period)-1;
}
double countCumulatedInflationSimul(INVESTMENTSSIMUL * user){
    return pow((1+(user->inflation/1200)),user->investing_period)-1;
}
double portfolioValueWithInflation(INVESTOUTPUT * userout, int period, double cumul_infl){
    return userout->portfolio[period-1]-(userout->portfolio[period-1]*cumul_infl);
}
double profitValueWithInflation(INVESTOUTPUT * userout, int period, double cumul_infl){
    return userout->profit-(userout->profit*cumul_infl);
}
double * predictSavings(SAVINGS * usersav, int time){
    usersav->savings_portfolio[0] = (usersav->monthly_saving)*(1+usersav->interest_rate);
    for (int i = 1; i < time; i++){
        usersav->savings_portfolio[i] = (usersav->savings_portfolio[i-1]+usersav->monthly_saving)*(1+usersav->interest_rate);
    }
    return usersav->savings_portfolio;
}
double distanceFromSavingsTarget(SAVINGS * usersav, int time){
    return 100*usersav->savings_portfolio[time-1]/usersav->savings_target;
}
double distanceFromInvestingTarget(INVESTOUTPUT * userinvout, INVESTMENTS * user){
    return 100*userinvout->portfolio[user->investing_period-1]/user->target_value;
}
double distanceFromInvestingTargetSimul(INVESTOUTPUT * userinvout, INVESTMENTSSIMUL * user){
    return 100*userinvout->portfolio[user->investing_period-1]/user->target_value;
}
int findTargetMonth(INVESTOUTPUT * userinvout, INVESTMENTS * user){
    for (int i = 0; i<user->investing_period; i++){
        if (userinvout->portfolio[i]>=user->target_value){
            return i+1;
        }
    }
    return 0;
}
int findTargetMonthSimul(INVESTOUTPUT * userinvout, INVESTMENTSSIMUL * user){
    for (int i = 0; i<user->investing_period; i++){
        if (userinvout->portfolio[i]>=user->target_value){
            return i+1;
        }
    }
    return 0;
}
double fourPercentPortfolio(INVESTOUTPUT * userinvout, int time){
    return (userinvout->portfolio[time-1]*0.04)/12;
}
int timeOfFIRE(INVESTOUTPUT * userinvout, int time, FINANCE * userfin){
    double cur_portfolio = 0;
    int i = 0; 
    for (;i<time;i++){
        if (((cur_portfolio = (userinvout->portfolio[i]*0.04)/12)>=userfin->costs))
        break;
    }
    return i+1;
}
int timeOfReserves(SAVINGS * usersaving, int time){
    int i = 0; 
    for (;i<time;i++){
        if (usersaving->savings_portfolio[i]>=usersaving->savings_target)
        break;
    }
    return i+1;
}








