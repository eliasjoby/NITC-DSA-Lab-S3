#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

typedef struct item{
    int key;//sev is the key
    int id;
    char name[100];
}item;

void heapify(item*arr,int i,int size){
    int mini=i;
    int l=2*i+1,r=2*i+2;
    if(l<size && arr[l].key<arr[mini].key)mini=l;
    if(r<size && arr[r].key<arr[mini].key)mini=r;

    if(mini!=i){
        item temp=arr[mini];arr[mini]=arr[i];arr[i]=temp;
        heapify(arr,mini,size);
    }
}

void HS(item*arr,int n){
    for(int i=(n/2)-1;i>=0;i--)heapify(arr,i,n);

    for(int i=n-1;i>0;i--){
        item temp=arr[0];arr[0]=arr[i];arr[i]=temp;
        heapify(arr,0,i);
    }
}

void AdmitPatient(item*arr,int*size,int id,char*name,int sev){
    item bruh;
    bruh.id=id;
    bruh.key=sev;
    strcpy(bruh.name,name);
    arr[*size]=bruh;

    (*size)++;

    int i=(*size)-1;
    while(i>0 && arr[(i-1)/2].key>arr[i].key){
        item temp=arr[(i-1)/2];arr[(i-1)/2]=arr[i];arr[i]=temp;
        i=(i-1)/2;
    }

    item*temp=(item*)malloc(sizeof(item)*(*size));
    for(int i=0;i<*size;i++){
        temp[i]=arr[i];
    }
    HS(temp,*size);

    for(int i=0;i<*size;i++){
        printf("%d ",arr[i].id);
    }
    printf("\n");
}

void TreatPatient(item*arr,int*size){
    if((*size)==0){
        printf("-1\n");return;
    }
    printf("%d %s\n",arr[0].id,arr[0].name);
    
    item temp=arr[0];arr[0]=arr[(*size)-1];arr[(*size)-1]=temp;
    (*size)--;
    heapify(arr,0,*size);
}

void UpdateSeverity(item*arr,int*size,int id,int newSev){
    int idx=-1;
    for(int i=0;i<*size;i++){
        if(arr[i].id==id){
            idx=i;break;
        }
    }
    if(idx==-1){
        printf("-1\n");return;
    }
    if(newSev>arr[idx].key){
        arr[idx].key=newSev;
        heapify(arr,idx,*size);
    }
    else{
        arr[idx].key=newSev;
        int i=idx;
        while(i>0 && arr[(i-1)/2].key>arr[i].key){
            item temp=arr[(i-1)/2];arr[(i-1)/2]=arr[i];arr[i]=temp;
            i=(i-1)/2;
        }
    }
    for(int i=0;i<*size;i++){
        printf("%d ",arr[i].id);
    }
    printf("\n");
}

void QueryPatient(item*arr,int*size,int id){
    int idx=-1;
    for(int i=0;i<*size;i++){
        if(arr[i].id==id){
            idx=i;break;
        }
    }
    if(idx==-1){
        printf("-1\n");return;
    }
    printf("%s %d\n",arr[idx].name,arr[idx].key);
}

void FindMostSevere(item*arr,int*size){
    if((*size)==0){
        printf("-1\n");return;
    }
    item*temp=(item*)malloc(sizeof(item)*(*size));
    for(int i=0;i<*size;i++){
        temp[i]=arr[i];
    }
    HS(temp,*size);
    for(int i=(*size)-1;i>=0 && i>=(*size)-3;i--){
        printf("%d %s %d\n",temp[i].id,temp[i].name,temp[i].key);
    }
}

int main(){
    item*arr=(item*)malloc(1000*sizeof(item));
    int size=0;

    char cmd;
    while(1){
        scanf("%c",&cmd);
        if(cmd=='a'){
            int id,sev;
            char name[100];
            scanf("%d %d %s",&id,&sev,name);
            AdmitPatient(arr,&size,id,name,sev);
        }
        else if(cmd=='b'){
            TreatPatient(arr,&size);
        }
        else if(cmd=='c'){
            int id,newsev;
            scanf("%d %d",&id,&newsev);
            UpdateSeverity(arr,&size,id,newsev);
        }
        else if(cmd=='d'){
            int id;scanf("%d",&id);
            QueryPatient(arr,&size,id);
        }
        else if(cmd=='e'){
            FindMostSevere(arr,&size);
        }
        else if(cmd=='f')break;
        getchar();
    }
}