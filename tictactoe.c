#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Board Function

char **createBoard(int n) {
	char **board = (char **)malloc(n * sizeof(char *));
	for (int i = 0; i < n; i++) {
		board[i] = (char *)malloc(n * sizeof(char));
		for (int j = 0;j < n; j++) {
			board[i][j] = ' ';
		}
	}
	return board;
}

void freeBoard(char **board, int n) {
	for (int i = 0; i < n; i++) free(board[i]);
	free(board);
}

void displayBoard(char **board, int n) {

	// Print column Headers

	 printf("  ");
	for (int j = 0; j < n; j++) {
		printf(" %d ", j);
	}

	printf("\n");

	// Print top border 
	
	printf("  ");
		for (int j; j < n; j++) {
			printf("----");
		}
		printf("\n");

		// Print Rows 
		
		for(int i = 0; i < n; i++) {
			printf("%d |",i);
			for (int j = 0; j < n; j++) {
				printf(" %c |",board[i][j]);
			}
			printf("\n");

			// Row Separator

			printf("  ");
			for (int j = 0; j < n; j++) {
				printf("----");
			}
			printf("\n");
		}
}
