/***********************************************************************
 * Nathnael Bereketab and Jonathan Abeje
 ***********************************************************************/

#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <stdlib.h>
#include <time.h>
#include "BENSCHILLIBOWL.h"

// Constants
#define BENSCHILLIBOWL_SIZE 100
#define NUM_CUSTOMERS 90
#define NUM_COOKS 10
#define ORDERS_PER_CUSTOMER 3
#define EXPECTED_NUM_ORDERS (NUM_CUSTOMERS * ORDERS_PER_CUSTOMER)

// Global restaurant
BENSCHILLIBOWL *bcb;

void* BENSCHILLIBOWLCustomer(void* tid) {
    int customer_id = (int)(long)tid;
    for (int i = 0; i < ORDERS_PER_CUSTOMER; i++) {
        Order *order = (Order*) malloc(sizeof(Order));
        order->menu_item = PickRandomMenuItem();
        order->customer_id = customer_id;
        order->next = NULL;

        int order_num = AddOrder(bcb, order);
        printf("Customer #%d added Order #%d: %s\n",
               customer_id, order_num, order->menu_item);
    }
    return NULL;
}

void* BENSCHILLIBOWLCook(void* tid) {
    int cook_id = (int)(long)tid;
    int orders_fulfilled = 0;

    while (1) {
        Order *order = GetOrder(bcb);
        if (order == NULL)
            break;

        printf("Cook #%d fulfilled Order #%d from Customer #%d (%s)\n",
               cook_id, order->order_number, order->customer_id, order->menu_item);
        free(order);
        orders_fulfilled++;
        usleep(10000); // small delay to simulate work
    }

    printf("Cook #%d fulfilled %d orders\n", cook_id, orders_fulfilled);
    return NULL;
}

int main() {
    srand(time(NULL));
    bcb = OpenRestaurant(BENSCHILLIBOWL_SIZE, EXPECTED_NUM_ORDERS);

    pthread_t customers[NUM_CUSTOMERS];
    pthread_t cooks[NUM_COOKS];

    // Start customers
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        pthread_create(&customers[i], NULL, BENSCHILLIBOWLCustomer, (void*)(long)(i + 1));
    }

    // Start cooks
    for (int i = 0; i < NUM_COOKS; i++) {
        pthread_create(&cooks[i], NULL, BENSCHILLIBOWLCook, (void*)(long)(i + 1));
    }

    // Wait for all customers
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        pthread_join(customers[i], NULL);
    }

    // Wait for all cooks
    for (int i = 0; i < NUM_COOKS; i++) {
        pthread_join(cooks[i], NULL);
    }

    CloseRestaurant(bcb);
    return 0;
}
