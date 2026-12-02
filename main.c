/*
 * main.c
 *
 *  Created on: Dec 2, 2026
 *      Author: Diego DELVIG <diegodvg@tutamail.com>
 */


#include <stdio.h>
#include <stdlib.h>

typedef struct ID
{
	int idNum;
	int count;
	struct ID *next;
} ID_t;

typedef struct
{
	ID_t *head;
	int size;
} IDList_t;

/* retourne ID_t si OK NULL si KO */
ID_t *createID(int id)
{
  ID_t *node = malloc(sizeof(ID_t));
  if (node == NULL)
  {
	  return NULL;
  }
  node->idNum = id;
  node->count = 1;
	node->next  = NULL;
  return node;
}

/* Retourn 0 si OK 1 si KO */
int addID(IDList_t *list, int id)
{
	ID_t *cur = list->head;
	ID_t *prev = NULL;
	
	while (cur != NULL)
	{
		if (cur->idNum == id)
		{
			cur->count++;
			return 0;
		}
		prev = cur;
		cur = cur->next;
	}
	
	ID_t *node = createID(id);
	if (node == NULL)
	{
		return -1;
	}
	
	if (prev == NULL)
	{
		list->head = node;
	}
	else
	{
		prev->next = node;
	}
	
	list->size++;
	return 0;
}

void destroyIDList(IDList_t *list)
{
	ID_t *cur = list->head;
	while (cur != NULL) 
	{
		ID_t *next = cur->next;
		free(cur);
		cur = next;
	}
	list->head = NULL;
}

void printList(IDList_t *list)
{
	ID_t *cur = list->head;
	while (cur != NULL) 
	{
		ID_t *next = cur->next;
		printf("%d : %d\n", cur->idNum, cur->count);
		cur = next;
	}
}




/* Retourne 0 si OK (résultat dans *result), -1 s'il y a moins de 3 IDs distincts */
int getThreeMostUsedIDAndResult(const IDList_t *list, long long *result)
{
	const ID_t *first = NULL, *second = NULL, *third = NULL;

	for (const ID_t *cur = list->head; cur != NULL; cur = cur->next)
	{
		if (first == NULL || cur->count > first->count)
		{
			third  = second;
			second = first;
			first  = cur;
		}
		else if (second == NULL || cur->count > second->count)
		{
			third  = second;
			second = cur;
		}
		else if (third == NULL || cur->count > third->count)
		{
			third = cur;
		}
	}

	if (third == NULL)
		return -1;

	*result = (long long)first->idNum * second->idNum * third->idNum;
	return 0;
}

/* Retourne 0 si OK (résultat dans *result), -1 s'il y a moins de 3 IDs distincts */
int getThreeLeastUsedIDAndResult(const IDList_t *list, long long *result)
{
	const ID_t *first = NULL, *second = NULL, *third = NULL;

	for (const ID_t *cur = list->head; cur != NULL; cur = cur->next)
	{
		if (first == NULL || cur->count < first->count)
		{
			third  = second;
			second = first;
			first  = cur;
		}
		else if (second == NULL || cur->count < second->count)
		{
			third  = second;
			second = cur;
		}
		else if (third == NULL || cur->count < third->count)
		{
			third = cur;
		}
	}

	if (third == NULL)
		return -1;

	*result = (long long)first->idNum * second->idNum * third->idNum;
	return 0;
}


int main(void)
{
    IDList_t list = { NULL };
		char buf[100];
		long long result;
		
		FILE *input = fopen("input.txt", "r");
		if (input == NULL)
		{
			perror("Erreur ouverture fichier");
			return 1;
		}

    while (fgets(buf, sizeof buf, input))
    {
      int id = atoi(buf);
			if (addID(&list, id) != 0)
			{
				fprintf(stderr, "addId : erreur d'allocation\n");
				break;
			}
    }
		printList(&list);
		
		if (getThreeMostUsedIDAndResult(&list, &result) == 0)
		{
			printf("output => %lld\n", result);
		}
		else
		{
			fprintf(stderr, "Moins de 3 IDs distincs\n");
		}
		
		if (getThreeLeastUsedIDAndResult(&list, &result) == 0)
		{
			printf("output => %lld\n", result);
		}
		else
		{
			fprintf(stderr, "Moins de 3 IDs distincs\n");
		}
		destroyIDList(&list);
    fclose(input);
    return 0;
}
