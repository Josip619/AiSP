//Napisati program koji iz datoteke čita postfiks izraz i zatim korištenjem stoga računa rezultat.Stog
//je potrebno realizirati preko vezane liste.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct Stog* pozicija;
typedef struct Stog {
	int broj;
	pozicija next;
}stog;

typedef struct Stog2* pozicija2;
typedef struct Stog2 {
	char znak;
	pozicija2 next;
}stog2;

int push(pozicija p, int x) {
	pozicija q;
	q = (pozicija)malloc(sizeof(stog));
	if (q == NULL) {
		printf("Greska pri alokaciji memorije!\n");
		return -1;
	}
	q->broj = x;
	q->next = p->next;
	p->next = q;
	return 0;
}

int pop(pozicija p) {
	pozicija temp;
	int x;
	if (p->next == NULL) {
		printf("Stog je prazan!\n");
		return -1;
	}
	else {
		temp = p->next;
		x = temp->broj;
		p->next = temp->next;
		free(temp);
	}
	return x;
}

int push2(pozicija2 p, char x) {
	pozicija2 q;
	q = (pozicija2)malloc(sizeof(stog2));
	if (q == NULL) {
		printf("Greska pri alokaciji memorije!\n");
		return -1;
	}
	q->znak = x;
	q->next = p->next;
	p->next = q;
	return 0;
}

int pop2(pozicija2 p) {
	pozicija2 temp;
	char x;
	if (p->next == NULL) {
		printf("Stog je prazan!\n");
		return -1;
	}
	else {
		temp = p->next;
		x = temp->znak;
		p->next = temp->next;
		free(temp);
	}
	return x;
}

int main() {
	stog head;
	head.next = NULL;
	stog2 head2;
	head2.next = NULL;
	FILE* fp1;
	fp1 = fopen("infiks.txt", "r");
	if (fp1 == NULL) {
		printf("Greska pri otvaranju datoteke!\n");
		return -1;
	}
	FILE* fp;
	char c;
	fp = fopen("postfiks.txt", "w");
	if (fp == NULL) {
		printf("Greska pri otvaranju datoteke!\n");
		return -1;
	}
	while (fscanf(fp1, " %c", &c) == 1) {
		if (isdigit(c)) {
			fprintf(fp, "%c", c);
			while (fscanf(fp1, "%c", &c) == 1 && isdigit(c)) {
				fprintf(fp, "%c", c);
			}
			fprintf(fp, " ");
		}
		else if (c == '(') {
			push2(&head2, c);
		}
		else if (c == ')') {
			while (head2.next != NULL && head2.next->znak != '(') {
				fprintf(fp, "%c ", pop2(&head2));
			}
			if (head2.next != NULL) {
				pop2(&head2);
			}
		}
		else {
			switch (c) {
			case '+':
			case '-':
				while (head2.next != NULL && head2.next->znak != '(') {
					fprintf(fp, "%c ", pop2(&head2));
				}
				push2(&head2, c);
				break;
			case '*':
			case '/':
				while (head2.next != NULL && (head2.next->znak == '*' || head2.next->znak == '/')) {
					fprintf(fp, "%c ", pop2(&head2));
				}
				push2(&head2, c);
				break;
			}
		}
	}
	while (head2.next != NULL) {
		fprintf(fp, "%c ", pop2(&head2));
	}
	fclose(fp1);
	fclose(fp);
	fp = fopen("postfiks.txt", "r");
	if (fp == NULL) {
		printf("Greska pri otvaranju datoteke!\n");
		return -1;
	}
	int a, b, x, rezultat;
	while (fscanf(fp, " %c", &c) == 1) {
		if (isdigit(c) || c == '-') {
			int predznak = 1;
			if (c == '-') {
				if (fscanf(fp, "%c", &c) != 1) {
					b = pop(&head);
					a = pop(&head);
					push(&head, a - b);
					break;
				}

				if (c == ' ' || c == '\n' || c == '\t') {
					b = pop(&head);
					a = pop(&head);
					push(&head, a - b);
					continue;
				}
				else {
					predznak = -1;
				}
			}
			x = c - '0';
			while (fscanf(fp, "%c", &c) == 1 && isdigit(c)) {
				x = x * 10 + (c - '0');
			}
			x = x * predznak;
			push(&head, x);
		}
		else if (c == '+' || c == '*' || c == '/') {
			b = pop(&head);
			a = pop(&head);
			switch (c) {
			case '+':
				rezultat = a + b;
				break;
			case '*':
				rezultat = a * b;
				break;
			case '/':
				if (b == 0) {
					printf("Dijeljenje s nulom!\n");
					fclose(fp);
					return -1;
				}
				rezultat = a / b;
				break;
			}
			push(&head, rezultat);
		}
	}
	if (head.next != NULL && head.next->next == NULL)
		printf("Rezultat postfiks izraza je: %d\n", pop(&head));
	else
		printf("Neispravan postfiks izraz!\n");
	fclose(fp);
	while (head.next != NULL) {
		pop(&head);
	}
	return 0;
}
