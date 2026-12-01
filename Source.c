/*Napisati program koji pomoću vezanih listi simulira rad:
a) stoga,
b) reda.
Napomena: Funkcija "push" sprema cijeli broj, slučajno generirani u opsegu od 10 -100.*/

#define CRT_SECURE_NO_WARNINGS_
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>


typedef struct Stog* pozicija;

typedef struct Stog {

	int el;
	pozicija Next;

}stog;

typedef struct Red* cvor;

typedef struct Red {

	int el;
	cvor Next;

}red;

int ispisS(pozicija p){

	while (p != NULL) {
		printf("%d\n", p->el);
				p = p->Next;
	}
	return 0;
}

int ispisR(cvor r) {
	while (r != NULL) {
		printf("%d\n", r->el);
		r = r->Next;
	}
	return 0;
}

int pushStog(int x, pozicija p) {
		pozicija q,trenutni=p->Next;
		q = (pozicija)malloc(sizeof(stog));
		if (q == NULL) {
			printf("Greska pri alokaciji memorije\n");
			return -1;
		}

		q->el = x;
			while (trenutni != NULL && trenutni->el != x) {
				trenutni = trenutni->Next;
			}
			if (trenutni == NULL) {
				q->Next = p->Next;
				p->Next = q;
			}
			else {
				free(q);
			}
			return 0;
		}

int popStog(pozicija p) {
		pozicija temp;
		int x;

		if (p->Next == NULL) {
			printf("Stog je prazan\n");
			return 0;
		}

		temp = p->Next;
		x = temp->el;
		p->Next = temp->Next;
		free(temp);

		return x;
	}

int enqueue(int x, cvor r) {
		cvor q, trenutni=r->Next, zadnji = r;
		q = (cvor)malloc(sizeof(red));
		if (q == NULL) {
			printf("Greska pri alokciji memorije\n");
			return -1;
		}

		q->el = x;
		while (zadnji->Next != NULL) {
			zadnji = zadnji->Next;
		}

		while (trenutni != NULL && trenutni->el != x) {
			trenutni = trenutni->Next;
		}

		if (trenutni == NULL) {
			q->Next = zadnji->Next;
			zadnji->Next = q;
		}

		else {
			free(q);
		}
		return 0;
	}

int dequeue(cvor r) {
		cvor temp;
		int x;
		if (r->Next == NULL) {
			printf("Red je prazan\n");
			return 0;
		}

		temp = r->Next;
		x = temp->el;
		r->Next = temp->Next;
		free(temp);

		return x;
	}
	
int main() {
	srand((unsigned)time(NULL));
	stog head1;
	red head2;

	head1.Next = NULL;
	head2.Next = NULL;

	int rezultat;
	int min = 10, max = 100;
	pushStog((rand() % (max - min + 1)) + min, &head1);
	ispisS(head1.Next);

	printf("\n");

	pushStog((rand() % (max - min + 1)) + min, &head1);
	ispisS(head1.Next);

	printf("\n");

	pushStog((rand() % (max - min + 1)) + min, &head1);
	ispisS(head1.Next);

	printf("\n");
	pushStog((rand() % (max - min + 1)) + min, &head1);
	ispisS(head1.Next);

	printf("\n");

	printf("Stog:\n");

	ispisS(head1.Next);
	rezultat = popStog(&head1);

	printf("Broj skinut sa stoga: %d\n", rezultat);
	printf("Stog:\n");
	ispisS(head1.Next);

	printf("\n");

	printf("Red:\n");
	enqueue((rand() % (max - min + 1)) + min, &head2);
	enqueue((rand() % (max - min + 1)) + min, &head2);
	enqueue((rand() % (max - min + 1)) + min, &head2);
	enqueue((rand() % (max - min + 1)) + min, &head2);

	ispisR(head2.Next);
	rezultat = dequeue(&head2);
	printf("Broj skinut sa reda: %d\n", rezultat);

	printf("Red:\n");

	ispisR(head2.Next);

	while (popStog(&head1) != 0);
	while (dequeue(&head2) != 0);

	return 0;
}







