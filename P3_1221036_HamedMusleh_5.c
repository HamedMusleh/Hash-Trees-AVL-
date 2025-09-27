/* NAME : HAMED AHMAD MUSLEH
   ID : 1221036
   LECTURE SECTION : 5 */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef struct AVLnode *AVLNode;
typedef struct node *list;
int size = 0;
int checkHash = 0;
int chechTree = 0;
list hash[]; // define the Hash Table

struct AVLnode
{
    char Element[25];
    AVLNode Left;
    AVLNode Right;
    int Height; // Balance information
    int frequency;
};

struct node
{
    char word[25];
    list next;
    int frequency;
};

list MakeEmptyList(list l)
{
    l = (list)malloc(sizeof(struct node));
    if (l == NULL)
    {
        printf("out of the memory");
    }
    l->next = NULL;
    return l;
}

AVLNode MakeEmpty(AVLNode T)
{
    if (T != NULL)
    {
        MakeEmpty(T->Left);
        MakeEmpty(T->Right);
        free(T);
    }
    return NULL;
}

AVLNode Find(char *word, AVLNode T)
{
    if (T == NULL)
        return NULL;
    if (strcmp(T->Element, word) > 0)
        return Find(word, T->Left);
    else if (strcmp(T->Element, word) < 0)
        return Find(word, T->Right);
    else
        return T;
}

AVLNode FindMin(AVLNode T)
{
    if (T == NULL)
        return NULL;
    else if (T->Left == NULL)
        return T;
    else
        return FindMin(T->Left);
}

AVLNode FindPrevMax(AVLNode t)
{
    AVLNode temp = t;
    int i = 0;
    if (t != NULL)
    {
        while (t->Right != NULL)
        {
            t = t->Right;
            if (i > 0)
                temp = temp->Right;
            i++;
        }
    }
    return temp;
}

AVLNode FindMax(AVLNode T)
{
    if (T != NULL)
        while (T->Right != NULL)
            T = T->Right;

    return T;
}

int Height(AVLNode P)
{
    if (P == NULL)
        return -1;
    else
        return P->Height;
}
/* END */

int Max(int Lhs, int Rhs)
{
    return Lhs > Rhs ? Lhs : Rhs;
}

/* This function can be called only if K2 has a left child */
/* Perform a rotate between a node (K2) and its left child */
/* Update heights, then return new root */

AVLNode SingleRotateWithLeft(AVLNode K2)
{
    AVLNode K1;

    K1 = K2->Left;
    K2->Left = K1->Right;
    K1->Right = K2;

    K2->Height = Max(Height(K2->Left), Height(K2->Right)) + 1;
    K1->Height = Max(Height(K1->Left), K2->Height) + 1;

    return K1; /* New root */
}

/* This function can be called only if K1 has a right child */
/* Perform a rotate between a node (K1) and its right child */
/* Update heights, then return new root */

AVLNode SingleRotateWithRight(AVLNode K1)
{
    AVLNode K2;

    K2 = K1->Right;
    K1->Right = K2->Left;
    K2->Left = K1;

    K1->Height = Max(Height(K1->Left), Height(K1->Right)) + 1;
    K2->Height = Max(Height(K2->Right), K1->Height) + 1;

    return K2; /* New root */
}

/* This function can be called only if K3 has a left */
/* child and K3's left child has a right child */
/* Do the left-right double rotation */
/* Update heights, then return new root */

AVLNode DoubleRotateWithLeft(AVLNode K3)
{
    /* Rotate between K1 and K2 */
    K3->Left = SingleRotateWithRight(K3->Left);

    /* Rotate between K3 and K2 */
    return SingleRotateWithLeft(K3);
}
/* END */

/* This function can be called only if K1 has a right */
/* child and K1's right child has a left child */
/* Do the right-left double rotation */
/* Update heights, then return new root */

AVLNode DoubleRotateWithRight(AVLNode K1)
{
    /* Rotate between K3 and K2 */
    K1->Right = SingleRotateWithLeft(K1->Right);

    /* Rotate between K1 and K2 */
    return SingleRotateWithRight(K1);
}

AVLNode Insert(char *word, AVLNode T)
{
    if (T == NULL)
    {
        /* Create and return a one-node tree */
        T = malloc(sizeof(struct AVLnode));
        if (T == NULL)
            printf("Out of space!!!");
        else
        {
            strncpy(T->Element, word, sizeof(T->Element));
            T->Height = 0;
            T->Left = T->Right = NULL;
            T->frequency = 1;
        }
    }
    else if (stricmp(T->Element, word) > 0)
    {
        T->Left = Insert(word, T->Left);
        if (Height(T->Left) - Height(T->Right) == 2)
        {
            if (strcmp(T->Left->Element, word) > 0)
                T = SingleRotateWithLeft(T);
            else
                T = DoubleRotateWithLeft(T);
        }
    }
    else if (stricmp(T->Element, word) < 0)
    {
        T->Right = Insert(word, T->Right);
        if (Height(T->Right) - Height(T->Left) == 2)
        {
            if (strcmp(T->Right->Element, word) < 0)
                T = SingleRotateWithRight(T);
            else
                T = DoubleRotateWithRight(T);
        }
    }
    /* Else the word is in the tree already; we'll increasing frequency  */
    else
        T->frequency++;
    T->Height = Max(Height(T->Left), Height(T->Right)) + 1;
    return T;
}
/* END */

void getsize(AVLNode t)
{
    // get size of AVL tree;
    if (t != NULL)
    {
        getsize(t->Left);
        getsize(t->Right);
        size++;
    }
}

// in-order print to see the elements
void PrintInOrder(AVLNode t)
{
    if (t != NULL)
    {
        PrintInOrder(t->Left);
        printf("%s %d %d\n", t->Element, t->frequency, t->Height);
        PrintInOrder(t->Right);
    }
}

// delete from AVL
AVLNode delete(AVLNode T, char *word)
{
    AVLNode tmp_cell, child, temp;
    if (T == NULL)
    {
        printf(" Element not found");
        return NULL;
    }
    else if (stricmp(T->Element, word) > 0)
    {
        T->Left = delete (T->Left, word);
        if (Height(T->Left) - Height(T->Right) >= 2 || Height(T->Left) - Height(T->Right) <= -2)
        {
            if (T->Right->Right != NULL && T->Right->Left->Left == NULL)
                T = SingleRotateWithRight(T);
            else if (T->Right->Left != NULL)
                T = DoubleRotateWithRight(T);
        }
    }
    else if (stricmp(T->Element, word) < 0)
    {
        T->Right = delete (T->Right, word);
        if (Height(T->Right) - Height(T->Left) >= 2 || Height(T->Right) - Height(T->Left) <= -2)
        {
            if (T->Left->Left != NULL && T->Left->Right->Right == NULL)
                T = SingleRotateWithLeft(T);
            else if (T->Left->Right != NULL)
                T = DoubleRotateWithLeft(T);
        }
    }
    else
    {
        if (T->Left == NULL && T->Right == NULL) // found element and has no (right ,left) elements
        {
            free(T);
            return NULL;
        }
        else
        {
            child = FindMax(T->Left);
            tmp_cell = FindPrevMax(T->Left);
            //  make right the root , its a max
            if (child == NULL)
            {
                T = T->Right;
                temp = T->Right;
                free(temp);
                T->Height = Max(Height(T->Left), Height(T->Right)) + 1;
                if (Height(T->Left) - Height(T->Right) >= 2 || Height(T->Left) - Height(T->Right) <= -2)
                {
                    if (T->Right->Right != NULL && T->Right->Left->Left == NULL)
                        T = SingleRotateWithRight(T);
                    else if (T->Right->Left != NULL)
                        T = DoubleRotateWithRight(T);
                }
                if (Height(T->Right) - Height(T->Left) >= 2 || Height(T->Right) - Height(T->Left) <= -2)
                {
                    if (T->Left->Left != NULL && T->Left->Right->Right == NULL)
                        T = SingleRotateWithLeft(T);
                    else if (T->Left->Right != NULL)
                        T = DoubleRotateWithLeft(T);
                }
                return T;
            }
            else
            {
                strncpy(T->Element, child->Element, sizeof(T->Element));
                T->frequency = child->frequency;
                // check if the max same the prev max
                if (strcmp(child->Element, tmp_cell->Element) != 0)
                {
                    tmp_cell->Right = child->Left;
                    free(child);
                    T->Height = Max(Height(T->Left), Height(T->Right)) + 1;
                    if (Height(T->Left) - Height(T->Right) >= 2 || Height(T->Left) - Height(T->Right) <= -2)
                    {
                        if (T->Right->Right != NULL && T->Right->Left->Left == NULL)
                            T = SingleRotateWithRight(T);
                        else if (T->Right->Left != NULL)
                            T = DoubleRotateWithRight(T);
                    }
                    if (Height(T->Right) - Height(T->Left) >= 2 || Height(T->Right) - Height(T->Left) <= -2)
                    {
                        if (T->Left->Left != NULL && T->Left->Right->Right == NULL)
                            T = SingleRotateWithLeft(T);
                        else if (T->Left->Right != NULL)
                            T = DoubleRotateWithLeft(T);
                    }
                    return T;
                }
                if (child->Left != NULL)
                {
                    T->Left = child->Left;
                    free(child);
                    T->Height = Max(Height(T->Left), Height(T->Right)) + 1;
                    if (Height(T->Left) - Height(T->Right) >= 2 || Height(T->Left) - Height(T->Right) <= -2)
                    {
                        if (T->Right->Right != NULL && T->Right->Left->Left == NULL)
                            T = SingleRotateWithRight(T);
                        else if (T->Right->Left != NULL)
                            T = DoubleRotateWithRight(T);
                    }
                    if (Height(T->Right) - Height(T->Left) >= 2 || Height(T->Right) - Height(T->Left) <= -2)
                    {
                        if (T->Left->Left != NULL && T->Left->Right->Right == NULL)
                            T = SingleRotateWithLeft(T);
                        else if (T->Left->Right != NULL)
                            T = DoubleRotateWithLeft(T);
                    }
                    return T;
                }
                T->Left = child->Left;
                free(child);
                T->Height = Max(Height(T->Left), Height(T->Right)) + 1;
                return T;
            }
            strncpy(T->Element, child->Element, sizeof(T->Element));
            T->frequency = child->frequency;
            free(child);
            T->Height = Max(Height(T->Left), Height(T->Right)) + 1;
            return T;
        }
    }
    T->Height = Max(Height(T->Left), Height(T->Right)) + 1;
    return T;
}

void insertToList(list l, char *str)
{
    // to insert the word for linked list
    list temp = (list)malloc(sizeof(struct node));
    list p;
    p = l;
    while (p->next != NULL)
    {
        p = p->next;
    }
    temp->next = p->next;
    strncpy(temp->word, str, sizeof(temp->word));
    p->next = temp;
}

void cutLine(char *str, list l)
{
    // cut the line from file
    char *token = strtok(str, " ");
    while (token != NULL)
    {
        insertToList(l, token);
        token = strtok(NULL, " ");
    }
}

void Display()
{
    printf("1. Load data from the file.\n");
    printf("2. Create the AVL tree.\n");
    printf("3. Insert a word to the AVL tree.\n");
    printf("4. Delete a word from the AVL tree.\n");
    printf("5. Print the words as sorted in the AVL tree.\n");
    printf("6. Create the Hash Table.\n");
    printf("7. Insert a word to the Hash table.\n");
    printf("8. Delete a word from the hash table.\n");
    printf("9. Search for a word in the hash table and print its frequency.\n");
    printf("10. Print words statistics.\n");
    printf("11. Exit the application.\n");
    printf("12. Print Hash Table.\n");
}

int getPrimeGraterThanSize(int size)
{
    size = size * 2;
    int x = size;
    for (int i = 2; i < size; i++)
    {
        if (x % i == 0)
            x++;
    }
    return x;
}

int getPrimeLessThanSize(int size)
{
    size = size * 2;
    int x = size;
    for (int i = 2; i < size; i++)
    {
        int j = 2;
        while (i % j != 0)
        {
            j++;
            if (j + 1 == i)
                x = j + 1;
        }
    }
    return x;
}

int indexHash(char *word, int index)
{
    // get the index to insert to hash table
    int hashValue = 0;
    while (*word != '\0')
    {
        hashValue = (hashValue << 5) + *word++;
    }
    return (hashValue % index);
}

int calculate(char *word)
{
    // calculate the asci for word
    int i = 0;
    int sum = 0;
    while (word[i] != '\0')
    {
        sum += word[i];
        i++;
    }
    return sum;
}

int hash2(char *word, int size)
{
    // function 2 for hashing
    return size - (calculate(word) % size);
}

void deleteFromHash(char *word, int size, list hash[])
{
    int i = 0;
    // calculate the index
    int x = abs(((indexHash(word, size) % size) + i * hash2(word, getPrimeLessThanSize(size))) % size);
    while (hash[x]->next != NULL)
    {
        // found the word and delete it
        if (stricmp(word, hash[x]->next->word) == 0)
        {
            hash[x]->next->word[0] = '\0';
            hash[x]->next->frequency = 0;
            return;
        }
        i++;
        // calculate the index agin
        x = abs(((indexHash(word, size) % size) + i * hash2(word, getPrimeLessThanSize(size))) % size);
    }
    printf("\nThis word dose not exist :(\n");
}

void insertToHashTableFromAvl(AVLNode tree, int size)
{
    int x = 0;
    // calculate the index
    int i = abs(((indexHash(tree->Element, size) % size) + x * hash2(tree->Element, getPrimeLessThanSize(size))) % size);
    // this index full
    if (hash[i]->next != NULL)
    {
        x++;
        // calculate the new index
        i = abs(((indexHash(tree->Element, size) % size) + x * hash2(tree->Element, getPrimeLessThanSize(size))) % size);
        // still full
        while (hash[i]->next != NULL && x <= size)
        {
            x++;
            // calculate the new index
            i = abs(((indexHash(tree->Element, size) % size) + x * hash2(tree->Element, getPrimeLessThanSize(size))) % size);
        }
    }
    // found a empty index
    list temp = (list)malloc(sizeof(struct node));
    temp->next = hash[i]->next;
    strncpy(temp->word, tree->Element, sizeof(temp->word));
    temp->frequency = tree->frequency;
    hash[i]->next = temp;
}

void Transfer(list t, int size, list hash[])
{
    int x = 0;
    // calculate the index
    int i = abs(((indexHash(t->word, size) % size) + x * hash2(t->word, getPrimeLessThanSize(size))) % size);
    while (x < size)
    {
        // empty index
        if (hash[i]->next == NULL)
        {
            list temp = (list)malloc(sizeof(struct node));
            hash[i]->next = temp;
            strncpy(temp->word, t->word, sizeof(temp->word));
            temp->frequency = t->frequency;
            return;
        }
        x++;
        // calculate the new index
        i = abs(((indexHash(t->word, size) % size) + x * hash2(t->word, getPrimeLessThanSize(size))) % size);
    }
}

void traversal(AVLNode tree, int index)
{
    // send the tree for Hash Table
    if (tree == NULL)
        return;
    insertToHashTableFromAvl(tree, index);
    traversal(tree->Left, index);
    traversal(tree->Right, index);
}

void SearchInHash(char *word, int size, list hash[])
{
    int x = 0;
    // calculate the index
    int i = abs((indexHash(word, size) + x * hash2(word, getPrimeLessThanSize(size))) % size);
    // the index not empty
    while (hash[i]->next != NULL)
    {
        // found the word
        if (stricmp(word, hash[i]->next->word) == 0)
        {
            printf("\n%s was founded with frequency = %d\n\n", word, hash[i]->next->frequency);
            return;
        }
        x++;
        // calculate the new index
        i = abs((indexHash(word, size) + x * hash2(word, getPrimeLessThanSize(size))) % size);
    }
    printf("\nThis word dose not exist :(\n\n");
}

int hashFull(list hash[], int n)
{
    checkHash = 0;
    for (int i = 0; i < n; i++)
    {
        if (hash[i]->next != NULL)
            checkHash++;
    }
    return checkHash;
}

int Rehashing(list ReHash[], list hash[], int grater, int SIZE)
{
    // define the ReHash
    for (int i = 0; i < grater; i++)
        ReHash[i] = MakeEmptyList(NULL);
    // send The ReHash and The Hash to Function , and Transfer hash data to ReHash
    for (int i = 0; i < SIZE; i++)
    {
        // empty index , No need to add it ReHash
        if (hash[i]->next == NULL)
            continue;
        // add index from hash to ReHash
        Transfer(hash[i]->next, grater, ReHash);
    }
    for (int i = 0; i < grater; i++)
    {
        // make hash empty
        hash[i] = MakeEmptyList(NULL);
        // fill Hash From Rehash
        hash[i] = ReHash[i];
    }
    // return the new size of Hash
    return grater;
}

void insertToHashTable(char *word, int size, list hash[])
{
    int x = 0;
    // calculate the index
    int i = abs(((indexHash(word, size) % size) + x * hash2(word, getPrimeLessThanSize(size))) % size);
    list temp;
    while (hash[i]->next != NULL && x < size)
    {
        temp = hash[i];
        // same word
        if (stricmp(word, temp->next->word) == 0)
        {
            temp->next->frequency++;
            return;
        }
        x++;
        // calculate the new index
        i = abs(((indexHash(word, size) % size) + x * hash2(word, getPrimeLessThanSize(size))) % size);
    }
    x = 0;
    i = abs(((indexHash(word, size) % size) + x * hash2(word, getPrimeLessThanSize(size))) % size);
    while (hash[i]->next != NULL && x < size)
    {
        // There was a word but it was deleted
        if (hash[i]->next->word[0] == '\0')
        {
            strncpy(hash[i]->next->word, word, sizeof(hash[i]->next->word));
            hash[i]->next->frequency++;
            return;
        }
        x++;
        i = abs(((indexHash(word, size) % size) + x * hash2(word, getPrimeLessThanSize(size))) % size);
    }
    // it is new word
    if (x != size)
    {
        list l = (list)malloc(sizeof(struct node));
        strncpy(l->word, word, sizeof(l->word));
        l->frequency = 1;
        l->next = hash[i]->next;
        hash[i]->next = l;
        checkHash++;
        return;
    }
    printf("\nThere is Error in Hashing this word : %s , change it :(\n", word);
}

int main()
{
    FILE *in;
    AVLNode tree;
    char line[500][500];
    tree = MakeEmpty(NULL);
    int op;
    printf("Enter the operation\n\n");
    Display();
    scanf("%d", &op);
    char str[500];
    int n = 0;
    list l = MakeEmptyList(NULL);
    while (op != 1 && op != 11)
    {
        printf("\nYou Must Enter 1 to Load The information from File\n");
        scanf("%d", &op);
    }
    while (op != 11)
    {
        char word[25];
        int count;
        list temp;
        int i = 0;
        int j = 0;
        int newSize;
        list ReHash[1];
        switch (op)
        {
        case 1:
            in = fopen("input.txt", "r");
            if (in == NULL)
            {
                printf("Empty file\n");
                break;
            }
            while (fgets(str, sizeof(str), in) != NULL)
            {
                str[strlen(str) - 1] = '\0';
                strncpy(line[i], str, 500);
                cutLine(str, l);
                i++;
            }
            fclose(in);
            break;
        case 2:
            while (l->next != NULL)
            {
                temp = l->next;
                tree = Insert(l->next->word, tree); // insert the list to AVL tree;
                l->next = temp->next;
                free(temp);
                chechTree++;
            }
            break;
        case 3:
            if (chechTree == 0)
            {
                printf("\nYou Must create the Tree\n");
                break;
            }
            printf("Enter the word to add to th AVL tree\n");
            getchar();
            gets(word);
            tree = Insert(word, tree);
            printf("\n");
            break;
        case 4:
            printf("Enter the word you wanted to delete it\n");
            getchar();
            gets(word);
            tree = delete (tree, word);
            printf("\n");
            break;
        case 5:
            printf("\n");
            PrintInOrder(tree);
            break;
        case 6:
            if (chechTree == 0)
            {
                printf("\nYou must create The Tree to create the Hash Table\n");
                break;
            }
            getsize(tree);
            n = getPrimeGraterThanSize(size);
            for (i = 0; i < n; i++)
            {
                hash[i] = MakeEmptyList(NULL);
            }
            traversal(tree, n);
            for (i = 0; i < n; i++)
            {
                if (hash[i]->next != NULL)
                    checkHash++;
            }
            break;
        case 7:
            if (checkHash == 0)
            {
                printf("\nYou must create the hash table\n");
                break;
            }
            printf("\nEnter the word\n");
            getchar();
            gets(word);
            newSize = n;
            if (hashFull(hash, n) >= (n / 2) + (n / 4))
            {
                n = getPrimeGraterThanSize(newSize);
                n = Rehashing(ReHash, hash, n, newSize);
                printf("\nThe hash Table is full , ReHashing ...\n");
                break;
            }
            insertToHashTable(word, n, hash);
            break;
        case 8:
            if (checkHash == 0)
            {
                printf("you must create the hash table\n");
                break;
            }
            printf("Enter the word you wanted to delete it\n");
            getchar();
            gets(word);
            deleteFromHash(word, n, hash);
            break;
        case 9:
            if (checkHash == 0)
            {
                printf("you must create the hash table\n");
                break;
            }
            printf("Enter the word to find it \n");
            getchar();
            gets(word);
            SearchInHash(word, n, hash);
            break;
        case 10:
            if (checkHash == 0)
            {
                printf("you must create the hash table\n");
                break;
            }
            count = 0;
            printf("\nunique words is :- \n\n");
            for (i = 0; i < n; i++)
            {
                if (hash[i]->next != NULL && hash[i]->next->frequency == 1)
                {
                    printf("%s with frequency : %d\n", hash[i]->next->word, hash[i]->next->frequency);
                    count++;
                }
            }
            if (count == 0)
                printf("There is no unique words :(\n");
            count = 0;
            printf("\n");
            for (i = 0; i < n; i++)
            {
                if (hash[i]->next != NULL && count < hash[i]->next->frequency)
                {
                    count = hash[i]->next->frequency;
                    temp = hash[i]->next;
                }
            }
            if (count == 0)
                printf("Empty Hash\n");
            else
            {
                printf("The most word was repeated is : %s with frequency = %d\n", temp->word, count);
            }
            printf("\nEnter the number from which you want to retrieve all words that have frequencies greater than it\n");
            scanf("%d", &count);
            for (i = 0; i < n; i++)
            {
                if (hash[i]->next != NULL && count < hash[i]->next->frequency)
                {
                    printf("%s with frequency : %d\n", hash[i]->next->word, hash[i]->next->frequency);
                    j++;
                }
            }
            if (j == 0)
                printf("\nThere is no word with frequency grater than %d\n", count);
            break;
        case 12:
            if (checkHash == 0)
            {
                printf("you must create the hash table\n");
                break;
            }
            printf("Hash table:-\n\n");
            printf("index\tword\tfrequency\n");
            for (int j = 0; j < n; j++)
            {
                temp = hash[j];
                if (temp->next == NULL)
                {
                    printf("%d\t   \t 0\n", j);
                    continue;
                }
                while (temp->next != NULL)
                {
                    temp = temp->next;
                    printf("%d\t %s\t %d\n", j, temp->word, temp->frequency);
                }
            }
            break;
        default:
            printf("\nTry agin :)\n");
            break;
        }
        printf("\nEnter the operation\n\n");
        Display();
        scanf("%d", &op);
        size = 0;
    }
    if (op == 11)
    {
        printf("\nThank you , GoodBye :)\n");
    }
    return 0;
}