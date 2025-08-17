#include "Chaining.h"
void Chaining::createAccount(std::string id, int count) {
    Account a;
    a.id=id;
    a.balance=count;
    int x=hash(id);
    bankStorage2d[x].push_back(a);
    // IMPLEMENT YOUR CODE HERE
}


void Chaining::  merge(std::vector<int>& arr, int left, int middle, int right) {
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


void Chaining::  mergeSort(std::vector<int>& arr, int left, int right) {
    if (left < right) {
        int middle = left + (right - left) / 2;

        mergeSort(arr, left, middle);
        mergeSort(arr, middle + 1, right);
        merge(arr, left, middle, right);
    }
}

void Chaining::mergSort(std::vector<int>& arr) {
    int n = arr.size();
    mergeSort(arr, 0, n - 1);
}


std::vector<int> Chaining::getTopK(int k) {
    // IMPLEMENT YOUR CODE HERE
    std::vector<int> topbalances; 
    for(int i =0 ; i<69697; i++){
        for(int j=0; j<bankStorage2d[i].size(); j++){
            topbalances.push_back(bankStorage2d[i][j].balance);
        }
    }
    mergSort(topbalances);
        std::vector<int > ans;  
    for(int i=0; i<k&&i<topbalances.size(); i++){
        ans.push_back(topbalances[i]);
    }
    return ans;
}


int Chaining::getBalance(std::string id) {
    // IMPLEMENT YOUR CODE HERE
    int h=hash(id);
    int s =bankStorage2d[h].size();
    if(doesExist(id)){
        for(int i=0; i<s; i++){
        if(bankStorage2d[h][i].id==id){
            return bankStorage2d[h][i].balance;
        }
        } // Placeholder return value
    }
        return -1;
}

void Chaining::addTransaction(std::string id, int count) {
    // IMPLEMENT YOUR CODE HERE
    int h=hash(id);
    if(doesExist(id)){
        for(int i=0; i<bankStorage2d[h].size(); i++){
            if(id==bankStorage2d[h][i].id){
                bankStorage2d[h][i].balance=bankStorage2d[h][i].balance+count;
            }
        }
    }
    else{ 
        createAccount(id, count);
    }

}

bool Chaining::doesExist(std::string id) {
    // IMPLEMENT YOUR CODE HERE
    int h=hash(id);
    if(bankStorage2d[h].size()!=0){
    for(int i=0; i<bankStorage2d[h].size(); i++){
        if(id==bankStorage2d[h][i].id){
            return true;
        }
    }
    }
    return false; // Placeholder return value
}

bool Chaining::deleteAccount(std::string id) {
    // IMPLEMENT YOUR CODE HERE
    int h=hash(id);
    if(doesExist(id)){
        for(int i=0; i<bankStorage2d[h].size(); i++){
            if(id==bankStorage2d[h][i].id){
                bankStorage2d[h].erase(bankStorage2d[h].begin()+i);
                return true;
            }
        }
    }
    return false; // Placeholder return value
}
int Chaining::databaseSize() {
    // IMPLEMENT YOUR CODE HERE
    int size=0;
    for (int i=0; i<69697; i++){
        size=size+bankStorage2d[i].size();
    }
    return size; // Placeholder return value
}

int Chaining::hash(std::string id) {
    // IMPLEMENT YOUR CODE HERE
    int hash=0;
    for(char c : id){
        hash = (hash*3)+c;
        hash=hash%69697; 
    }
    return hash; // Placeholder return value
}

