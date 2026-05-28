CC = gcc
CFLAGS = -Wall -pedantic

czech:
	$(CC) $(CFLAGS) Backend/cz/ficz_main.c Backend/cz/ficz_utilities.c Backend/cz/ficz_finance.c Backend/cz/ficz_simulation.c -lm -o fireczeck_cz

english:
	$(CC) $(CFLAGS) Backend/en/ficz_main.c Backend/en/ficz_utilities.c Backend/en/ficz_finance.c Backend/en/ficz_simulation.c -lm -o fireczeck_en

clean:
	rm -f fireczeck_cz fireczeck_en
