#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>

typedef struct node{
    char *word;
    struct node*next;
}N;

N*createNode(char*word){
    N*node=(N*)malloc(sizeof(N));
    node->word=malloc(strlen(word)+1);
    strcpy(node->word,word);
    //node->word=strdup(word);
    node->next=NULL;
    return node;
}

int search(N**arr,N*node,int wordLen,int k){
    int idx=(wordLen*wordLen)%k;
    N*x=arr[idx];
    while(x){
        if(!strcmp(x->word,node->word))return 1;
        x=x->next;
    }
    return 0;
}

void insert(N**arr,N*node,int wordLen,int k){
    if(search(arr,node,wordLen,k))return;
    int idx=(wordLen*wordLen)%k;
    if(!arr[idx]){
        arr[idx]=node;return;
    }
    N*x=arr[idx];
    while(x->next){
        x=x->next;
    }
    x->next=node;
}

int main(){
    int k;scanf("%d",&k);
    N**arr=(N**)malloc(k*sizeof(N*));
    for(int i=0;i<k;i++)arr[i]=NULL;

    getchar();

    char ch;
    while(1){
        char word[500];int j=0;
        while((ch=getchar())!='\n' && ch!=' '){
            word[j++]=ch;
        }
        word[j]='\0';
        N*node=createNode(word);
        insert(arr,node,j,k);
        if(ch=='\n')break;
    }
    for(int i=0;i<k;i++){
        printf("%d:",i);
        N*x=arr[i];
        if(!x){
            printf("null\n");continue;
        }
        while(x){
            printf("%s",x->word);
            if(x->next)printf("-");
            x=x->next;
        }
        printf("\n");
    }
}

//
//

char* MystrdupFxn(char*s){
    size_t len=strlen(s)+1;
    char*newstr=malloc(len*sizeof(char));
    if(newstr){
        strcpy(newstr,s);
    }
    return newstr;
}

// 
//
//

//`strdup` is a **C standard library function** that **allocates memory and copies a string** into it.
//(string duplicate)
// ---

// ### **Prototype**

// ```c
// char *strdup(const char *s);
// ```

// * `s` → input string (source)
// * **Returns:** pointer to a new memory block containing a copy of `s`, including the null terminator (`\0`).

// ---

// ### **How it works**

// 1. Allocates enough memory for the string + `\0`.
// 2. Copies all characters from the original string into the new memory.
// 3. Returns a pointer to this new memory.

// Effectively:

// ```c
// char *strdup(const char *s) {
//     size_t len = strlen(s) + 1;   // +1 for null terminator
//     char *new_str = malloc(len);
//     if (new_str)
//         strcpy(new_str, s);
//     return new_str;
// }
// ```

// ---

// ### **Example**

// ```c
// char word[] = "hello";
// char *copy = strdup(word);

// printf("%s\n", copy); // prints "hello"

// free(copy); // important: free the allocated memory
// ```

// * `copy` points to a **different memory location** than `word`.
// * You must `free(copy)` when done to avoid memory leaks.

// ---

// ### **Why it’s useful in your code**

// In your code:

// ```c
// node->word = word; // ❌ wrong
// ```

// * `word` is a local array in `main`.
// * After the next loop iteration, `word` gets overwritten → `node->word` becomes invalid.

// Using `strdup`:

// ```c
// node->word = strdup(word); // ✅ safe
// ```

// * Allocates new memory for the word.
// * `node->word` now safely stores a **persistent copy**.

// ---
