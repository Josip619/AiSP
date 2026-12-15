//Napisati program koji pomo�u vezanih listi simulira rad :
//a) cirkularnog stoga(maksimalni broj elemenata na stogu definira korisnik kad se program
//pokrene),
//b) reda s prioritetom(prioritet mo�e biti od 1 - 5 i generira se slu�ajno, a ve�i broj zna�i i ve�i
//prioritet).

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <string.h>

typedef struct Stog* pozicija;
typedef struct Stog {
	int br;
	pozicija next;
	pozicija prev;
}stog;

typedef struct Red* cvor;

typedef struct Red {
	int prioritet;
	cvor next;
	cvor prev;
}red;

int popK(pozicija p) {
	pozicija zadnji = p->next;
	if (p->next == NULL) {
		printf("Stog je prazan!\n");
		return -1;
	}

	while (zadnji->next != p->next) {
		zadnji = zadnji->next;
	}

	if (zadnji == p->next) {
		p->next = NULL;
	}
	else {
		zadnji->prev->next = zadnji->next;
		zadnji->next->prev = zadnji->prev;
	}
	free(zadnji);
	return 0;
}

int popP(pozicija p) {
	pozicija temp;
	if (p->next == NULL) {
		printf("Stog je prazan!\n");
		return -1;
	}
	temp = p->next;
	if (temp->next == temp) {
		p->next = NULL;
	}
	else {
		temp->next->prev = temp->prev;
		temp->prev->next = temp->next;
		p->next = temp->next;
	}
	free(temp);
	return 0;
}

int push(pozicija p, int x) {
	pozicija provjera = p->next, q;
	int brojac = 1;
	int max = 100, min = 10;
	if (provjera != NULL) {
		while (provjera->next != p->next) {
			brojac++;
			provjera = provjera->next;
		}
		if (brojac < x) {
			q = (pozicija)malloc(sizeof(stog));
			if (q == NULL) {
				printf("Greska pri alokaciji memorije!\n");
				return -1;
			}
			q->br = (rand() % (max - min + 1)) + min;
			q->next = p->next;
			q->prev = p->next->prev;
			q->next->prev = q;
			q->prev->next = q;
			p->next = q;
		}
		else if (brojac >= x) {
			popK(p);
			q = (pozicija)malloc(sizeof(stog));
			if (q == NULL) {
				printf("Greska pri alokaciji memorije!\n");
				return -1;
			}
			q->br = (rand() % (max - min + 1)) + min;
			q->next = p->next;
			q->prev = p->next->prev;
			q->next->prev = q;
			q->prev->next = q;
			p->next = q;

			
		}
	}
	else {
		q = (pozicija)malloc(sizeof(stog));
		if (q == NULL) {
			printf("Greska pri alokaciji memorije!\n");
			return -1;
		}
		q->br = (rand() % (max - min + 1)) + min;
		q->next = q;
		q->prev = q;
		p->next = q;
	}
	return 0;
}

int enqueueSort(cvor p) {
	cvor q, j = p->next;
	int min = 1, max = 5;
	q = (cvor)malloc(sizeof(red));
	if (q == NULL) {
		printf("Greska pri alokaciji memorije!\n");
		return -1;
	}
	q->prioritet = (rand() % (max - min + 1)) + min;
	if (j == NULL) {
		q->next = NULL;
		q->prev = p;
		p->next = q;
	}
	else {
		while (j->next != NULL && j->prioritet > q->prioritet) {
			j = j->next;
		}
		if (j->next == NULL && j->prioritet > q->prioritet) {
			q->next = j->next;
			q->prev = j;
			j->next = q;
		}
		else {
			q->next = j;
			q->prev = j->prev;
			j->prev->next = q;
			j->prev = q;
		}
	}
	return 0;
}

int ispisStog(pozicija p) {
	pozicija prvi = p;
	if (p == NULL) {
		printf("Stog je prazan!\n");
		return -1;
	}
	else {
		do {
			printf("%d ", p->br);
			p = p->next;
		} while (p != prvi);
	}
	return 0;
}

int ispisRed(cvor p) {
	if (p == NULL) {
		printf("Red je prazan!\n");
		return -1;
	}
	else {
		while (p != NULL) {
			printf("%d ", p->prioritet);
			p = p->next;
		}
	}
	return 0;
}
int main() {
	stog head;
	head.next = NULL;
	head.prev = NULL;
	red head2;
	head2.next = NULL;
	head2.prev = NULL;
	srand((unsigned)time(NULL));
	int velicina;
	printf("Unesite velicinu stoga: ");
	(void)scanf("%d", &velicina);
	printf("\n");
	printf("Stog:\n");
	push(&head, velicina);
	push(&head, velicina);
	push(&head, velicina);
	push(&head, velicina);
	ispisStog(head.next);
	printf("\n");
	printf("Stog:\n");
	push(&head, velicina);
	ispisStog(head.next);
	printf("\nRed:\n");
	enqueueSort(&head2);
	enqueueSort(&head2);
	enqueueSort(&head2);
	enqueueSort(&head2);
	ispisRed(head2.next);
	return 0;
}
