#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *start = NULL;

struct node *create_ll(struct node *);
struct node *display(struct node *);
struct node *insert_beg(struct node *);
struct node *insert_end(struct node *);
struct node *insert_before(struct node *);
struct node *insert_after(struct node *);
struct node *delete_beg(struct node *);
struct node *delete_end(struct node *);
struct node *delete_node(struct node *);
struct node *delete_after(struct node *);
struct node *delete_list(struct node *);
struct node *sort_list(struct node *);

int main() {
    int option;
    do {
        printf("\n\n***** MAIN MENU *****");
        printf("\n1: Create a list");
        printf("\n2: Display the list");
        printf("\n3: Add a node at the beginning");
        printf("\n4: Add a node at the end");
        printf("\n5: Add a node before a given node");
        printf("\n6: Add a node after a given node");
        printf("\n7: Delete a node from the beginning");
        printf("\n8: Delete a node from the end");
        printf("\n9: Delete a given node");
        printf("\n10: Delete a node after a given node");
        printf("\n11: Delete the entire list");
        printf("\n12: Sort the list");
        printf("\n13: EXIT");
        printf("\nEnter your option : ");
        scanf("%d", &option);

        switch(option) {
            case 1: start = create_ll(start);
                    printf("\nLinked List Created");
                    break;
            case 2: start = display(start);
                    break;
            case 3: start = insert_beg(start);
                    break;
            case 4: start = insert_end(start);
                    break;
            case 5: start = insert_before(start);
                    break;
            case 6: start = insert_after(start);
                    break;
            case 7: start = delete_beg(start);
                    break;
            case 8: start = delete_end(start);
                    break;
            case 9: start = delete_node(start);
                    break;
            case 10: start = delete_after(start);
                    break;
            case 11: start = delete_list(start);
                    printf("\nLinked List Deleted");
                    break;
            case 12: start = sort_list(start);
                    break;
        }
    } while(option != 13);

    return 0;
}


// ✅ Create Linked List
struct node *create_ll(struct node *start) {
    struct node *new_node, *ptr;
    int num;
    printf("\nEnter -1 to end");
    printf("\nEnter the data : ");
    scanf("%d", &num);

    while(num != -1) {
        new_node = (struct node *)malloc(sizeof(struct node));
        new_node->data = num;
        new_node->next = NULL;

        if(start == NULL) {
            start = new_node;
        }
        else {
            ptr = start;
            while(ptr->next != NULL)
                ptr = ptr->next;
            ptr->next = new_node;
        }
        printf("Enter the data : ");
        scanf("%d", &num);
    }
    return start;
}


// ✅ Display
struct node *display(struct node *start) {
    struct node *ptr;
    ptr = start;
    printf("\n");
    while(ptr != NULL) {
        printf("%d\t", ptr->data);
        ptr = ptr->next;
    }
    return start;
}


// ✅ Insert at beginning
struct node *insert_beg(struct node *start) {
    struct node *new_node;
    int num;
    printf("\nEnter the data : ");
    scanf("%d", &num);
    new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data = num;
    new_node->next = start;
    start = new_node;
    return start;
}


// ✅ Insert at end FIXED
struct node *insert_end(struct node *start) {
    struct node *ptr, *new_node;
    int num;
    printf("\nEnter the data : ");
    scanf("%d", &num);

    new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data = num;
    new_node->next = NULL;

    if(start == NULL) {
        return new_node;
    }

    ptr = start;
    while(ptr->next != NULL)
        ptr = ptr->next;
    ptr->next = new_node;

    return start;
}


// ✅ Insert before FIXED
struct node *insert_before(struct node *start) {
    struct node *new_node, *ptr, *preptr;
    int num, val;
    printf("\nEnter the data : ");
    scanf("%d", &num);
    printf("Enter the value before which to insert : ");
    scanf("%d", &val);

    new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data = num;

    ptr = start;
    if(ptr->data == val) {
        new_node->next = start;
        start = new_node;
        return start;
    }

    while(ptr != NULL && ptr->data != val) {
        preptr = ptr;
        ptr = ptr->next;
    }

    if(ptr == NULL) {
        printf("\nValue not found!");
        free(new_node);
        return start;
    }

    preptr->next = new_node;
    new_node->next = ptr;
    return start;
}


// ✅ Insert after FIXED
struct node *insert_after(struct node *start) {
    struct node *new_node, *ptr;
    int num, val;
    printf("\nEnter the data : ");
    scanf("%d", &num);
    printf("Enter the value after which to insert : ");
    scanf("%d", &val);

    new_node = (struct node *)malloc(sizeof(struct node));
    new_node->data = num;

    ptr = start;
    while(ptr != NULL && ptr->data != val)
        ptr = ptr->next;

    if(ptr == NULL) {
        printf("\nValue not found!");
        free(new_node);
        return start;
    }

    new_node->next = ptr->next;
    ptr->next = new_node;
    return start;
}


// ✅ Delete from beginning FIXED
struct node *delete_beg(struct node *start) {
    if(start == NULL) {
        printf("\nList is empty!");
        return start;
    }
    struct node *ptr = start;
    start = start->next;
    free(ptr);
    return start;
}


// ✅ Delete from end FIXED
struct node *delete_end(struct node *start) {
    if(start == NULL)
        return start;
    struct node *ptr, *preptr;
    ptr = start;

    if(ptr->next == NULL) { // only node
        free(ptr);
        return NULL;
    }

    while(ptr->next != NULL) {
        preptr = ptr;
        ptr = ptr->next;
    }
    preptr->next = NULL;
    free(ptr);
    return start;
}


// ✅ Delete specific node FIXED
struct node *delete_node(struct node *start) {
    struct node *ptr, *preptr;
    int val;

    if(start == NULL) {
        printf("\nList Empty!");
        return start;
    }

    printf("\nEnter the value to delete : ");
    scanf("%d", &val);
    
    ptr = start;
    if(ptr->data == val)
        return delete_beg(start);

    while(ptr != NULL && ptr->data != val) {
        preptr = ptr;
        ptr = ptr->next;
    }

    if(ptr == NULL) {
        printf("\nValue Not Found!");
        return start;
    }

    preptr->next = ptr->next;
    free(ptr);
    return start;
}


// ✅ Delete after FIXED
struct node *delete_after(struct node *start) {
    struct node *ptr;
    int val;
    printf("\nEnter the value after which node is deleted : ");
    scanf("%d", &val);

    ptr = start;
    while(ptr != NULL && ptr->data != val)
        ptr = ptr->next;

    if(ptr == NULL || ptr->next == NULL) {
        printf("\nNo node to delete!");
        return start;
    }

    struct node *temp = ptr->next;
    ptr->next = temp->next;
    free(temp);
    return start;
}


// ✅ Delete entire list FIXED
struct node *delete_list(struct node *start) {
    while(start != NULL)
        start = delete_beg(start);
    return start;
}


// ✅ Sort list (Bubble sort)
struct node *sort_list(struct node *start) {
    struct node *ptr1, *ptr2;
    int temp;

    if(start == NULL)
        return start;

    for(ptr1 = start; ptr1->next != NULL; ptr1 = ptr1->next) {
        for(ptr2 = ptr1->next; ptr2 != NULL; ptr2 = ptr2->next) {
            if(ptr1->data > ptr2->data) {
                temp = ptr1->data;
                ptr1->data = ptr2->data;
                ptr2->data = temp;
            }
        }
    }
    return start;
}
