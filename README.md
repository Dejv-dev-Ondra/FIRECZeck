🇬🇧 English | [🇨🇿 Čeština](README_CZ.md)

<p align="center">
	<img src="assets/banner.png">
</p>

<h1 align="center">FIRECZeck</h1>

FIRECZeck is an open-source simulator written in C that helps users estimate
portfolio growth, financial independence progress and long-term investment and saving outcomes.

It was created as a lightweight and transparent alternative to complex financial calculators.
The goal is to provide a powerful and flexible financial simulation engine focused on portfolio growth, inflation adjustment and FIRE planning including building of financial reserves, which will power the future web interface of this project.

## Features

- portfolio growth simulation
- inflation adjustment
- cashflow validation
- FIRE detection using the 4% rule
- optimistic / realistic / pessimistic scenarios

## Planned Features

- web interface
- historical market data support
- Monte Carlo simulations
- portfolio allocation models
- export to CSV / PDF

## Screenshots

### Czech CLI version

<p align="center">
	<img src="docs/screenshots/cz/CZ_INPUT_0.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/cz/CZ_OUTPUT_0.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/cz/CZ_INPUT_1.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/cz/CZ_OUTPUT_1_OPTIMISTIC.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/cz/CZ_OUTPUT_1_AVERAGE.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/cz/CZ_OUTPUT_1_PESIMISTIC.png" width="900">
</p>

### English CLI version

<p align="center">
	<img src="docs/screenshots/en/EN_INPUT_0.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/en/EN_OUTPUT_0.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/en/EN_INPUT_1.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/en/EN_OUTPUT_1_OPTIMISTIC.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/en/EN_OUTPUT_1_AVERAGE.png" width="900">
</p>
<p align="center">
	<img src="docs/screenshots/en/EN_OUTPUT_1_PESIMISTIC.png" width="900">
</p>

## Build instructions

After cloning the repository, you can build the program in either English or Czech version.
If you want to make the first version, then move on your command line to directory of the repo and type command make english.
In the second case you do the same steps but you type command make czech.

In case you want to remove your built program, then type command make clean and the program will be deleted from the local directory.

## Usage

1.) Launch the program.
2.) Type your income and expenses.
3.) Choose a percentage of your budget surplus redirected to saving. 
4.) Configure your interest rate on savings account.
5.) Decide whether you want a development of investing portfolio with configured valuation (by typing 0) or simulated one dependent on scenarios (by typing 1).
6.) Type your regular monthly investment.
7.) Set your starting investing capital.
8.) Select your annual return if you choose investing portfolio with configured valuation.
9.) Type inflation rate.
10.) Select the investing period.
11.) Type your targeted value of investments.
12.) Run the simulation.
13.) Review portfolio statistics, FIRE progress and state of financial reserves.

## Simulation logic

The simulator compounds portfolio growth monthly and adjusts overall results for inflation to estimate both total nominal and real portfolio value.
Besides that, the simulator compounds savings that grow over the investment period, and their overall statistics are displayed below the investment results.

## Tech Stack

- C
- HTML/CSS
- Git

## License

FIRECZeck
Copyright (C) 2026 David Ondrišík

Licensed under the GNU GPLv3 License.
See the LICENSE file for details.

