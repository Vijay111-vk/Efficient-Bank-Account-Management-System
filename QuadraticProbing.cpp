#include "QuadraticProbing.h"
int dtsize=0;
void QuadraticProbing::createAccount(std::string id, int count) {
    // IMPLEMENT YOUR CODE HERE
    int h= hash(id);
    int g=h; 
    int p=0;
    while(bankStorage1d[h].balance!=-2&&bankStorage1d[h].balance!=-5){
        p++; 
        h=(g+p*p)%200363;
    }  
        bankStorage1d[h].balance=count;
        bankStorage1d[h].id=id;
        dtsize++;
}


void QuadraticProbing :: merge(std::vector<int>& arr, int left, int middle, int right) {
    int n1 = middle - left + 1;
    int n2 = right - middle;

    std::vector<int> leftArr(n1);
    std::vector<int> rightArr(n2);

    for (int i = 0; i < n1; i++)
        leftArr[i] = arr[left + i];
    for (int i = 0; i < n2; i++)
        rightArr[i] = arr[middle + 1 + i];

    int i = 0; 
    int j = 0; 
    int k = left; 

    while (i < n1 && j < n2) {
        if (leftArr[i] >= rightArr[j]) {
            arr[k] = leftArr[i];
            i++;
        } else {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = leftArr[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = rightArr[j];
        j++;
        k++;
    }
}


void QuadraticProbing :: mergeSort(std::vector<int>& arr, int left, int right) {
    if (left < right) {
        int middle = left + (right - left) / 2;

        mergeSort(arr, left, middle);
        mergeSort(arr, middle + 1, right);
        merge(arr, left, middle, right);
    }
}

void QuadraticProbing:: mergSort(std::vector<int>& arr) {
    int n = arr.size();
    mergeSort(arr, 0, n - 1);
}

std::vector<int> QuadraticProbing::getTopK(int k) {
    // IMPLEMENT YOUR CODE HERE
    std::vector<int> topbalance; 
    for(int i=0; i<200363; i++){
        if(bankStorage1d[i].balance!=-2)
        topbalance.push_back(bankStorage1d[i].balance);
    }
    mergSort(topbalance);
    std::vector<int > ans;
    for(int i=0; i<k&&i<topbalance.size(); i++){
        ans.push_back(topbalance[i]);
    }
    return ans; // Placeholder return value
}

int QuadraticProbing::getBalance(std::string id) {
    // IMPLEMENT YOUR CODE HERE
        int h=hash(id); 
        int g=h;
        int p=0;
        while(bankStorage1d[h].balance!=-2){
            if(bankStorage1d[h].id==id){
                return bankStorage1d[h].balance;
            } 
            p++;
            h=(g+p*p)%200363; 
        } 
    return -1; // Placeholder return value
}

void QuadraticProbing::addTransaction(std::string id, int count) {
    // IMPLEMENT YOUR CODE HERE
        int h=hash(id); 
        int g=h;
        int p=0;
        while(bankStorage1d[h].balance!=-2){
            if(bankStorage1d[h].id==id){
                bankStorage1d[h].balance=bankStorage1d[h].balance+count;
                return ;
            } 
            p++;
            h=(g+p*p)%200363; 
        }  
        createAccount(id, count);
}
bool QuadraticProbing::doesExist(std::string id) {
    // IMPLEMENT YOUR CODE HERE
    int h=hash(id); 
    int g=h;
    int p=0;
    while(bankStorage1d[h].balance!=-2){
        if(bankStorage1d[h].id==id){
            return true;
        }
        p++;
        h=(g+p*p)%200363; 
    }
    return false; // Placeholder return value
}

bool QuadraticProbing::deleteAccount(std::string id) {
    // IMPLEMENT YOUR CODE HERE
        int h=hash(id);
        int g=h; 
        int p=0;
        while(bankStorage1d[h].balance!=-2){
            if(bankStorage1d[h].id==id){
                bankStorage1d[h].balance=-5; 
                bankStorage1d[h].id="ajayx";
                dtsize--;
                return true;
            }
            p++;
            h=(g+p*p)%200363; 
        }
    return false; // Placeholder return value
}
int QuadraticProbing::databaseSize() {
    // IMPLEMENT YOUR CODE HERE
    return dtsize; // Placeholder return value
}

int QuadraticProbing::hash(std::string id) {
    // IMPLEMENT YOUR CODE HERE
    int hash=0;
    for(char c : id){
        hash =(hash*3)+c;
        hash=hash%200363; 
    }
    return hash; // Placeholder return value
}